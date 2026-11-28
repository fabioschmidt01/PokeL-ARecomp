### Highlights of Version v0.27.2 (fix release)

Louder sound by default, CPUs with only AVX1 confirmed, update notices on the start screen, clearer log names, and a set of small fixes that make problems easier to report and solve. No game code rebuild.

> [!NOTE]
> **No rebuild needed.** The game code from v0.27.1 is kept as it is. The shaders may be prepared again once on the first start.
>
> 🇧🇷 **Não precisa recompilar.** O código do jogo da v0.27.1 continua igual. Os shaders podem ser preparados de novo uma vez na primeira abertura.

> [!CAUTION]
> ### 🔊 Known issues in this version
> 1. **Quiet sound** ([#17](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/17)): the volume is lost inside the game's own sound engine and we're still tracking it down. This version starts the volume at **300%** (with a limiter) so it sounds closer to normal.
> 2. **Grey boxes on big titles** ([#26](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/26)).
>
> 🇧🇷 **Problemas conhecidos:** som baixo (#17: esta versão já começa com o volume em **300%**, com limitador) e caixas cinza nos títulos grandes (#26).

#### 🔊 Audio
- **Volume starts at 300%** with the limiter, since the game's mix comes out quiet ([#17](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/17)). If you never changed the volume it moves to 300% once; if you picked another value, it stays.

#### 💻 Older hardware
- **CPUs with only AVX1** (Xeon v2 / X79, Sandy / Ivy Bridge) ([#16](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/16)): the start screen already builds the game code in a compatibility mode (x86-64-v2) on CPUs without AVX2, automatically. We tested that build end to end; feedback from a real X79 machine is welcome.
- **Vulkan 1.2** graphics drivers are supported (1.3 recommended): the requirements and error messages no longer ask for 1.3.

#### 🖥️ Start screen
- **New version notice:** when a newer release is out, the bottom bar says so, with a link to its page.
- **Old graphics driver / little RAM:** the Play page warns when the graphics driver only offers Vulkan 1.2 (an old driver is the most common cause of crashes, [#43](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/43)) and when the PC has 8 GB of RAM or less.
- **Build log:** **Copy log** and **Logs folder** buttons, and an estimate of the time left. The log no longer overlaps the PLAY button.
- **Save logs to...** (About page): copies the logs, the settings and the newest crash report into a folder you pick, to attach to a bug report.
- **About page:** the "Project page" and "Report a problem" buttons opened the wrong repository; fixed.
- **Discord status** moved to **F1 > Game**.

#### 🐞 Logs and bug reports
- **Log names:** `logs/PokeL-ARecomp.log` is the latest run, and `PokeL-ARecomp-<date>_<time>.log` the five before it (they were `lasrecomp.log` and `lasrecomp-backup-<code>.log`; the old ones are removed once).
- **Linux:** started from a terminal, the game now also writes its log file (it only printed to the terminal, so there was no file to send, [#37](https://github.com/fabioschmidt01/PokeL-ARecomp/issues/37)). `LARECOMP_LOG_TERMINAL=1` keeps the old behaviour.
- **Mods and cheats in reports:** the log has one line with the mods on and off, and the crash report's `system.txt` includes the mods, the cheats and the Vulkan features in use.
- **New bug report form** on GitHub, and an **FAQ** in the README (quiet sound, the dark band from translation mods, Discord, logs, drivers).

#### 🙏 Thanks
To everyone who sent logs, screenshots and test results.
