# TrainingPlus · Fitness und Fähigkeiten in GTA VI

[**Version 1.0.1 herunterladen (ZIP)**](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0.1/TrainingPlus-1.0.1-VODKA.zip) · [Nur die ASI](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0.1/TrainingPlus.asi) · [English](../README.md) · [Français](Francais.md)

![Höchstwerte für Kraft, Cardio und Fokus bei Jason und Lucia](../assets/TrainingPlus-Cover.jpg)

Ein Trainingsfenster verpasst? Mit **TrainingPlus** behalten Jason und Lucia im Story-Modus von GTA 6 ihre bisherigen Fortschritte. Du kannst beide auch direkt auf die höchste Stufe für **Kraft, Ausdauer und Fokus** setzen.

## Welcher Modus passt zu dir?

| | `KeepProgress` · Standard | `Maximum` |
|---|---|---|
| Kraft und Cardio | Du trainierst selbst. Beim Ablauf eines Trainingsfensters bleiben Stufen, Punkte und abgeschlossene Einheiten erhalten. | Beide Figuren erhalten die höchsten Stufen samt den regulären Boni für Gesundheit und Ausdauer. |
| Fokus | Du verbesserst ihn wie gewohnt. | Bleibt auf der höchsten Stufe. |
| Meldungen | Neue Trainingsfenster, Fortschritt, Erholung und Stufenaufstiege bleiben sichtbar. Die Warnung kurz vor Ablauf ist optional. | Trainingsmeldungen, Partnermeldungen zum Training und Trainingstipps werden ausgeblendet. |

Ausdauer und Fokus verbrauchen sich bei Benutzung weiterhin. Die Fitness-App, die Bedienung der Geräte sowie Hinweise zu Hunger, Müdigkeit und Gewicht bleiben erhalten. Bereits verlorene Punkte holt `KeepProgress` nicht zurück.

> [!IMPORTANT]
> **Lege vor dem Wechsel zu Maximum einen separaten manuellen Spielstand an.** Gespeicherte Stufen bleiben nach einem Moduswechsel oder der Deinstallation erhalten. Für die früheren Werte brauchst du den alten Spielstand.

## Installation

**GTA VI Story-Modus 1.0.2.1** für Windows x64 (Build 1794606036). Nur Einzelspieler. Verwende genau eine ViceHook-Variante.

1. Schließe das Spiel und entpacke die ZIP-Datei.
2. Kopiere `TrainingPlus.asi` und `TrainingPlus.ini` zusammen in **einen** Ordner.
   - **VISE mit ViceHook-Brücke** — nutze `plugins` neben der EXE des Runners. Das gilt auch für VODKA Continued mit VISE. Bei LarpMoreBetter ist es meist `bin\plugins`.
   - **Eigenständiges ViceHook** bei VODKA, larp oder einem kompatiblen Runner — aktiviere native Mods und nutze den aktiven `mods`-Ordner mit `ViceHook.dll`.
3. Behalte beim Update deine INI. Starte das Spiel neu und lade den Story-Modus. Öffne die Fitness-App. Die INI nutzt zunächst `Mode=KeepProgress`. Lege vor `Mode=Maximum` einen separaten Spielstand an. Gespeicherte höhere Werte bleiben erhalten.

**Ladefehler 1114 oder 126?** Prüfe, ob der gewählte Loader ViceHook bereitstellt und die ASI nur einmal installiert ist. Prüfe nach dem Neustart `Vise.log` bei VISE oder `ViceHook.log` bei eigenständigem ViceHook.

Bei einem Update genügt es, die ASI auszutauschen. Deine INI bleibt so erhalten. Fehlt die Datei, legt TrainingPlus beim Start eine neue mit diesen Standardwerten an.

## Einstellungen

Bearbeite `TrainingPlus.ini` bei geschlossenem Spiel. Die Einstellung gilt beim nächsten Start für beide Figuren.

```ini
[Training]
Mode=KeepProgress
ShowWindowClosingWarning=0
```

- Mit `ShowWindowClosingWarning=1` siehst du in `KeepProgress` zusätzlich eine Warnung kurz vor Ablauf. Neue Fenster werden bei beiden Einstellungen angekündigt.
- Mit `Mode=Maximum` erreicht Jason die Stufen 4/4/4 und Lucia 5/4/4 für Kraft, Cardio und Fokus. Lucias fünfte Kraftstufe verändert die Körperform ohne weiteren Gesundheitsbonus.

## Prüfung und Deinstallation

Suche nach dem Laden des Spielstands in `Vise.log` oder `ViceHook.log` nach `TrainingPlus: KeepProgress active` oder `TrainingPlus: Maximum active`. Bei Problemen prüfe die Spielversion, die INI und mögliche Konflikte mit Mods für Trainingszeiten oder Benachrichtigungen. Änderungen erfordern einen vollständigen Neustart des Spiels.

Zum Entfernen beendest du das Spiel und löschst nur `TrainingPlus.asi` und `TrainingPlus.ini`.

[Problem melden](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/issues) · [Lizenzen der verwendeten Projekte](../THIRD-PARTY-NOTICES.txt)
