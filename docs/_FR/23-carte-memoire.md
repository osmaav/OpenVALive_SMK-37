# 23 — La mémoire du SMK-37 : où est quoi

![La flash du SMK-37](../img/flash-map-smk37-fr.svg)

## La flash (1 Mo), du bas vers le haut

| De | À | Quoi | Qui l'écrit |
|---|---|---|---|
| 0x00000 | 0x04000 | **En-tête de démarrage** : le chargeur de démarrage, `isd_config.ini`, les fiches des zones | chaque mise à jour (il est dans le paquet) |
| 0x04000 | fin du firmware | **OpenVALive** : le programme (`app.bin`) et le `cfg_tool.bin` de M-VAVE. La 0.1.2 finit à **0x50000** | chaque mise à jour |
| fin du firmware | 0x7B000 | **VM** : les fiches du SDK lui-même (ses réglages ; les copies d'étalonnage, fiches 51–54, s'il y en a eu). 32 Ko au moins | le SDK ; OpenVALive jamais |
| 0x7B000 | 0x7C000 | **BTIF** : l'appairage Bluetooth | **jamais** (pas de Bluetooth dans OpenVALive) |
| 0x7C000 | 0xFF000 | **Zone USER** (celle de M-VAVE, 524 Ko) | voir plus bas |
| 0xFF000 | 0x100000 | **key_mac** : la clé et l'adresse de la puce | **jamais** |

Dans la zone USER :

| Adresse | Quoi | Qui l'écrit |
|---|---|---|
| 0x81000–0x8AFFF (ses secteurs 5 à 14) | **Les réglages d'OpenVALive** : 5 objets, 2 copies chacun avec un CRC : les réglages (OPTION CONTROL, SOUNDS, QUANTIZE…), le live set (2 objets), les sons USER, MAP CONTROL | OpenVALive (SAVE, un réglage gardé tout de suite) |
| 0xC1000 | **L'étalonnage d'usine** (M-VAVE) | **jamais** |
| le reste | pas utilisé par OpenVALive. Il peut encore contenir ce qu'un firmware précédent y a laissé (vu sur un clavier : les projets, samples et accordages du firmware ouvert de M-VAVE) | — |

**Dans M-Flasher** (vu sur le clavier le 2 déc. 2026, par M-FLASHER MODE) : sa carte montre la même disposition, avec
d'autres noms. Son **SETTINGS 50–7A**, c'est la VM du SDK ci-dessus, pas les réglages d'OpenVALive ; ceux-ci (secteurs
81 à 8A) sont dans ce qu'il marque **free** (7C–C0). FLASH FIRMWARE n'y touche pas ; **RESTORE FULL FLASH** les remet
tels qu'ils étaient dans la sauvegarde.

Une mise à jour ne réécrit donc que de 0x00000 à la fin du firmware : **tes réglages, live sets et sons USER restent**,
tout comme l'étalonnage, l'appairage et la clé de la puce.

## Jusqu'où le firmware peut grandir
- La place finit à **0x73000** (`build.py make_package` : 0x7C000 − 4 Ko de BTIF − 32 Ko de VM au moins) : un
  programme de 453 921 octets au plus. OpenVALive 0.1.2 occupe 0x50000 : **il reste 140 Ko**.
- **Essayé sur le clavier par MIDI** (1er–2 déc. 2026, `FLASH-SMK37.bat`) : chaque taille de 0x51000 à 0x73000
  installée depuis la précédente, et en revenant (0x55000 → 0x54000, 0x73000 → 0x70000). `build.py` arrête un
  firmware au-delà de 0x73000.
- Ce qui bloquait la mise à jour par MIDI (26–27 nov.), c'était **SEQ + REC testé à l'allumage**, pas la taille. Le
  clavier refuse aussi **exactement le même build** une 2e fois (arrêt à la 9e lecture) : c'est normal.
- **La VM bouge avec la fin du firmware** : un firmware qui grandit ou rétrécit fait commencer la VM ailleurs. Très
  probablement (pas mesuré), le SDK n'y trouve alors rien et la recommence vide : ses propres fiches et les copies
  d'étalonnage 51–54, s'il y en a eu, seraient perdues, les touches reprenant les courbes par défaut de la carte (le
  scanner de M-VAVE lit ces fiches et garde ses valeurs par défaut quand elles manquent). Sur un clavier relu avec
  M-Flasher (2 déc. 2026), la VM ne contenait aucune fiche, seulement ses deux en-têtes vides : rien à y perdre. Les
  réglages d'OpenVALive ne sont pas dans la VM : ils restent. Pour garder la VM immobile, un firmware doit garder sa
  classe de taille (aujourd'hui 0x50000).

## La RAM
- Le tas du SDK doit rester entre **57 800 et 58 600 octets** (`build.py` le vérifie) : vers 52 Ko, le clavier ne
  répondait plus ; à 63 980 o, il restait sur le logo. `APP_DELAY_LEN` (les échos, `smk37_app.c`) le déplace de 8
  octets par échantillon. Sur le FM-1 il n'y a pas ce SDK : il reste bien plus de RAM (un pool d'environ 344 Ko).

## Ce qui a été enlevé
| Enlevé | Pourquoi | Place gagnée |
|---|---|---|
| **Le Bluetooth** (classique et BLE : la pile, A2DP, MIDI BLE) : `targets/smk37/no_bluetooth.py` fait pointer chaque appel vers une fonction vide, l'éditeur de liens l'enlève | inutile ici ; les données d'appairage ne sont jamais touchées | ~180 Ko de flash |
| **SEQ + REC à l'allumage** (le mode mise à jour de la puce) | il empêchait la mise à jour par MIDI | maintenant **OPTION CONTROL → M-FLASHER MODE** (tourner deux fois en 3 s) |
| L'instrument de M-VAVE | OpenVALive à sa place (le scanner, l'USB et le SDK de M-VAVE restent) | — |

## Le FM-1, à côté
La même famille de puce JieLi, pas la même carte : le FM-1 tourne sur fm1-base (felucca-bsp), sans le SDK de M-VAVE.
Sa disposition garde les réglages à des adresses fixes, son programme a environ 580 Ko de place et sa RAM est bien
plus grande. C'est le SMK-37 qui limite, surtout en RAM.
