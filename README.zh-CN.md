# hyprland-window-ignore-alpha

<div align="center">

**🌐 语言 / Language:** [简体中文](README.zh-CN.md) · [English](README.md)

</div>

一个为 Hyprland 增加**窗口级 `ignore_alpha` 规则**的插件，语义与已有的 layer rule
`ignore_alpha` 一致：模糊会忽略 alpha 小于等于阈值的像素；使用该规则的窗口在关闭
淡出动画中也会跳过整窗 pre-blur。

适合处理把透明阴影边直接画进窗口缓冲区的 XWayland 窗口（例如 fcitx5 的 X11 候选框），
否则 Hyprland 会把整块矩形（包括透明阴影边）一起模糊，出现一圈毛玻璃边框。

依赖 **Hyprland 0.57.2**。Hyprland 插件依赖内部 ABI，Hyprland 升级后需要重新编译插件。

## 安装

### 方式一：hyprpm（推荐）

```sh
hyprpm add https://github.com/clague/hyprland-window-ignore-alpha
hyprpm enable window-ignore-alpha
hyprpm reload
```

`hyprpm add` 会克隆仓库，并使用当前已安装的 Hyprland 头文件编译
`window-ignore-alpha.so`。Hyprland 升级后执行：

```sh
hyprpm update
hyprpm reload
```

### 方式二：AUR

AUR 包：[`hyprland-plugin-window-ignore-alpha`](https://aur.archlinux.org/packages/hyprland-plugin-window-ignore-alpha)

```sh
yay -S hyprland-plugin-window-ignore-alpha
# 或者
paru -S hyprland-plugin-window-ignore-alpha
```

该包会安装 `/usr/lib/hyprland/plugins/window-ignore-alpha.so`。安装时终端会输出启用提示；
需要在 Hyprland Lua 配置中、任何使用 `ignore_alpha` 的规则之前加载它：

```lua
hl.plugin.load("/usr/lib/hyprland/plugins/window-ignore-alpha.so")
```

不要同时加载 hyprpm 版和 AUR 版（只能二选一）。AUR 包是源码包，Hyprland 升级后需要
重新构建：

```sh
yay -S --rebuild hyprland-plugin-window-ignore-alpha
```

AUR 包的 CI 会在 Arch 官方 `hyprland` 包版本变化时自动 bump `pkgrel` 并推送 AUR，
使 AUR helper 能提醒用户重新编译。

## 用法

插件加载后，即可在任意 `hl.window_rule` 中使用 `ignore_alpha`：

```lua
-- 示例：fcitx5 的 XWayland 候选框
hl.window_rule({
    match = { initial_title = "^Fcitx5 Input Window$" },
    ignore_alpha = 0.2,
})
```

`ignore_alpha` 取值为 `0.0` 到 `1.0` 的浮点数。alpha 小于等于该值的像素会被模糊忽略
（同时渲染窗口表面时也会跳过这些像素）。`0.2` 与 Hyprland 对 Wayland 输入法弹窗使用的
默认值 `blur:input_methods_ignorealpha` 相同；遇到带透明阴影边的窗口可以先从 `0.2` 试起。

## 从源码构建

```sh
make
```

会在仓库根目录生成 `window-ignore-alpha.so`。需要 `g++`、`pkgconf` 以及 `hyprland`
头文件（Arch 上由 `hyprland` 包提供）。

## 许可

MIT
