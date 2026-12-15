---
layout: home
nav_order: 1
title: Accueil
permalink: /
---

# Console Pong

Une **petite console de jeu portable** qui fait tourner **Pong**, conçue et fabriquée pendant l'atelier microcontrôleur du MakerSpace d'UniLaSalle Amiens (2026-2027).

On tient la console à deux mains : le **joystick** déplace la raquette, deux **boutons** servent aux actions du jeu, et la partie s'affiche sur un **écran couleur TFT de 2,8"**. Le tout est piloté par un microcontrôleur **Seeed Studio XIAO ESP32-S3**, alimenté par son port USB-C.

[Notre repo GitHub]({{ site.gh_edit_repository }}){: .btn .btn-primary .fs-5 .mb-4 .mb-md-0 .mr-2 }
[La carte électronique]({{ '/conception/electronique/carte-principale.html' | relative_url }}){: .btn .fs-5 .mb-4 .mb-md-0 .mr-2 }
[Le journal de bord]({{ '/journal/' | relative_url }}){: .btn .fs-5 .mb-4 .mb-md-0 }

## La carte

![Vue 3D de la carte de la console Pong]({{ '/assets/images/2026-12-15-pcb-3d.png' | relative_url }})

| | |
|---|---|
| **Microcontrôleur** | Seeed Studio XIAO ESP32-S3 |
| **Commandes** | Joystick analogique 2 axes + 2 boutons poussoirs |
| **Affichage** | Écran TFT 2,8" SPI (ST7789) |
| **Extension** | Connecteur I2C pour ajouter un module |
| **Carte** | 90 × 50 mm, simple face, conçue sous KiCad |

## Le prototype

Avant de fabriquer la carte, la console a été montée sur plaque d'essai pour tester chaque élément (boutons, joystick, buzzer, écran) puis le jeu.

![Prototype de la console sur plaque d'essai]({{ '/assets/images/2026-11-24-prototype-pong.jpg' | relative_url }}){: width="400" }

## Où en est le projet

| Étape | État |
|---|---|
| Prise en main du microcontrôleur (TD 1 à 3) | Fait |
| Prototype sur plaque d'essai | Fait |
| Schéma électronique (KiCad) | Validé |
| Circuit imprimé (PCB) | Validé le 15/12/2026 |
| Soudure de la carte | Fait (15/12/2026) |
| Test de la carte soudée | Prochaine séance |
| Programme du jeu sur la carte | À faire |
| Boîtier | À faire |

## L'équipe

**Timothé Froumentin** et **Victor Fonte Nove Lamotte**, groupe 17, I2 UniLaSalle Amiens.
