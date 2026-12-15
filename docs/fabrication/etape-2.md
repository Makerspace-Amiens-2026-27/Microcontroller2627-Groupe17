---
layout: default
title: "Étape 2 : soudure et test"
parent: Fabrication et assemblage
nav_order: 2
---

# Étape 2 : soudure et test

## Procédure

On soude **des composants les plus bas aux plus hauts**, pour que la carte reste à plat sur la table :

1. **Résistances et condensateurs CMS** (R1 à R4, C2 à C4) : étamer une pastille, poser le composant à la brucelle en refondant cette soudure, puis souder l'autre côté.
2. **LED D1**, dans le bon sens (cathode côté GND).
3. **Boutons SW1 et SW2**.
4. **Barrettes** J1 (écran) et J3 (I2C), et les barrettes de la **XIAO**.
5. **Joystick SW5** en dernier, c'est le composant le plus haut.
6. **Nettoyer la carte** dans un bain pour retirer les résidus de flux, puis la laisser sécher complètement avant de la brancher.

## Vérifications

- Chaque soudure est **brillante et en forme de petit cône**, pas une boule terne.
- **Aucun pont d'étain** entre deux pastilles voisines.
- **Au multimètre, avant de brancher** : pas de court-circuit entre 3,3 V et GND.
- Brancher l'USB-C : la **LED D1 s'allume**.
- Téléverser les programmes de test des TD : boutons, joystick puis écran.

## Problèmes fréquents

| Problème | Solution |
|---|---|
| Un montage qui ne marche « qu'à moitié » | Vérifier d'abord les soudures (c'était notre problème avec les broches de la XIAO non soudées) |
| Pont d'étain entre deux pastilles | Ajouter du flux et retirer l'étain avec la tresse à dessouder |
| La LED ne s'allume pas | Vérifier son sens et la soudure de R1 |
| Couleurs de l'écran inversées | `tft.invertDisplay()` dans le code |
