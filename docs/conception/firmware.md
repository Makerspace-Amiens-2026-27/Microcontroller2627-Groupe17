---
layout: default
title: Firmware
parent: Conception
nav_order: 3
---

# Firmware

## Architecture du code

Le programme suit le principe vu en TD : une **boucle de jeu non bloquante**.

```mermaid
graph TD
    S[setup : broches, écran, calibration du joystick] --> L{loop : 16 ms écoulées ?}
    L -- non --> L
    L -- oui --> E[Lire le joystick et les boutons]
    E --> M[Mettre à jour le jeu]
    M --> D[Redessiner seulement ce qui a bougé]
    D --> L
```

- **Environ 60 images par seconde** : `loop()` ne met à jour le jeu que toutes les 16 ms, mesurées avec `millis()`, sans `delay()`.
- **Boutons** : anti-rebond de 30 ms, un appui n'est compté qu'une fois.
- **Joystick** : centre mesuré au démarrage, zone morte, valeur normalisée de -1 à +1.
- **Affichage** : on efface l'ancienne position et on dessine la nouvelle, au lieu de redessiner tout l'écran (trop lent).

Le jeu Pong complet reste à écrire pour la carte soudée.

## Environnement

| | |
|---|---|
| Carte | Seeed Studio XIAO ESP32-S3 |
| Outils | VS Code + PlatformIO, framework Arduino |
| Bibliothèques | Adafruit ST7735 and ST7789 Library + Adafruit GFX (écran) |
| Brochage | `include/pins.h` (voir la page [Carte principale]({{ '/conception/electronique/carte-principale.html' | relative_url }})) |

Pour compiler et téléverser : ouvrir le dossier du projet dans VS Code, puis bouton **Upload** (→) de PlatformIO. Si le téléversement échoue : maintenir **BOOT**, rebrancher le câble, relâcher **BOOT** et relancer.

[📁 Code du firmware]({{ site.gh_edit_repository }}/tree/main/project/firmware){: .btn }
