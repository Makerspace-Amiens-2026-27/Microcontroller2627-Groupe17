---
layout: default
nav_order: 2
title: Objectifs du projet
---

# Objectifs du projet

## Contexte

Le projet est réalisé dans le cadre de l'**atelier microcontrôleur du MakerSpace d'UniLaSalle Amiens** (I1, année 2026-2027), en binôme. Le sujet commun de l'atelier : concevoir et fabriquer une **console de jeu portable** autour d'un microcontrôleur, de la prise en main de la carte jusqu'au circuit imprimé soudé.

## Problème et public cible

Faire une console **simple, tenue à deux mains**, sur laquelle on peut jouer à **Pong** sans ordinateur : on la branche en USB-C et on joue. Elle s'adresse à n'importe qui (pas besoin de savoir programmer pour jouer) et sert aussi de **support d'apprentissage** de l'électronique et de la programmation embarquée.

## Cahier des charges

**FP** : fonction principale (ce que la console doit faire). **FC** : fonction contrainte (ce à quoi elle doit s'adapter). Flexibilité de F0 (impératif) à F3 (négociable).

| Fonction | Critère | Niveau attendu | Flexibilité |
|---|---|---|---|
| FP1 : jouer à Pong | Le jeu tourne sur la console seule | Partie jouable de bout en bout | F0 |
| FP2 : commander la raquette | Commandes disponibles | 1 joystick analogique 2 axes + 2 boutons | F0 |
| FP3 : afficher le jeu | Écran couleur | TFT 2,8", animation fluide (≈ 60 images/s) | F1 |
| FC1 : s'alimenter | Source d'énergie | USB-C de la XIAO (5 V), pas de batterie | F1 |
| FC2 : se tenir en main | Placement | Joystick sous un pouce, boutons sous l'autre, écran visible entre les deux | F1 |
| FC3 : être fabricable au MakerSpace | Circuit imprimé | 90 × 50 mm, simple face, composants du stock | F0 |
| FC4 : pouvoir évoluer | Extension | Connecteur I2C libre pour ajouter un module | F2 |
