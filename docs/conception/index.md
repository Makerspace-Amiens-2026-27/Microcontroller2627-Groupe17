---
layout: default
nav_order: 5
title: Conception
has_children: true
---

# Conception

## Architecture globale

```mermaid
graph LR
    USB[USB-C 5 V] --> XIAO[XIAO ESP32-S3]
    JOY[Joystick] -->|X, Y analogiques + appui| XIAO
    BTN[2 boutons] --> XIAO
    XIAO -->|SPI| ECRAN[Écran TFT ST7789]
    XIAO <-->|I2C| EXT[Connecteur d'extension]
```

- **USB-C** : alimente la console et sert aussi à téléverser le programme.
- **XIAO ESP32-S3** : fait tourner le jeu ; son régulateur fournit le 3,3 V à toute la carte.
- **Joystick et boutons** : les commandes du joueur, lues par la XIAO.
- **Écran TFT** : affiche le jeu, reçoit l'image par le bus SPI.
- **Connecteur I2C** : libre, pour ajouter un module plus tard.

Le détail de chaque partie est dans les sous-pages : [Électronique]({{ '/conception/electronique/' | relative_url }}), [Firmware]({{ '/conception/firmware.html' | relative_url }}), [Mécanique]({{ '/conception/mecanique/' | relative_url }}).
