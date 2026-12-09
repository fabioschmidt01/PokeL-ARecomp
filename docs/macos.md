# PokeL-ARecomp on macOS (Apple Silicon)

Status: **experimental, build from source only.** It runs on the Metal renderer (no Vulkan / MoltenVK). Tested on one
Mac (M4 Pro, 48 GB) from a new game, past the Obsidian Fieldlands beach (Laventon and the three starters) and into
Jubilife Village, up to the player's first night in their room. Nothing past that has been tried on macOS yet. There is no release `.app` / `.dmg` for this project yet.

You need your own copy of the game (base game + the 1.1.1 update, and `prod.keys`), as on the other systems.

## Requirements

- Apple Silicon (M1 or newer), macOS 15 or newer.
- Xcode command line tools (`xcode-select --install`) for clang.
- [Homebrew](https://brew.sh): `brew install make sdl3 ffmpeg python@3.12`.
- **Use `gmake`, not `make`.** Apple's `/usr/bin/make` is GNU Make 3.81 and breaks the link step (it has no
  `$(file ...)`, which writes the linker's response file). Homebrew's `make` installs GNU Make 4.x as `gmake`.
- About 16 GB of RAM or more is recommended (the game's memory plus the GPU's, which share RAM on Apple Silicon).

## Building

1. The generator's Python environment (once):

       python3.12 -m venv tools/venv
       tools/venv/bin/pip install lz4 capstone

2. Build the runtime: `gmake -j10 build/lasrecomp`.
3. Set up your game files: run `./build/lasrecomp` and point the start screen at your dumps and keys. It writes the
   game's files to `extracted/`.
4. Recompile the game code from your own files (once per game version; takes a while):

       gmake gen
       cd tools
       ../tools/venv/bin/python gen.py subsdk0 ../extracted/exefs/subsdk0 0x700a000000 ../generated/subsdk0
       ../tools/venv/bin/python gen.py subsdk1 ../extracted/exefs/subsdk1 0x700b000000 ../generated/subsdk1
       cd ..

   (`gmake gen` covers `main` and `sdk` only; Arceus also has `subsdk0` and `subsdk1`.)
5. Build again with the game code: `gmake -j10 build/lasrecomp`.
6. Run: `./build/lasrecomp extracted`.

Logs print to the terminal. `generated/`, `extracted/` and `build/` hold your game's code and data: never commit or
share them.

## Notes for developers

- Guest memory: the guest lives in a 64 GB window at `0x70_0000_0000` (`runtime/rt.h`), as on Windows and Linux.
  Arceus reserves 32 GB in one piece for its main allocator, in the alias region. Untouched pages cost nothing.
- Shader global memory: one `MTLBuffer` can't wrap the window (`maxBufferLength` is ~60% of RAM, and a wrapped range
  counts against what the GPU keeps resident). So the window is wrapped in 256 MB chunks, only where the kernel has
  mapped memory, and shaders reach them through a table of GPU addresses (`runtime/nvn/metal.m` `gmem_*`,
  `GMEM_*` in `runtime/rt.h`). Without this, Arceus' dialogue text doesn't draw.
- Transform feedback is emulated: the vertex shader writes its outputs to the bound buffers itself (MSL `uses_xfb`).
  Arceus draws its characters from transform feedback output.
- Known gap: dual-source blending falls back to the first source.
- Useful switches: `LARECOMP_SKIP_WHY=1` (why draws were skipped, per renderer line), `LARECOMP_LOG_HEAPS=1`,
  `LARECOMP_SAVE_MSL=1` with `LARECOMP_SHADER_PREP=0` (dump the generated Metal shaders).
