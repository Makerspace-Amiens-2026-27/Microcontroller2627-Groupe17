---
layout: default
title: "2026-12-01 : empreintes, ERC final et retours de l'enseignant"
parent: Journal de bord
nav_order: 6
---

# 2026-12-01 : empreintes, ERC final et retours de l'enseignant

**Séance :** planifiée · **Durée :** 1 h 30
**Présents :** Timothé Froumentin, Victor Fonte Nove Lamotte
**Tutoriel suivi :** [Concevoir la carte de la console](https://doc.makerspace-amiens.fr/workshops/microcontroleur/tutorials/conception-carte-kicad/) (fin de l'étape 2, étape 3 : ERC et validation 1)

## Fait

- **Empreinte attribuée à chaque composant** (11 composants), XIAO en version **SMD**.
- **Cartouche rempli** (titre, date, révision, groupe, auteurs, description).
- **ERC : 0 erreur, 0 avertissement.**
- **Schéma exporté en PDF** et **projet KiCad complet mis sur GitHub** (schéma, PCB, tables de bibliothèques et dossier `kicad-library`).
- **Schéma présenté à l'enseignant**, qui a demandé deux améliorations de lisibilité, faites dans la foulée.

## Comment ça marche

### Symbole et empreinte

Un composant KiCad a deux faces : le **symbole** (son dessin dans le schéma) et l'**empreinte** (ses pastilles de cuivre sur le circuit imprimé). Tant qu'un symbole n'a pas d'empreinte, il ne peut pas apparaître sur le PCB. L'empreinte s'écrit `Bibliothèque:Nom`, par exemple `Makerspace-Amiens:R_1206`.

### Le tableau des champs

L'outil **Outils → Éditer les Champs des Symboles** affiche tous les composants dans un tableau (référence, valeur, empreinte…). Il permet de remplir toutes les empreintes au même endroit, et regroupe automatiquement les composants identiques (R1 et R2 sur une seule ligne, par exemple).

### Le cartouche

Le cadre en bas à droite de la feuille identifie le document : titre, date, révision, auteurs. Il se remplit dans **Fichiers → Ajustage Page…** et apparaît sur le PDF.

### Des bibliothèques qui voyagent avec le projet

Les tables `sym-lib-table` et `fp-lib-table` désignent les bibliothèques par un chemin relatif `${KIPRJMOD}/kicad-library/…` (le dossier du projet). Il suffit que le dossier `kicad-library` soit à côté du fichier `.kicad_pro` pour que le projet s'ouvre sur n'importe quel ordinateur, sans rien installer.

## Comment on a fait

### 1. Les empreintes

Dans **Outils → Éditer les Champs des Symboles**, colonne *Footprint* (à faire défiler vers la droite) :

| Composant | Empreinte |
|---|---|
| U1 (XIAO) | `Seeed-XIAO:XIAO-ESP32-S3-SMD` |
| JOY1 | `Makerspace-Amiens:Joystick` |
| SW1, SW2 | `Makerspace-Amiens:SW_Push_KMR2` |
| R1, R2, R3 | `Makerspace-Amiens:R_1206` |
| C1 | `Makerspace-Amiens:C_1206` |
| D1 | `LED_SMD:LED_1206_3216Metric` |
| J1 (écran) | `Connector_PinSocket_2.54mm:PinSocket_1x14_P2.54mm_Vertical` |
| J2 (I2C) | `Connector_PinHeader_2.54mm:PinHeader_1x04_P2.54mm_Vertical` |

Les empreintes par défaut de la XIAO (`xiao:…`) et du joystick (`sparkfun-switch:…`) pointaient vers des bibliothèques absentes : c'étaient les 2 avertissements de l'ERC de la séance précédente.

### 2. Le cartouche

| Champ | Valeur |
|---|---|
| Titre | Console Pong – carte principale |
| Date | 2026-12-01 |
| Révision | 1.0 |
| Société | UniLaSalle Amiens – MakerSpace – Groupe 17 |
| Commentaire 1 | Timothé Froumentin, Victor Fonte Nove Lamotte |
| Commentaire 2 | XIAO ESP32-S3, écran ST7789 SPI, joystick, 2 boutons, I2C |

### 3. ERC et PDF

- **Inspecter → Contrôle des Règles Électriques → Exécuter l'ERC** : 0 erreur, 0 avertissement.
- Deux **PWR_FLAG** ajoutés à côté de C1, sur le +3V3 et sur le GND.
- **Fichiers → Tracer…**, format PDF, « Tracer la feuille de dessin » coché → `MicroControleurs.pdf`.

### 4. Mise en ligne

Par **Add file → Upload files** sur GitHub : `MicroControleurs.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `sym-lib-table`, `fp-lib-table`, le dossier `kicad-library` et le PDF. Vérification ensuite sur une copie fraîche du dépôt : les 5 bibliothèques du projet et toutes les empreintes sont bien trouvées.

### 5. Retours de l'enseignant

| Remarque | Ce qu'on a changé |
|---|---|
| Placer les résistances à côté de ce qu'elles servent | R1 et R2 déplacées **à côté de J2**, reliées par des fils aux lignes SDA et SCL du connecteur, et à un +3V3 commun |
| Relier le 3V3 du condensateur à la XIAO | C1 placé **à côté de la XIAO**, relié **par des fils** directement à 3V3_OUT (broche 12) et GND (broche 13) |

En déplaçant R1 et R2, le symbole +3V3 de la broche 2 de J2 s'est détaché : R1, R2 et J2.2 n'étaient plus alimentés. On l'a repéré en revérifiant les liaisons signal par signal, puis corrigé en reposant un +3V3 sur ce fil. Vérification finale : tous les signaux relient les bons composants, aucun court-circuit.

## Pourquoi

- **XIAO en SMD** : l'empreinte SMD a exactement les 25 pastilles du symbole (y compris celles du dessous) ; la XIAO sera soudée à plat sur la carte par ses bords. *(Choix à confirmer avec l'enseignant.)*
- **Composants CMS en 1206** : demandé par le cahier des charges ; c'est une taille facile à souder à la main.
- **Connecteurs au pas de 2,54 mm** : même pas que les broches de l'écran et des modules I2C.
- **Résistances à côté de J2** : sur le schéma, on voit tout de suite que ce sont les tirages du bus I2C ; c'est aussi là qu'elles iront sur le PCB.
- **C1 relié par un fil à la XIAO** : le schéma montre que le découplage est collé à la broche d'alimentation, et pas « quelque part sur le +3V3 ». Sur le PCB, il faudra le placer au plus près de cette broche.
- **Revérifier après chaque modification** : déplacer un composant peut détacher un fil ou un symbole sans que rien ne le montre ; une vérification signal par signal l'a mis en évidence.
- **Projet complet sur GitHub** : Victor et l'enseignant peuvent l'ouvrir chez eux, et l'historique garde chaque version.

## Reste à faire

- [ ] Relancer l'ERC après les modifications demandées par l'enseignant.
- [ ] Réexporter le PDF et le remettre sur GitHub avec le nouveau `MicroControleurs.kicad_sch`.
- [ ] Faire valider le schéma : **validation 1**.
- [ ] Poser la question de D6 (broche TX de l'UART0) à l'enseignant.
- [ ] Étape 4 : préparer le PCB (contour 90 × 50 mm, trous M3, règles de conception).
