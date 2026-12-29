# TrainingPlus · Forme physique et compétences dans GTA VI

[**Télécharger la version 1.0 (ZIP)**](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0/TrainingPlus-1.0-VODKA.zip) · [ASI seul](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0/TrainingPlus.asi) · [English](../README.md) · [Deutsch](Deutsch.md)

![Niveaux maximum de force, de cardio et de concentration pour Jason et Lucia](../assets/TrainingPlus-Cover.jpg)

Vous avez manqué un créneau d’entraînement ? **TrainingPlus** permet à Jason et Lucia de conserver leurs progrès en mode Histoire dans GTA 6. Vous pouvez aussi porter directement leur **force, leur cardio et leur concentration** au maximum.

## Quel mode choisir ?

| | `KeepProgress` · par défaut | `Maximum` |
|---|---|---|
| Force et cardio | Entraînez-vous à votre rythme. À la fin du créneau, vous gardez vos niveaux, vos points et vos séances terminées. | Les deux personnages atteignent les niveaux maximums et bénéficient des bonus habituels de santé et d’endurance. |
| Concentration (Focus) | Elle progresse normalement. | Elle reste au niveau maximum. |
| Notifications | Les nouveaux créneaux, les progrès, la récupération et les changements de niveau restent visibles. Le rappel de fin de créneau est facultatif. | Les alertes d’entraînement, les notifications liées au partenaire et les conseils sportifs sont masqués. |

Les jauges d’endurance et de concentration se vident toujours à l’usage. L’application Fitness, les commandes des appareils et les alertes de faim, de fatigue et de poids restent disponibles. `KeepProgress` ne récupère pas les points déjà perdus.

> [!IMPORTANT]
> **Créez une sauvegarde manuelle dans un emplacement distinct avant d’activer Maximum.** Une fois enregistrés, les niveaux restent acquis même si vous changez de mode ou désinstallez le mod. Rechargez votre ancienne sauvegarde pour retrouver vos niveaux précédents.

## Installation

Configuration requise pour le mode Histoire de **GTA VI 1.0.2.1** (build **1794606036**, Windows x64) avec **VODKA** et **ViceHook**. La configuration de référence utilise ViceHook 0.3.4.

1. Fermez le jeu et téléchargez [l’archive ZIP de la version 1.0](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0/TrainingPlus-1.0-VODKA.zip).
2. Dans VODKA, ouvrez **Mods → Folders → Open folder**. Copiez `TrainingPlus.asi` et `TrainingPlus.ini` directement dans le dossier `mods`, à côté de `ViceHook.dll`.
3. Activez les mods natifs et ViceHook dans votre profil. Lancez le mode Histoire et consultez vos niveaux dans l’application Fitness du téléphone en jeu.

Pour conserver vos réglages lors d’une mise à jour, remplacez uniquement le fichier ASI. Si le fichier INI est absent, le mod en crée un au démarrage avec les réglages ci-dessous.

## Réglages

Modifiez `TrainingPlus.ini` une fois le jeu fermé. Les deux personnages utilisent le même mode au lancement suivant.

```ini
[Training]
Mode=KeepProgress
ShowWindowClosingWarning=0
```

- Avec `ShowWindowClosingWarning=1`, le mode `KeepProgress` vous prévient aussi de la fin imminente du créneau. L’ouverture du créneau suivant reste annoncée dans les deux cas.
- Avec `Mode=Maximum`, Jason atteint les niveaux 4/4/4 et Lucia 5/4/4 en force, cardio et concentration. Le cinquième niveau de force de Lucia modifie sa silhouette sans bonus de santé supplémentaire.

## Vérification et désinstallation

Après avoir chargé une sauvegarde, recherchez `TrainingPlus: KeepProgress active` ou `TrainingPlus: Maximum active` dans `mods\ViceHook.log`. En cas de problème, vérifiez la version du jeu, le fichier INI et les autres mods qui modifient les créneaux ou les notifications. Redémarrez complètement le jeu après chaque modification.

Pour désinstaller le mod, fermez le jeu et supprimez uniquement `TrainingPlus.asi` et `TrainingPlus.ini`.

[Signaler un problème](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/issues) · [Licences des projets tiers](../THIRD-PARTY-NOTICES.txt)
