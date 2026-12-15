// pins.h : brochage de la carte principale de la console Pong (groupe 17)
// Source de vérité du brochage : le reste du code n'utilise jamais de numéro
// de broche en dur. Toute modification ici met à jour, dans le même commit,
// le tableau de brochage de docs/conception/electronique/carte-principale.md
// et les fichiers de docs/assets/kicad/.
//
// Carte : Seeed Studio XIAO ESP32-S3 soudée sur le PCB (schéma MicroControleurs).
// Numéros = GPIO de l'ESP32-S3 ; entre parenthèses, le nom de la broche sur la XIAO.
#pragma once

// --- Joystick (JOY1, SparkFun COMP-09744) -------------------------------
constexpr int PIN_JOY_X   = 1;   // (D0) entrée analogique, ADC1, 0-3,3 V
constexpr int PIN_JOY_Y   = 2;   // (D1) entrée analogique, ADC1, 0-3,3 V
constexpr int PIN_JOY_SEL = 3;   // (D2) appui sur le joystick, INPUT_PULLUP, actif à LOW

// --- Boutons (SW1, SW2, vers GND) ----------------------------------------
constexpr int PIN_BTN_1   = 6;   // (D5) SW1, INPUT_PULLUP, actif à LOW
constexpr int PIN_BTN_2   = 43;  // (D6) SW2, INPUT_PULLUP, actif à LOW (broche TX de l'UART0)

// --- Bus I2C (connecteur J2, tirages R1/R2 4,7 kOhm vers 3V3) ------------
constexpr int PIN_I2C_SDA = 4;   // (D3) J2 broche 3
constexpr int PIN_I2C_SCL = 5;   // (D4) J2 broche 4

// --- Écran TFT SPI ST7789 (connecteur J1) --------------------------------
constexpr int PIN_TFT_RST  = 44; // (D7) J1 broche 4, sortie
constexpr int PIN_TFT_DC   = 7;  // (D8) J1 broche 5, sortie : LOW = commande, HIGH = donnée
constexpr int PIN_TFT_SCK  = 8;  // (D9) J1 broche 7, horloge SPI
constexpr int PIN_TFT_MOSI = 9;  // (D10) J1 broche 6, données SPI
constexpr int PIN_TFT_CS   = -1; // CS (J1 broche 3) relié à GND : écran toujours sélectionné
constexpr int PIN_TFT_MISO = -1; // non câblé (l'écran ne renvoie rien)
// Rétroéclairage (J1 broche 8) relié au 3V3 : toujours allumé, pas de broche.
// La LED D1 (via R3 1 kOhm) est un témoin d'alimentation sur le 3V3, pas de broche.
