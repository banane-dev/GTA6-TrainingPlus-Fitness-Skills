# TrainingPlus · Forme physique et compétences dans GTA VI

[**Télécharger la version 1.0.1 (ZIP)**](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0.1/TrainingPlus-1.0.1-VODKA.zip) · [ASI seul](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/releases/download/v1.0.1/TrainingPlus.asi) · [English](../README.md) · [Deutsch](Deutsch.md)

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

**GTA VI en mode Histoire 1.0.2.1** sous Windows x64 (build 1794606036). Mode solo uniquement. Utilisez une seule version de ViceHook.

1. Fermez le jeu et décompressez le ZIP.
2. Copiez `TrainingPlus.asi` et `TrainingPlus.ini` dans **un seul** dossier.
   - **VISE avec son interface ViceHook** — utilisez `plugins` à côté de l’exécutable, y compris sur VODKA Continued avec VISE. Sur LarpMoreBetter, il s’agit généralement de `bin\plugins`.
   - **ViceHook autonome** sur VODKA, larp ou un autre environnement compatible — activez les mods natifs et utilisez le dossier `mods` actif contenant `ViceHook.dll`.
3. Conservez votre fichier INI lors des mises à jour. Relancez le jeu en mode Histoire. Ouvrez l’application Fitness. Le réglage initial est `Mode=KeepProgress`. Faites une sauvegarde à part avant de choisir `Mode=Maximum`. Les niveaux enregistrés sont conservés.

**Erreur 1114 ou 126 ?** Vérifiez que le chargeur fournit ViceHook et qu’il existe une seule copie de ce fichier ASI. Après redémarrage, consultez `Vise.log` pour VISE ou `ViceHook.log` pour ViceHook autonome.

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

Après avoir chargé une sauvegarde, recherchez `TrainingPlus: KeepProgress active` ou `TrainingPlus: Maximum active` dans `Vise.log` ou `ViceHook.log`. En cas de problème, vérifiez la version du jeu, le fichier INI et les autres mods qui modifient les créneaux ou les notifications. Redémarrez complètement le jeu après chaque modification.

Pour désinstaller le mod, fermez le jeu et supprimez uniquement `TrainingPlus.asi` et `TrainingPlus.ini`.

[Signaler un problème](https://github.com/banane-dev/GTA6-TrainingPlus-Fitness-Skills/issues) · [Licences des projets tiers](../THIRD-PARTY-NOTICES.txt)
