# hyprland-window-ignore-alpha

<div align="center">

**🌐 语言 / Language:** [简体中文](README.zh-CN.md) · [English](README.md)

</div>

A Hyprland plugin that adds the window-level `ignore_alpha` rule, mirroring the
existing layer rule of the same name. Blur ignores pixels at or below the
configured alpha threshold, and the window fadeout pre-blur is skipped for
windows using the rule.

This is useful for XWayland windows that bake transparent shadow margins into
their buffer (for example the fcitx5 X11 candidate window), where Hyprland's
normal window blur would blur the whole rectangle including the transparent
margin.

Requires **Hyprland 0.57.2**. Hyprland plugins depend on internal ABI, so the
plugin must be rebuilt after Hyprland upgrades.

## Install

### hyprpm (recommended)

```sh
hyprpm add https://github.com/clague/hyprland-window-ignore-alpha
hyprpm enable window-ignore-alpha
hyprpm reload
```

`hyprpm add` clones the repo and compiles `window-ignore-alpha.so` against the
currently installed Hyprland headers. After a Hyprland upgrade run:

```sh
hyprpm update
hyprpm reload
```

### AUR

Package: [`hyprland-plugin-window-ignore-alpha`](https://aur.archlinux.org/packages/hyprland-plugin-window-ignore-alpha)

```sh
yay -S hyprland-plugin-window-ignore-alpha
# or: paru -S hyprland-plugin-window-ignore-alpha
```

This installs `/usr/lib/hyprland/plugins/window-ignore-alpha.so`. Load it from
the Hyprland Lua config before any rules that use `ignore_alpha`:

```lua
hl.plugin.load("/usr/lib/hyprland/plugins/window-ignore-alpha.so")
```

Do not load it twice (for example with both hyprpm and the AUR package). The AUR
package is a source package; after a Hyprland upgrade rebuild it with
`yay -S --rebuild hyprland-plugin-window-ignore-alpha`. Its CI bumps `pkgrel`
when the Arch `hyprland` package version changes so AUR helpers notify you.

## Usage

Once the plugin is loaded, `ignore_alpha` is available in any `hl.window_rule`:

```lua
-- Example: fcitx5 XWayland candidate window
hl.window_rule({
    match = { initial_title = "^Fcitx5 Input Window$" },
    ignore_alpha = 0.2,
})
```

`ignore_alpha` takes a float from `0.0` to `1.0`. Pixels with alpha at or below
the value are ignored for blur (and skipped when rendering the window surface).
`0.2` matches Hyprland's default `blur:input_methods_ignorealpha` used for
Wayland input-method popups; start there for windows with subtle shadow margins.

## Build from source

```sh
make
```

Produces `window-ignore-alpha.so` in the repo root. Requires `g++`, `pkgconf`
and the `hyprland` headers (the `hyprland` package provides them on Arch).

## License

MIT
