---
layout: default
nav_order: 7
title: Tests et résultats
---

# Tests et résultats

## Synthèse

| Critère | Attendu | Mesuré | Validé |
|---|---|---|---|
| Programmation de la carte | Programme téléversé et exécuté | LED qui clignote à 1 Hz | ✅ |
| Lecture d'un bouton | Un appui = un seul événement | 1 ligne « Appui n°… » par appui | ✅ |
| Lecture du joystick | Valeur de -1 à +1, 0 au repos | Centre ≈ 1850, sens correct | ✅ |
| Son | Le buzzer sonne | Bip de 0,5 s (buzzer actif) | ✅ |
| Affichage | L'écran affiche le dessin de test | OK après soudure des broches et correction des couleurs | ✅ |
| Tous les modules ensemble | Joystick, bouton et écran en même temps | Point déplacé au joystick, bip au bouton, ≈ 60 images/s | ✅ |
| Circuit imprimé | DRC KiCad sans erreur | 0 erreur, 0 non connecté | ✅ |
| Carte soudée et fonctionnelle | Mêmes tests sur la carte | — | À faire |

## Test : lecture d'un bouton

**Critère visé :** un appui doit être compté **une seule fois**, même bouton maintenu.

**Méthode :** bouton sur D5 en `INPUT_PULLUP`, affichage du niveau puis d'un compteur d'appuis au moniteur série, avec un anti-rebond de 30 ms.

**Résultat :** `HIGH` au repos, `LOW` à l'appui ; une seule ligne « Appui n°… » par appui. Critère atteint.

## Test : lecture du joystick

**Critère visé :** une valeur de -1 à +1 sur chaque axe, 0 au repos.

**Méthode :** lecture brute de l'ADC (0 à 4095) au moniteur série, stick au repos puis en butée.

**Résultat :** au repos, l'axe X vaut **≈ 1850** et non 2048. On mesure donc le centre au démarrage (moyenne de 16 lectures), avec une zone morte de 300, puis on normalise :

$$
x = \frac{\text{valeur} - \text{centre}}{\text{course}} \quad \text{avec course} = \text{centre (côté bas) ou } 4095 - \text{centre (côté haut)}
$$

Chaque butée donne bien -1 ou +1, et le sens de l'axe est correct. Critère atteint.

## Test : écran

**Critère visé :** l'écran affiche le dessin de test (texte « PONG »).

**Méthode :** écran ST7789 câblé en SPI (SCK D9, MOSI D10, DC D8, RESET D7, CS à GND), programme de test avec la bibliothèque Adafruit ST7789.

**Résultat :**
- 1er essai : l'écran ne marchait qu'à moitié, parce que les **broches de la XIAO n'étaient pas soudées** (contact intermittent).
- Après soudure : affichage correct mais **couleurs inversées**, corrigé avec `invertDisplay()`.

Critère atteint.

## Test : circuit imprimé

**Critère visé :** le contrôle des règles de conception (DRC) de KiCad ne trouve aucune erreur.

**Résultat :** 0 erreur, 0 liaison non connectée. Il reste seulement des avertissements de sérigraphie, qui viennent de l'empreinte de la XIAO fournie par Seeed. Carte validée par l'enseignant le 15/12/2026.
