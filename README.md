# hyprland-window-ignore-alpha

A Hyprland plugin that adds the `ignore_alpha` window rule, mirroring the existing
layer rule of the same name. Blur ignores pixels at or below the configured alpha
threshold, and the window fadeout pre-blur is skipped for windows using it.

Requires Hyprland 0.57.2 (plugin API / internal ABI must match the running Hyprland).

## Install with hyprpm

```sh
hyprpm add https://github.com/clague/hyprland-window-ignore-alpha
hyprpm enable window-ignore-alpha
hyprpm reload
```

`hyprpm add` clones the repo and builds `window-ignore-alpha.so` against the
currently installed Hyprland headers. Re-run `hyprpm update` after a Hyprland
upgrade (or after the plugin is updated) to rebuild it.

## Usage

Load the plugin in the Hyprland Lua config (before the rules that use it):

```lua
hl.plugin.load("/usr/lib/hyprland/plugins/window-ignore-alpha.so")
```

Then use `ignore_alpha` in any `hl.window_rule`:

```lua
hl.window_rule({
    match = { initial_title = "^Fcitx5 Input Window$" },
    ignore_alpha = 0.2,
})
```

Value range is `0.0` to `1.0` (default is the Hyprland Wayland input-method
popup threshold, `0.2`).

## Build

```sh
make
```

After a Hyprland upgrade, rebuild against the new `hyprland` headers.

## License

MIT
