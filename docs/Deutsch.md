# TrainingPlus · Fitness und Fähigkeiten in GTA VI

[**Version 1.0 herunterladen (ZIP)**](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0/TrainingPlus-1.0-VODKA.zip) · [Nur die ASI](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0/TrainingPlus.asi) · [English](../README.md) · [Français](Francais.md)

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

Du benötigst **GTA VI 1.0.2.1** im Story-Modus (Build **1794606036**, Windows x64), **VODKA** und **ViceHook**. Die Referenzinstallation verwendet ViceHook 0.3.4.

1. Beende das Spiel und lade das [ZIP für Version 1.0](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0/TrainingPlus-1.0-VODKA.zip) herunter.
2. Öffne in VODKA **Mods → Folders → Open folder**. Kopiere `TrainingPlus.asi` und `TrainingPlus.ini` direkt neben `ViceHook.dll` in den Ordner `mods`.
3. Aktiviere native Mods und ViceHook in deinem Profil. Starte den Story-Modus und prüfe die Stufen in der Fitness-App auf dem Handy im Spiel.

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

Suche nach dem Laden des Spielstands in `mods\ViceHook.log` nach `TrainingPlus: KeepProgress active` oder `TrainingPlus: Maximum active`. Bei Problemen prüfe die Spielversion, die INI und mögliche Konflikte mit Mods für Trainingszeiten oder Benachrichtigungen. Änderungen erfordern einen vollständigen Neustart des Spiels.

Zum Entfernen beendest du das Spiel und löschst nur `TrainingPlus.asi` und `TrainingPlus.ini`.

[Problem melden](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/issues) · [Lizenzen der verwendeten Projekte](../THIRD-PARTY-NOTICES.txt)
