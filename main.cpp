#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/desktop/rule/windowRule/WindowRuleEffectContainer.hpp>
#include <hyprland/src/desktop/rule/windowRule/WindowRuleApplicator.hpp>
#include <hyprland/src/desktop/view/window/Window.hpp>
#include <hyprland/src/desktop/view/window/WindowMetadata.hpp>
#include <hyprland/src/render/pass/SurfacePassElement.hpp>
#include <hyprland/src/desktop/state/Fadeout.hpp>

#define private public
#include <hyprland/src/desktop/state/WindowFadeout.hpp>
#undef private

#include <algorithm>
#include <cstdlib>
#include <dlfcn.h>
#include <optional>
#include <string>

static HANDLE PHANDLE = nullptr;
static Desktop::Rule::CWindowRuleEffectContainer::storageType g_ignoreAlphaEffect = 0;

using CtorFn = void (*)(CSurfacePassElement*, const CSurfacePassElement::SRenderData&);
static CtorFn         g_pOrigCtor = nullptr;
static CFunctionHook* g_pCtorHook = nullptr;

using FadeoutCreateFn = decltype(&Desktop::CWindowFadeout::create);
static FadeoutCreateFn g_pOrigFadeoutCreate = nullptr;
static CFunctionHook*  g_pFadeoutCreateHook  = nullptr;

static std::optional<float> windowIgnoreAlpha(const PHLWINDOW& window) {
    if (!window || !window->m_ruleApplicator)
        return std::nullopt;

    const auto& props = window->m_ruleApplicator->m_otherProps.props;
    const auto  it    = props.find(g_ignoreAlphaEffect);
    if (it == props.end() || !it->second)
        return std::nullopt;

    char* end = nullptr;
    const float value = std::strtof(it->second->effect.c_str(), &end);
    if (end == it->second->effect.c_str())
        return std::nullopt;
    return std::clamp(value, 0.F, 1.F);
}

static void hkCtor(CSurfacePassElement* self, const CSurfacePassElement::SRenderData& data) {
    g_pOrigCtor(self, data);
    if (!self || !self->m_data.blur)
        return;

    const auto ignoreAlpha = windowIgnoreAlpha(self->m_data.pWindow);
    if (!ignoreAlpha)
        return;

    self->m_data.discardMode |= DISCARD_ALPHA;
    self->m_data.discardOpacity = *ignoreAlpha;
}

static SP<Desktop::CWindowFadeout> hkFadeoutCreate(PHLWINDOW window, SP<Render::IFramebuffer> snapshot, float sourceAlpha, SP<Render::IFramebuffer> workspaceSnapshot) {
    auto fadeout = g_pOrigFadeoutCreate(window, snapshot, sourceAlpha, workspaceSnapshot);
    // Pre-blur is a whole-rect pass and cannot ignore alpha, so skip it for windows using ignore_alpha.
    if (fadeout && windowIgnoreAlpha(window))
        fadeout->m_blur = false;
    return fadeout;
}

APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    PHANDLE = handle;

    g_ignoreAlphaEffect = Desktop::Rule::windowEffects()->registerEffect("ignore_alpha");

    void* ctorAddr = dlsym(RTLD_DEFAULT, "_ZN19CSurfacePassElementC1ERKNS_11SRenderDataE");
    if (!ctorAddr)
        ctorAddr = dlsym(RTLD_DEFAULT, "_ZN19CSurfacePassElementC2ERKNS_11SRenderDataE");
    if (ctorAddr) {
        g_pCtorHook = HyprlandAPI::createFunctionHook(PHANDLE, ctorAddr, (void*)&hkCtor);
        if (g_pCtorHook && g_pCtorHook->hook())
            g_pOrigCtor = (CtorFn)g_pCtorHook->m_original;
    }

    void* fadeoutAddr = dlsym(RTLD_DEFAULT, "_ZN7Desktop14CWindowFadeout6createEN9Hyprutils6Memory14CSharedPointerINS_4View7CWindowEEENS3_IN6Render12IFramebufferEEEfS9_");
    if (fadeoutAddr) {
        g_pFadeoutCreateHook = HyprlandAPI::createFunctionHook(PHANDLE, fadeoutAddr, (void*)&hkFadeoutCreate);
        if (g_pFadeoutCreateHook && g_pFadeoutCreateHook->hook())
            g_pOrigFadeoutCreate = (FadeoutCreateFn)g_pFadeoutCreateHook->m_original;
    }

    return {"window-ignore-alpha", "Adds the ignore_alpha window rule for blur alpha masking", "local", "1.0"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    if (g_ignoreAlphaEffect)
        Desktop::Rule::windowEffects()->unregisterEffect(g_ignoreAlphaEffect);
}
