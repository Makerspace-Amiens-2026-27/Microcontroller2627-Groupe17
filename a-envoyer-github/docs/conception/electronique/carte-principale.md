---
layout: default
title: Carte principale
parent: Électronique
grand_parent: Conception
nav_order: 1
---

# Carte principale de la console Pong

## Rôle

C'est la carte unique de la console : elle porte le microcontrôleur (**Seeed Studio XIAO ESP32-S3**), les commandes du joueur (**joystick** et **deux boutons**), le connecteur de l'**écran TFT SPI** et un connecteur **I2C** pour ajouter un module plus tard. Elle est alimentée par le port USB-C de la XIAO, qui fournit le **3,3 V** à tout le reste.

| Sous-ensemble | Composants | Rôle |
|---|---|---|
| Microcontrôleur | U1, C1 | Fait tourner le jeu ; C1 découple son alimentation 3,3 V |
| Commandes | JOY1, SW1, SW2 | Déplacer la raquette et les actions du jeu |
| Affichage | J1 + écran ST7789 | Affiche le jeu, relié en SPI |
| Extension | J2, R1, R2 | Bus I2C avec ses résistances de tirage |
| Témoin | D1, R3 | LED allumée quand la carte est alimentée |

Carte de **90 × 50 mm**, **une seule face cuivrée** (toutes les pistes sur F.Cu, aucun via), plan de masse GND sur cette même face, 4 trous de fixation M3. **Carte validée par l'enseignant le 15/12/2026.**
Placement (vue de dessus) : **joystick et boutons à gauche**, **XIAO au centre**, **connecteur de l'écran J1 sur le bord droit**, connecteur I2C J2 et ses résistances en bas, LED témoin en haut.
Le détail de la conception, séance par séance, est dans le [journal de bord](../../journal/).

## Schéma

{% include kicad.html src="assets/kicad/MicroControleurs.kicad_sch" controles="full" hauteur="700px" %}

## PCB

{% include kicad.html src="assets/kicad/MicroControleurs.kicad_pcb" controles="full" hauteur="700px" %}

| Vue 2D (KiCad) | Vue 3D (KiCad) |
|---|---|
| ![PCB en 2D](../../assets/images/2026-12-15-pcb-2d.png) | ![PCB en 3D](../../assets/images/2026-12-15-pcb-3d.png) |

| Règle | Valeur |
|---|---|
| Pistes de signal | 0,25 mm |
| Pistes d'alimentation (+3V3, GND) | 0,5 mm |
| Isolement minimum | 0,2 mm |
| Vias | Ø 0,7 mm, perçage 0,3 mm |
| Plan de masse | GND sur F.Cu (dans l'espace libre entre les pistes), isolement 0,3 mm, freins thermiques |
| Routage | Une seule face (F.Cu) : 139 segments de piste, 0 via |
| DRC | 0 erreur, 0 non connecté |

Les fichiers KiCad complets (projet, schéma, PCB et bibliothèques) sont dans `project/ecad/console-pong/`.

## Nomenclature

Extraite du schéma KiCad.

| Référence | Composant | Valeur / réf. exacte | Quantité | Source |
|---|---|---|---|---|
| U1 | Microcontrôleur | Seeed Studio XIAO ESP32-S3, monté sur ses broches (empreinte `XIAO-ESP32-S3-DIP`) | 1 | Stock MakerSpace |
| JOY1 | Joystick analogique 2 axes + bouton | SparkFun Thumb Joystick COMP-09744 | 1 | Stock MakerSpace |
| SW1, SW2 | Bouton poussoir CMS | C&K série KMR2 (empreinte `SW_Push_KMR2`) | 2 | Stock MakerSpace |
| R1, R2 | Résistance CMS 1206 (tirage I2C) | 4,7 kΩ | 2 | Stock MakerSpace |
| R3 | Résistance CMS 1206 (LED) | 1 kΩ | 1 | Stock MakerSpace |
| C1 | Condensateur céramique CMS 1206 | 100 nF | 1 | Stock MakerSpace |
| D1 | LED CMS 1206 (3216 métrique) | LED témoin | 1 | Stock MakerSpace |
| J1 | Connecteur de l'écran | Barrette femelle 1 × 14, pas 2,54 mm, verticale | 1 | Stock MakerSpace |
| — (sur J1) | Écran | TFT 2,8" SPI, contrôleur ST7789, module 14 broches | 1 | Stock MakerSpace |
| J2 | Connecteur I2C | Barrette mâle 1 × 4, pas 2,54 mm, verticale | 1 | Stock MakerSpace |
| H1 à H4 | Trous de fixation | M3 (Ø 3,2 mm), vis et entretoises M3 | 4 | Stock MakerSpace |

## Brochage

Rédigé à partir de [`project/firmware/console-pong/include/pins.h`]({{ site.gh_edit_repository }}/blob/main/project/firmware/console-pong/include/pins.h), qui fait foi.

| Broche | Nom dans le code | Composant | Sous-ensemble | Remarque |
|---|---|---|---|---|
| D0 (GPIO1) | `PIN_JOY_X` | JOY1, axe horizontal | Commandes | Entrée analogique (ADC1), 0–3,3 V, centre mesuré ≈ 1850 |
| D1 (GPIO2) | `PIN_JOY_Y` | JOY1, axe vertical | Commandes | Entrée analogique (ADC1), 0–3,3 V |
| D2 (GPIO3) | `PIN_JOY_SEL` | JOY1, appui | Commandes | Entrée, `INPUT_PULLUP`, actif à LOW ; GPIO3 est une broche de configuration au démarrage (sans effet en usage normal) |
| D3 (GPIO4) | `PIN_I2C_SDA` | J2 broche 3 | Extension | I2C, tirage 4,7 kΩ (R1) vers 3,3 V |
| D4 (GPIO5) | `PIN_I2C_SCL` | J2 broche 4 | Extension | I2C, tirage 4,7 kΩ (R2) vers 3,3 V |
| D5 (GPIO6) | `PIN_BTN_1` | SW1 | Commandes | Entrée, `INPUT_PULLUP`, actif à LOW, anti-rebond logiciel |
| D6 (GPIO43) | `PIN_BTN_2` | SW2 | Commandes | Entrée, `INPUT_PULLUP`, actif à LOW ; c'est la broche TX de l'UART0 : ne pas appuyer pendant le démarrage *(choix à confirmer avec l'enseignant)* |
| D7 (GPIO44) | `PIN_TFT_RST` | J1 broche 4 | Affichage | Sortie, remise à zéro de l'écran (actif à LOW) |
| D8 (GPIO7) | `PIN_TFT_DC` | J1 broche 5 | Affichage | Sortie : LOW = commande, HIGH = donnée |
| D9 (GPIO8) | `PIN_TFT_SCK` | J1 broche 7 | Affichage | Horloge SPI ; D9 est la MISO par défaut de la XIAO, donc `SPI.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI)` |
| D10 (GPIO9) | `PIN_TFT_MOSI` | J1 broche 6 | Affichage | Données SPI vers l'écran |
| — | `PIN_TFT_CS` = -1 | J1 broche 3 | Affichage | CS relié à GND : l'écran est toujours sélectionné (mode SPI 3) |
| 3V3 | — | J1 broche 8 | Affichage | Rétroéclairage toujours allumé |
| 3V3 | — | D1 + R3 | Témoin | LED d'alimentation, pas pilotée par le code |

```mermaid
flowchart LR
  subgraph Commandes
    JOY[Joystick JOY1]
    SW1[Bouton SW1]
    SW2[Bouton SW2]
  end
  subgraph Microcontroleur[XIAO ESP32-S3]
    MCU((U1))
  end
  subgraph Affichage
    TFT[Écran ST7789 sur J1]
  end
  subgraph Extension
    I2C[Connecteur J2]
  end
  JOY -- "X : D0, Y : D1, SEL : D2" --> MCU
  SW1 -- D5 --> MCU
  SW2 -- D6 --> MCU
  MCU -- "SCK : D9, MOSI : D10, DC : D8, RST : D7" --> TFT
  MCU <-- "SDA : D3, SCL : D4" --> I2C
```

## Montage réel

Prototype sur plaque d'essai (séance du 24/11), avant la fabrication de la carte : la XIAO, les commandes et l'écran câblés avec des fils, et le jeu Pong qui s'affiche.

![Prototype de la console sur plaque d'essai](../../assets/images/2026-11-24-prototype-pong.jpg)
