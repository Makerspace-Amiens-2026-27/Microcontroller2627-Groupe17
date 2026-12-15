---
layout: default
nav_order: 4
title: Études et choix techniques
---

# Études et choix techniques

## Recherche de l'existant

| Solution étudiée | Source | Avantages | Inconvénients | Ce qu'on retient |
|---|---|---|---|---|
| Nintendo Game Boy | Produit du commerce | Prise en main à deux mains éprouvée : croix à gauche, boutons A/B à droite, écran au centre | Trop complexe pour nous | La disposition des commandes |
| Arduboy | Console libre (open source) | Très simple, un microcontrôleur et un petit écran | Écran monochrome minuscule, boutons seulement | On peut faire une console avec très peu de composants |
| ODROID-GO | Console à base d'ESP32 | ESP32 + écran couleur SPI, comme nous | Carte grande et chère | Un ESP32 suffit largement pour des jeux 2D |

## Pré-étude de faisabilité

Avant de dessiner la carte, chaque élément a été testé **sur plaque d'essai** pendant les TD (détails dans le [journal de bord]({{ '/journal/' | relative_url }}) et la page [Tests et résultats]({{ '/tests.html' | relative_url }})) :

- **Bouton** : lecture fiable avec la résistance de tirage interne et un anti-rebond de 30 ms.
- **Joystick** : lu par l'ADC de 0 à 4095 ; centre réel ≈ 1850 au lieu de 2048, d'où une calibration au démarrage et une zone morte.
- **Buzzer** : c'est un buzzer actif, il ne fait qu'une seule note.
- **Écran** : fonctionne en SPI une fois les broches de la XIAO soudées ; couleurs inversées corrigées dans le code.
- **Tout ensemble** : un point se déplace à l'écran avec le joystick et le bouton fait un bip, à environ 60 images par seconde.

## Choix techniques

```mermaid
graph LR
    A[FP1 : jouer à Pong] --> B[Calculer le jeu]
    A --> C[Commander]
    A --> D[Afficher]
    B --> B1[XIAO ESP32-S3]
    C --> C1[Joystick analogique]
    C --> C2[2 boutons poussoirs]
    D --> D1[Écran TFT SPI ST7789]
```

### Choix : le microcontrôleur

**Contexte :** il faut lire le joystick (2 entrées analogiques), les boutons, et envoyer assez vite les images à l'écran.

**Options possibles :** une carte Arduino classique, ou la XIAO ESP32-S3 de la mallette.

**Choix retenu et pourquoi :** la **XIAO ESP32-S3**, fournie par l'atelier : très petite, rapide, USB-C intégré (programmation et alimentation par le même câble), ADC 12 bits et bus SPI matériel.

**Compromis acceptés :** seulement 11 broches utilisables, qu'il faut répartir avec soin (voir le brochage sur la page [Carte principale]({{ '/conception/electronique/carte-principale.html' | relative_url }})).

### Choix : l'écran

**Contexte :** l'écran doit être en couleur et assez grand pour jouer.

**Choix retenu et pourquoi :** un **TFT 2,8" à contrôleur ST7789** en SPI. Sa broche CS est reliée à la masse (écran toujours sélectionné) pour économiser une broche de la XIAO.

**Compromis acceptés :** il faut piloter l'écran en mode SPI 3, et l'écran occupe une grande place sur la carte.

### Choix : la carte simple face

**Contexte :** la carte est fabriquée au MakerSpace.

**Choix retenu et pourquoi :** **toutes les pistes sur une seule face** (F.Cu), sans via, comme demandé pour la fabrication.

**Compromis acceptés :** le routage est plus difficile, car aucune piste ne peut en croiser une autre ; c'est le placement des composants qui le rend possible.
