# TrainingPlus · GTA VI Fitness & Skills

[**Download v1.0.1 (ZIP)**](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0.1/TrainingPlus-1.0.1-VODKA.zip) · [ASI only](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0.1/TrainingPlus.asi) · [Release notes](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/tag/v1.0.1) · [Deutsch](docs/Deutsch.md) · [Français](docs/Francais.md)

![Maximum Strength, Cardio and Focus levels for Jason and Lucia](assets/TrainingPlus-Cover.jpg)

Miss a workout window without losing the progress you earned. **TrainingPlus** is a GTA 6 Story Mode fitness mod for Jason and Lucia. Train on your own schedule or max out **Strength, Cardio and Focus** for both characters.

## Choose a mode

| | `KeepProgress` · default | `Maximum` |
|---|---|---|
| Strength & Cardio | Earn levels normally. Keep points, completed workouts and levels when a window expires. | Keep both skills at their highest levels, with the regular health and stamina bonuses. |
| Focus | Earn Focus normally. | Keep Focus at its highest level. |
| Workout alerts | See new windows, progress, recovery and level-ups. Missed workouts and lost gains stay quiet. | Hide workout alerts, partner updates and training tips. |
| Closing warning | Off by default. You can turn it back on. | Always off. |

The Fitness app, gym controls, hunger, fatigue and weight alerts stay available. Stamina and Focus still drain when used. `KeepProgress` protects your current progress and cannot recover earlier losses.

> [!IMPORTANT]
> **Make a separate manual save before using Maximum.** If you save at the higher levels, switching modes or removing the mod leaves those levels in your save. Load your earlier save to restore them.

## Install

**GTA VI Story Mode 1.0.2.1** on Windows x64 (build 1794606036). Single-player only. Use one ViceHook provider.

1. Close the game and extract the ZIP.
2. Copy `TrainingPlus.asi` and `TrainingPlus.ini` together into **one** folder.
   - **VISE with its ViceHook bridge** — use `plugins` beside the runner EXE. This includes VODKA Continued with VISE. LarpMoreBetter usually uses `bin\plugins`.
   - **Standalone ViceHook** on VODKA, larp or another compatible runner — enable native mods and use the active `mods` folder containing `ViceHook.dll`.
3. Keep your existing INI when updating. Restart the game and load Story Mode. Open the Fitness app. The INI defaults to `Mode=KeepProgress`. Make a separate save before selecting `Mode=Maximum`. Higher levels persist in saved games.

**Load error 1114 or 126?** Check that the selected loader provides ViceHook and that there is only one copy of this ASI. Check `Vise.log` for VISE or `ViceHook.log` for standalone ViceHook after restarting.

Updating an existing setup? Replace only the ASI to preserve your INI. A first launch with just the ASI creates an INI with the same defaults as the ZIP. Both downloads use the same binary.

## Configure

Edit `TrainingPlus.ini` with the game closed. The settings apply to both characters on the next launch.

```ini
[Training]
Mode=KeepProgress
ShowWindowClosingWarning=0
```

- To **show the closing reminder**, change `ShowWindowClosingWarning` to `1`. New workout windows appear either way in `KeepProgress`.
- To **max out the three skills**, replace the mode line with `Mode=Maximum`. Jason reaches Strength 4, Cardio 4 and Focus 4. Lucia reaches Strength 5, Cardio 4 and Focus 4. Her special fifth Strength stage changes physique without an extra health bonus.

[View the illustrated mode comparison](assets/TrainingPlus-Guide.jpg)

## Troubleshooting

- **No change in game?** Check `Vise.log` or `ViceHook.log` after loading a save. Look for `TrainingPlus: KeepProgress active` or `TrainingPlus: Maximum active`. A build check by itself only confirms the game version.
- **No active message?** Check the two INI values, your game's build and any other mod that alters workout timers or notifications. The plugin waits for both story characters and stops if the expected scripts differ.
- **Settings didn't change?** Fully restart the game after editing the INI. A save reload alone can leave the old plugin running.
- **Remove the mod** by closing the game and deleting only `TrainingPlus.asi` and `TrainingPlus.ini`.

If you [report an issue](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/issues), include the game build, ViceHook version, mode and relevant TrainingPlus lines from the log. Remove personal paths before posting.

## Build from source

Use Visual Studio 2022 C++ Build Tools, MSVC x64 and the Windows SDK. Run `build.cmd` from the repository root. It builds the ASI, runs the offline tests and writes the two install files to `dist\mods`. The tests cover INI parsing, workout events, data checks, rollback and character levels. They run without the game.

## Credits

Thanks to [ViceHook](https://github.com/0x000NULL/vicehook), [Kerosene](https://kerosene.gg/research/peds/training/) and [TrainingRate](https://github.com/huanyu-QAQ/TrainingRate). See [third-party notices](THIRD-PARTY-NOTICES.txt). The cover shows maximum levels. The guide uses the settings from TrainingPlus.ini. The icons are AI-generated. Change modes in the INI file.

An independent single-player mod by [banane-dev](https://github.com/banane-dev). The download includes no game files, launcher or loader.
