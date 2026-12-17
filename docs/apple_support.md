# Building for Apple macOS

## Apple Silicon (macOS 11+)

The following are required to successfully build for macOS:

- Homebrew
- CMake
- SDL2 Frameworks

It is recommended to have the SDL2 libraries installed in both Homebrew and in /Library/Frameworks.

First install the required stuff from Homebrew first. Ninja is optional, but recommended.
```bash
brew install cmake ninja sdl2 sdl2_image sdl2_mixer
```

Then, for building a universal app bundle, you need to install the SDL2 frameworks to your /Library/Frameworks

- [SDL2](https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.dmg)
- [SDL2_image](https://github.com/libsdl-org/SDL_image/releases/download/release-2.8.12/SDL2_image-2.8.12.dmg)
- [SDL2_mixer](https://github.com/libsdl-org/SDL_mixer/releases/download/release-2.8.0/SDL2_mixer-2.8.0.dmg)

Finally after both versions of SDL are installed run this under your clone to compile as a Universal App.

```bash
mkdir build
cd build
cmake .. -G Ninja
ninja
```

## Intel-Only (10.7+)

## PowerPC (10.4 - beta 10.6)
