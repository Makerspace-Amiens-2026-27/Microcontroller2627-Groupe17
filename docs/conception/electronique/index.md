---
layout: default
title: Électronique
parent: Conception
nav_order: 2
has_children: true
---

# Électronique

Toute l'électronique tient sur **une seule carte** de 90 × 50 mm : la XIAO ESP32-S3, le joystick, deux boutons, le connecteur de l'écran et un connecteur I2C. Le schéma, le PCB, la nomenclature et le brochage sont sur la page [Carte principale]({{ '/conception/electronique/carte-principale.html' | relative_url }}).

```mermaid
graph LR
    USB[USB-C 5 V] --> REG[Régulateur de la XIAO]
    REG -->|3,3 V| XIAO[XIAO ESP32-S3]
    REG -->|3,3 V| ECRAN[Écran + rétroéclairage]
    REG -->|3,3 V| JOY[Joystick]
    REG -->|3,3 V| LED[LED témoin]
```

## Alimentation

| | |
|---|---|
| Source | Port USB-C de la XIAO (5 V), ordinateur ou chargeur |
| Tension de la carte | 3,3 V, fournie par le régulateur intégré à la XIAO |
| Batterie | Aucune : la console fonctionne branchée |
| Consommation | À mesurer sur la carte soudée (le plus gros consommateur est le rétroéclairage de l'écran) |

Toutes les entrées de l'ESP32-S3 acceptent au maximum **3,3 V** : rien n'est branché sur le 5 V.

[📁 Fichiers KiCad]({{ site.gh_edit_repository }}/tree/main/project/ecad){: .btn }
