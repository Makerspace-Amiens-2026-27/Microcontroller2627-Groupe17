---
layout: default
title: Fabrication et assemblage
nav_order: 6
has_children: true
---

# Fabrication et assemblage

Cette section explique comment **souder et monter la carte** de la console. La carte nue (circuit imprimé) est fabriquée et fournie par le MakerSpace. Les références ci-dessous sont celles de cette carte fournie : elles diffèrent un peu de notre propre conception (page [Carte principale]({{ '/conception/electronique/carte-principale.html' | relative_url }})), qui a servi d'exercice de conception.

## Matériel

| Réf. | Composant | Valeur | Qté |
|---|---|---|---|
| U1 | Seeed Studio XIAO ESP32-S3 + 2 barrettes mâles 1 × 7 | — | 1 |
| SW5 | Joystick analogique SparkFun COMP-09744 | — | 1 |
| SW1, SW2 | Bouton poussoir CMS 6,2 × 6,2 mm | — | 2 |
| R1, R4 | Résistance CMS 1206 | 1 kΩ | 2 |
| R2, R3 | Résistance CMS 1206 | 4,7 kΩ | 2 |
| C2, C3 | Condensateur CMS 1206 | 100 nF | 2 |
| C4 | Condensateur CMS 1206 | 10 µF | 1 |
| D1 | LED CMS 1206 | rouge | 1 |
| J1 | Barrette mâle 1 × 14, pas 2,54 mm | — | 1 |
| J3 | Barrette mâle coudée 1 × 4, pas 2,54 mm | — | 1 |
| — | Écran TFT 2,8" SPI ST7789 | — | 1 |
| — | Vis M3 + entretoises | — | 4 |

## Outils

- Fer à souder, étain, flux
- Pince brucelles (pour les CMS), pince coupante
- Tresse à dessouder (pour corriger un pont d'étain)
- Multimètre (vérification des courts-circuits)

## Étapes

1. [Préparation]({{ '/fabrication/etape-1.html' | relative_url }}) : vérifier la carte et trier les composants.
2. [Soudure et test]({{ '/fabrication/etape-2.html' | relative_url }}) : souder dans le bon ordre puis tester.

## Fichiers de fabrication

- [Projet KiCad de la carte]({{ site.gh_edit_repository }}/tree/main/project/ecad)
