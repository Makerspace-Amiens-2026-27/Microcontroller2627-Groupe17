---
layout: default
title: "2026-12-03 : placement, routage et finitions du PCB"
parent: Journal de bord
nav_order: 7
---

# 2026-12-03 : placement, routage et finitions du PCB

**Séance :** planifiée · **Durée :** 1 h 30
**Présents :** Timothé Froumentin, Victor Fonte Nove Lamotte
**Tutoriel suivi :** [Concevoir la carte de la console](https://doc.makerspace-amiens.fr/workshops/microcontroleur/tutorials/conception-carte-kicad/) (étape 4 : PCB)

## Fait

- **Carte de 90 × 50 mm** avec son contour sur la couche **Edge.Cuts**.
- **Composants placés** sur la carte, puis **replacés** après le passage de l'enseignant (Adrien) : le premier placement n'était pas ergonomique.
- **Toutes les liaisons routées sur une seule face (F.Cu)**, comme demandé en fin de séance : 139 segments de piste, **0 via**, **0 non routé**.
- **Plan de masse GND** sur la face avant (F.Cu), dans tout l'espace laissé libre par les pistes.
- **4 trous de fixation M3** dans les coins (H1 à H4).
- **Sérigraphie lisible** : noms des composants, « ECRAN » à côté du connecteur de l'écran, titre, groupe, révision et noms du binôme.
- **DRC : 0 erreur, 0 non connecté.**
- **Captures 2D et 3D** de la carte.
- **Page de la carte** rédigée selon [Documenter une carte électronique](https://doc.makerspace-amiens.fr/workshops/methodologie-de-projet/tutorials/documenter-carte-electronique/) : schéma et PCB affichés sur le site, nomenclature, brochage (`pins.h`) et photo du prototype. Voir [Carte principale]({{ '/conception/electronique/carte-principale.html' | relative_url }}).

![Carte vue dans l'éditeur de PCB]({{ '/assets/images/2026-12-15-pcb-2d.png' | relative_url }})

![Carte en 3D]({{ '/assets/images/2026-12-15-pcb-3d.png' | relative_url }})

## Comment ça marche

### Les couches du PCB

| Couche | Rôle | Couleur dans KiCad |
|---|---|---|
| **F.Cu** | Cuivre de la face avant : pistes et pastilles des composants CMS | rouge |
| **B.Cu** | Cuivre de la face arrière : **pas utilisé**, la carte est fabriquée en simple face | bleu |
| **F.Silkscreen** | Textes et dessins blancs imprimés sur la carte | jaune |
| **Edge.Cuts** | Contour de découpe de la carte | jaune clair |

Une piste ne peut pas en croiser une autre sur la même face. Sur une carte deux faces, on passe de l'autre côté avec un **via** (trou métallisé). Notre carte est **simple face** : aucun via possible, donc il faut trouver un chemin pour chaque piste sans jamais en croiser une autre. C'est le placement des composants qui rend ça possible ou non.

### Largeur des pistes

| Classe | Liaisons | Largeur |
|---|---|---|
| **Power** | +3V3 et GND | **0,5 mm** |
| **Default** | tous les signaux (joystick, boutons, I2C, SPI de l'écran, LED) | **0,25 mm** |

Isolement minimum entre deux pistes : **0,2 mm**. Vias : **0,7 mm** de diamètre, trou de **0,3 mm**.
Les pistes d'alimentation sont plus larges parce que tout le courant de la carte y passe ; les signaux transportent très peu de courant. KiCad choisit la largeur tout seul selon la classe de la liaison (Fichiers → Configuration de la carte → Classes d'équipotentielles).

### Le plan de masse

On remplit tout l'espace libre de la face cuivrée avec du cuivre relié à GND, en laissant un espace autour des autres pistes. Toutes les pastilles GND traversantes y sont reliées directement par de petits ponts (**freins thermiques**), qui empêchent la chaleur de partir dans tout le plan pendant la soudure. Le plan de masse réduit aussi les parasites.

### Le DRC

Le **Contrôle des Règles de Conception** (Inspecter → Contrôleur des règles) vérifie que la carte est fabricable : pistes assez larges, assez espacées, rien hors du contour, toutes les liaisons faites. Les **erreurs** bloquent la fabrication ; les **avertissements** sont des conseils.

## Comment on a fait

### 1. Contour et placement

- Rectangle de **90 × 50 mm** sur **Edge.Cuts** (de X 102,5 / Y 43,5 à X 192,5 / Y 93,5).
- **Premier placement** : écran à gauche, joystick au centre, XIAO et boutons à droite, tout groupé pour des liaisons courtes. Adrien l'a refusé : la console était « à l'envers » et le joystick et les boutons n'étaient pas là où tombent les doigts.
- **Placement final** (déplacé avec **M**, tourné avec **R**) :

| Zone | Composants |
|---|---|
| Gauche | Joystick JOY1, boutons SW1 et SW2 juste en dessous |
| Centre | XIAO ESP32-S3 (U1), tournée de 90° |
| Bord droit | Connecteur de l'écran J1 (« ECRAN ») |
| Bas | Connecteur I2C J2 avec R1 et R2 de chaque côté |
| Haut | LED témoin D1 et sa résistance R3 |

- **C1 collé aux broches 3V3 et GND de la XIAO**, comme demandé par l'enseignant.
- La XIAO utilise maintenant l'empreinte **`XIAO-ESP32-S3-DIP`** (montée sur ses broches) au lieu de la version CMS.

### 2. Routage

Routage automatique avec **Freerouting** (le plan est exporté au format Specctra, routé, puis réimporté dans KiCad), avec les classes Power et Default ci-dessus. Il a été refait deux fois :

1. après le nouveau placement, sur les deux faces (1 via) ;
2. en fin de séance, on nous a demandé de **tout router sur la face avant (F.Cu)**, pour une fabrication en simple face. Sans via, le +3V3 du joystick faisait une boucle qui enfermait sa broche GND de gauche : on a d'abord posé une piste GND de cette broche vers le bord gauche de la carte, puis relancé le routage. Résultat : 139 segments, **0 via**, 0 liaison manquante, et le plan de masse fait un seul bloc qui relie toutes les pastilles GND.

Pour retoucher une piste à la main :

| Action | Touche |
|---|---|
| Tracer une piste | **X**, clic sur la pastille de départ, clics pour les coudes, clic sur l'arrivée |
| Poser un via et changer de face | **V** pendant le tracé |
| Changer de largeur | **W** |
| Sélectionner toute une piste | **U** |
| Faire glisser une piste | **D** |

### 3. Plan de masse

Couche **F.Cu** → **Placer → Zone remplie** → net **GND**, isolement **0,3 mm**, épaisseur minimale **0,25 mm**, connexion des pads en **freins thermiques** (0,5 mm) → clic sur les 4 coins de la carte → **B** pour remplir.

### 4. Trous de fixation

**A** → empreinte `MountingHole_3.2mm_M3`, posée 4 fois et placée par double-clic à 3,5 mm des bords :

| Trou | X | Y |
|---|---|---|
| H1 (haut gauche) | 106 | 47 |
| H2 (haut droit) | 189 | 47 |
| H3 (bas gauche) | 106 | 90 |
| H4 (bas droit) | 189 | 90 |

Puis **B** pour que le plan de masse s'écarte des trous.

### 5. Sérigraphie

- Textes replacés à côté de leur composant après le nouveau placement : R1 et R2 à la verticale de part et d'autre de J2, SW1 à gauche et SW2 à droite de leur bouton, C1, D1, R3 et U1 au-dessus, JOY1 rendu visible et agrandi.
- Textes des trous cachés (ils dépassaient de la carte) et valeurs des composants cachées (couche F.Fab, non imprimée).
- Ajout de « ECRAN » le long de J1, du titre « Console Pong - Groupe 17 - Rev 1.0 » et de nos noms.

### 6. DRC

- **0 erreur, 0 non connecté.**
- Il reste des avertissements **« Sérigraphie tronquée par masque de soudure » sur U1** : le contour dessiné dans l'empreinte XIAO de Seeed passe sur ses propres pastilles. Ça vient de l'empreinte du fabricant ; à la fabrication, ces bouts de sérigraphie sont simplement retirés.

### Problèmes rencontrés

| Problème | Cause | Solution |
|---|---|---|
| Le premier routage a disparu | KiCad était resté ouvert sur l'ancienne version et l'a réenregistrée par-dessus | Fermer l'éditeur de PCB **sans enregistrer** avant de recharger un fichier modifié |
| Contour de la carte sur la couche **F.Cu** au lieu d'Edge.Cuts | Mauvaise couche choisie au moment de tracer le rectangle | Rectangle remis sur Edge.Cuts |
| Placement refusé par l'enseignant | Composants placés pour avoir des pistes courtes, sans penser à la prise en main | Joystick et boutons regroupés à gauche, écran à droite, puis routage refait |
| Routage sur une seule face impossible au premier essai | Sans via, le +3V3 du joystick encerclait une broche GND | Piste GND posée d'abord de cette broche vers le bord, puis routage relancé |
| Impossible de sélectionner quoi que ce soit | Le **Filtre de sélection** (en bas à droite) était décoché, sauf « Points » | Recocher « Tous les éléments » |

## Pourquoi

- **Placement pensé pour les mains** : on place d'abord ce que l'utilisateur touche (joystick, boutons) et ce qu'il regarde (écran), puis l'électronique autour ; les pistes s'adaptent au placement, pas l'inverse.
- **Simple face** : demandé pour la fabrication au Makerspace ; pas de vias à percer ni à métalliser.
- **Pistes d'alimentation à 0,5 mm** : moins de chute de tension et pas d'échauffement ; **signaux à 0,25 mm** : ça laisse de la place pour passer entre les pastilles.
- **Plan de masse sur la face cuivrée** : une seule surface relie toutes les masses, ce qui évite de tracer 15 liaisons GND et réduit les parasites.
- **Freins thermiques** : les pastilles GND restent faciles à souder au fer.
- **Trous M3 à 3,5 mm des bords** : la vis et sa tête tiennent sur la carte sans toucher les pistes.
- **Sérigraphie claire** : au moment de souder, on sait tout de suite où va chaque composant ; le titre et la révision identifient la carte.

## Reste à faire

- [ ] Montrer la carte à l'enseignant : **validation 2**.
- [ ] Vérifier avec l'écran réel qu'il ne recouvre pas la XIAO ni les commandes une fois branché sur J1.
- [ ] Poser la question de D6 (broche TX de l'UART0) à l'enseignant.
- [ ] Préparer les fichiers de fabrication (Gerber) quand la carte est validée.
