### Highlights of Version v0.27.1

Up to ~35% more frame rate on CPU-limited PCs, faster rendering on dedicated graphics cards, code cheats fixed, Discord status, a live log for the game code build and a louder volume range.

> [!NOTE]
> **No full rebuild needed.** If you already built the game code with v0.27.0, the start screen only recompiles about 10 files (a few minutes), the ones that are now optimised. If you use code cheats, they are built in again once.
>
> 🇧🇷 **Não precisa recompilar tudo.** Se você já compilou o jogo na v0.27.0, a tela inicial recompila só uns 10 arquivos (alguns minutos), os que agora são otimizados. Quem usa cheats de código tem o jogo recompilado uma vez com eles.

> [!CAUTION]
> ### 🔊 Known issues in this version
> 1. **Quiet sound** ([#17](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/17)): the game's mix still comes out ~20-30 dB quieter than it should, and the title screen sounds hissy. We found that the music itself decodes correctly: the volume is lost inside the game's own sound engine, and we're tracking it down. Meanwhile **F1 > Audio > Volume** now goes up to **800%**, with a limiter so loud moments don't distort.
> 2. **Grey boxes on big titles** ([#26](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/26)): grey rectangles still show around *Strong / Agile Style* and area titles.
>
> 🇧🇷 **Problemas conhecidos nesta versão**
> 1. **Som baixo** ([#17](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/17)): a mistura do jogo ainda sai 20 a 30 dB mais baixa do que deveria, e a tela de título tem chiado. Descobrimos que a música é decodificada certinha: o volume se perde dentro do próprio motor de som do jogo, e estamos atrás disso. Enquanto isso, **F1 > Áudio > Volume** agora vai até **800%**, com um limitador para os momentos altos não distorcerem.
> 2. **Caixas cinza nos títulos grandes** ([#26](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/26)): os retângulos cinza ainda aparecem em *Estilo Forte / Ágil* e nos nomes de áreas.

#### ⚡ Performance
- **Up to ~35% more fps where the CPU is the limit** ([#10](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/10)): the game's hottest functions are among its largest, and those were compiled without optimisation to keep the build short. The ten that run every frame (together ~15% of the game's CPU time) are now optimised. On the test PC (Xeon E5-2650 v4 + Arc B580) the field went from 38-41 fps to 52.8 fps on average, and the lowest point from 31 to 50 fps.
- **Faster rendering on dedicated graphics cards** ([#31](https://github.com/fabioschmidt01/PokeL-ARecomp/pull/31), [#42](https://github.com/fabioschmidt01/PokeL-ARecomp/pull/42), by [@yande111](https://github.com/yande111)): effects that read the game's memory now read a copy kept on the graphics card instead of crossing PCIe on every pixel, and the buffer the game animates its characters into was made big enough for Arceus. On an RTX 5080 the drops while turning the camera went from 44-49 fps to a locked 60. `LARECOMP_VK_GMEM_FAST_GFX=0` turns the first off.

#### 🎮 Cheats — 🧪 Experimental
- **Code cheats build again** ([#36](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/36), [#33](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/33), [#44](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/44)): in v0.27.0 turning on any cheat that changes the game code (60 FPS, catch rate...) made the build fail. Fixed.
- **Master codes no longer crash in battle:** a master code's own routine (written past the end of the game's code) was left out while the jump into it was kept, so the game crashed the first time it ran (sending out a Pokémon with *Inf Health*).

#### 🎨 Graphics
- **Stripes at fractional resolutions** ([#30](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/30)): the lines and texture seams at scales such as 0.74x (Steam Deck, 16:10) or 1.5x are gone.

#### 💬 Discord
- **Discord status:** with Discord open, your profile shows **Playing PokeL-ARecomp**, the frame rate and the play time. Turn it off in **F1 > Game > Discord status**. Nothing personal is sent.

#### 🖥️ Start screen
- **Live build log:** while the game code compiles, a clock shows how long it has been running, and **Show log** opens a panel with what it is doing (the generator's progress, each file compiled, the slow ones with their time).

#### 🔊 Audio
- **Fewer crackles:** the sound stays further ahead of the sound card (64 ms instead of ~20 ms), so a busy moment no longer leaves a gap. `LARECOMP_AUDOUT_QUEUE_MS` changes it; the log notes when the sound ran dry.
- **Volume up to 800%** with a peak limiter (see the known issues above).

#### 🛠️ Other
- The exe's file details show the right version and name ("Pokémon" was garbled).
- The ARM64 / Android build lives in its own fork now: [olivergrosche/PokeL-ARecomp-ARM64](https://github.com/olivergrosche/PokeL-ARecomp-ARM64) (unofficial, report issues there).

#### 🙏 Thanks
To [@yande111](https://github.com/yande111) for the GPU performance work (#31, #42), to [@olivergrosche](https://github.com/olivergrosche) for the ARM64 fork, and to everyone who sent logs, screenshots and test results.
