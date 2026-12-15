# Conception électronique

Un dossier par projet KiCad, contenant au minimum les fichiers `.kicad_pro`,
`.kicad_sch` et `.kicad_pcb`.

| Carte | Dossier | Rôle |
|---|---|---|
| Carte principale de la console Pong | `console-pong/` | XIAO ESP32-S3, joystick, 2 boutons, connecteur de l'écran TFT SPI, connecteur I2C |

Le dossier `console-pong/` contient le projet complet : `MicroControleurs.kicad_pro`,
`MicroControleurs.kicad_sch`, `MicroControleurs.kicad_pcb`, les tables
`sym-lib-table` et `fp-lib-table`, et le dossier `kicad-library/` (symboles et
empreintes du MakerSpace et de Seeed). Les tables désignent les bibliothèques par
`${KIPRJMOD}/kicad-library/…` : le projet s'ouvre sur n'importe quel ordinateur sans
rien installer.

Pour afficher la carte sur le site, les fichiers `.kicad_sch` et `.kicad_pcb` sont
copiés dans `docs/assets/kicad/` ; il faut les recopier à chaque évolution de la carte.
Page de la carte : `docs/conception/electronique/carte-principale.md`.
