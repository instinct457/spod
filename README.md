![](../assets/spod.png)
spod - simple pod

WIP - Semi-suckless (If that does even mean anything) iPod CLI manager, written for Linux, on Linux

### Why

I mean iTunes is a mess and [gtkpod](https://github.com/trinitonesounds/gtkpod) is archived

### How

C and [libgpod](https://github.com/fadingred/libgpod). Hopefully I'll expand this section.

### How to

Run `make`, then run `./spod`, no `make install` atm. `make clean` is available tho.

Usage: `./spod <ipod_mount_point> [operation]`. Omit `operation` to use it in interactive mode

Current supported operations are:
- `exit`: well, duh
- `info`: dumps the current songs in the iPod (along with their Artist, Album and Duration)

### Supported devices

As I only have a 4th gen iPod Shuffle, I'm very limited on the things I can do. The project is also in very early stages, so, yeah, no warranties and no support whatsoever.  Feel free to send a pull request if your different-model iPod works

Known to be (somewhat) working devices:
- [iPod Shuffle 4th generation](https://support.apple.com/en-us/112422)