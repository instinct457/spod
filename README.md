![](screenshot.png)
spod - simple pod

WIP - Simple iPod TUI manager, written for Linux, on Linux

(The screenshot is outdated)

### Why

I mean iTunes is a mess and [gtkpod](https://github.com/trinitonesounds/gtkpod) is archived

### How

C and [libgpod](https://github.com/fadingred/libgpod) and ncurses. Hopefully I'll expand this section.

### How to

Run `make`, then run `./spod`, no `make install` atm. `make clean` is available tho.

Usage: `./spod <ipod_mount_point>`.

For now, only the Song and Info tabs are supported, more support to come

### Supported devices

Known to be (somewhat) working devices:
- [iPod Shuffle 4th generation](https://support.apple.com/en-us/112422)
- [iPod Mini](https://support.apple.com/en-la/112317)
