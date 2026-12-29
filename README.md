# SOGEL

Strongleongs Own Game Engine Library

TBD!

## Table of Contents

- [Building](#building)
- [Related projects](#related-projects)

## Building

SOGEL uses [build.c](https://github.com/Strongleong/build.c).

```console
cc -o build build.c
./build --help
```

The sample game uses [logcie](https://github.com/Strongleong/logcie) for logging.

Run `./build` to compile the game and `./out/game` to start it.
Run `./build test` with [Strum](https://github.com/Strongleong/Strum) on your `PATH` to check the frame rate calculation.

## TODO

### Rendering

- [ ] Drawing primitives
- [ ] ASCII sprites
- [ ] Sprite transparency
- [ ] Clipping regions
- [ ] Unicode support
- [ ] Terminal color capability detection
- [ ] Pixel framebuffer

### Input

- [ ] Kitty keyboard protocol
- [ ] Input action mapping
- [ ] Gamepad support

### Game loop

- [ ] Fixed timestep updates
- [ ] Uncapped FPS
- [ ] Built-in FPS counter
- [ ] Pause and resume
- [ ] Object removal
- [ ] Object visibility and enable flags

### Platform

- [ ] Terminal suspension and restoration
- [ ] Windows terminal support
- [ ] Graphical window backend

### Other

- [ ] Documentation
- [ ] More examples
- [ ] Expand test coverage

## Related projects

- [logcie](https://github.com/Strongleong/logcie) — Single-header logging with custom sinks.
- [Strum](https://github.com/Strongleong/Strum) — Run command-line tests from `.tspec` files.
- [Optly](https://github.com/Strongleong/Optly) — Command-line argument parsing in C.
