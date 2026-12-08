# 02 — Le SMK-37 (Elite et Pro)

OpenVALive tourne sur les claviers **M-VAVE SMK-37 Elite et Pro** : la même appli que le FM-1 (4 pistes, boucles,
CAPTURE, scènes, Morph, macros, effets de jeu, Creative Engine), avec ce que le SMK-37 a en plus : 37 touches, 16
pads RVB sensibles à la pression, 4 faders, les molettes, une pédale, un encodeur MASTER et une **prise MIDI OUT**.

**État (7 décembre 2026, 0.3.0)** : joué en live sur l'Elite du propriétaire depuis la 0.1 ; la CI compile l'Elite et
le Pro et teste l'appli sur l'ordinateur avec un faux SDK et un faux panneau (161 vérifications, presets `.syx` DX7
compris). Enregistrer des boucles pas à pas, avec schémas et exemples :
[06 — Enregistrer en live](06-enregistrer-en-live.md).

## Avant d'installer

- **Licence** : le firmware SMK-37 est en **GPL-3.0** (avec l'exception de liaison du SDK), parce qu'il est bâti sur
  `smk37_open`, le kit officiel de M-VAVE. Le cœur et l'appli FM-1 restent sous MIT
  ([17 — publication](https://github.com/Tom-Rfid/OpenVALive_FM-1/blob/dev/docs/_FR/17-publication.md)).
- **Calibration** : la vélocité de chaque touche et de chaque pad vient de la calibration d'usine. Le scanner de
  M-VAVE la **lit** ; OpenVALive ne l'écrit jamais.
- **Bluetooth** : aucun. Le firmware est compilé sans la pile Bluetooth de M-VAVE (`targets/smk37/no_bluetooth.py` : ~180 Ko de flash et ~10 Ko de RAM rendus, le logo d'accueil avec) ; `build.py --bluetooth` la remet. Le bouton Bluetooth sert au TAP tempo et ouvre MAP CONTROL.
- **Touches à l'écran** : les touches n'ont pas de voyants, alors tant qu'un bouton de couche (SELECT, SEQ, ARP, GLO, SAVE, HOME, FX) est tenu, l'écran montre ses touches à la place de l'oscilloscope, allumées comme les voyants du FM-1 (KEYS ON SCREEN dans les réglages). Couleurs : **jaune** appuyée ; **violet** quelque chose d'actif (une piste qui joue, un effet en cours…) ; **menthe** disponible, pas actif ; **rose** validé au relâché (lâcher le bouton en premier pour le prendre) ; **menthe / rose en alternance** validé au relâché et actif (A VOL en cours…) ; **bleu** les écrans de réglage (SOUNDS, LOOP EDIT, OPTIONS) ; **rouge** une piste coupée (SEL).
- **Touches de batterie** : carte ORIGINAL ou GM ([doc 20 du FM-1](https://github.com/Tom-Rfid/OpenVALive_FM-1/blob/dev/docs/_FR/20-sons-et-touches-batterie.md)) ; les pads en mode DRUMS jouent les notes GM 36 à 49 sur la première piste de batterie, comme les boîtes à rythmes.
- **Tes données M-VAVE Open** : OpenVALive garde son set dans les emplacements de projets **6 à 16** d'Open. Les
  projets 1 à 5, les réglages et les samples d'Open ne sont pas touchés. Sauvegarde-les quand même avec l'atelier
  web avant d'installer.
- **Un paquet par modèle** : `openvalive-smk37-elite-X.Y.Z.fwsc` pour l'Elite, `-pro-` pour le Pro. Le clavier refuse
  le paquet de l'autre modèle.
- **Le chemin du retour** : l'atelier SMK37 OPEN de M-VAVE (<https://open.m-vave.com/smk37-workbench>, Chrome ou
  Edge) : *Restore factory V16* (firmware d'origine) ou *Switch to Open firmware*.
- **SEQ + REC à l'allumage (UPDATE MODE)** : certains firmwares l'ont (les builds OpenVALive du 20 au 27 novembre 2026,
  d'autres aussi) ; c'est facile à tester : allume en tenant **SEQ + REC**. Si **« UPDATE MODE »** s'affiche, le
  chargeur USB de la puce est ouvert (Windows voit un disque « WL82 UBOOT1.00 » : ne le formate pas) et
  [M-Flasher](https://github.com/jvitkauskas/m-flasher) installe le firmware : mets **`MFLASHER-SMK37.bat`** (dans le
  zip) et le `.fwsc` à côté de `M-Flasher.exe` et double-clique dessus, ou tape
  `.\M-Flasher.exe firmware .\openvalive-smk37-elite-0.1.0.fwsc --board smk37 --restart --yes` (le nom du paquet
  que tu installes ; `-pro-` pour le Pro). Rien à l'écran : ce firmware n'a pas de mode mise à jour, utilise
  `FLASH-SMK37.bat` plus bas.
- **OpenVALive lui-même n'a pas SEQ + REC** (depuis la 0.1.0) : testé à l'allumage, il empêchait la mise à jour par
  MIDI. Une fois OpenVALive installé, chaque mise à jour passe par **`FLASH-SMK37.bat`** (par MIDI) : garde-le, il
  installe aussi un autre firmware depuis OpenVALive, ou depuis n'importe quel firmware sans SEQ + REC. Pour
  **M-Flasher** (une sauvegarde, une restauration) : **OPTION CONTROL → M-FLASHER MODE**, PRESETS tourné deux fois en
  3 s : « UPDATE MODE » s'affiche et la puce attend M-Flasher ; éteindre et rallumer pour revenir. Où est quoi dans la
  mémoire : [doc 23](23-carte-memoire.md).
- **S'il ne démarre plus du tout** : [jieli-usbkey-unbrick](https://github.com/Tom-Rfid/jieli-usbkey-unbrick) atteint
  le chargeur USB de la puce depuis un Raspberry Pi, puis M-Flasher.

## Installer depuis le navigateur (le plus simple)

Ouvre <https://tom-rfid.github.io/OpenVALive_SMK-37/install/> dans **Chrome ou Edge** (Windows, macOS, Linux),
branche le SMK-37 en USB (câble **data**), ferme toute autre appli MIDI, puis **Connect**, choisis le firmware (Elite ou
Pro, ou un zip de ton ordinateur), **Install**. C'est la même mise à jour par MIDI que `FLASH-SMK37.bat`, avec les
mêmes conditions (ci-dessus), sans script ni Python.

## Installer (Windows)

1. Dans la dernière [release](https://github.com/Tom-Rfid/OpenVALive_SMK-37/releases) (ou la pré-release `nightly`),
   télécharge **`OpenVALive-SMK37-Elite-X.Y.Z.zip`** (ou `-Pro-`) et dézippe-le.
2. Branche le SMK-37 en USB (câble **data**), allume-le, ferme l'atelier web, ton DAW et tout programme MIDI.
3. Double-clique sur **`FLASH-SMK37.bat`** (ou clic droit sur `flash-smk37.ps1` → *Exécuter avec PowerShell*).
   Le script prépare Python 3.12 la première fois, affiche l'identité du clavier, puis installe.

En ligne de commande (Windows, Linux, macOS) :

```bash
py -3.12 smk37_install.py --port SMK --info
py -3.12 smk37_install.py --port SMK --force --no-resources openvalive-smk37-elite-0.0.3.fwsc
```

`--force` : le paquet porte le chargeur de mise à jour de M-VAVE (celui du kit), pas celui de Felucca ; le clavier
vérifie le paquet avant d'écrire. `--no-resources` : rien d'autre n'est écrit. `smk37_install.py`, c'est le
`fm1_install.py` de fm1-base (aussi dans le zip) plus ce que le firmware du SMK-37 demande d'abord : il ne prend qu'un
paquet qu'on lui a annoncé (son identifiant de build, `openvalive-smk37-…​.build_id` à côté du paquet). `fm1_install.py`
seul s'arrête sur « stopped answering after 9 requests; nothing was written ». Si le clavier a déjà ce build précis, il
demande s'il faut le réinstaller quand même (`--reinstall` : sans demander).

Si l'installation s'arrête au milieu, le clavier reste en mode mise à jour : relance la même commande, elle reprend.
Si plus rien ne répond, l'atelier web de M-VAVE sait réinstaller un firmware depuis le mode mise à jour.

## Les commandes

| SMK-37 | OpenVALive |
|---|---|
| **37 touches** (Do3 à Do6) | jouent la piste sélectionnée, avec la vélocité ; OCT− / OCT+ décalent la ligne sélectionnée d'une octave (T1..T4 et A chacune la leur ; un son USER ramène son octave) |
| touches blanches + un bouton de couche tenu | les 16 « touches de couche » du FM-1 (GLO scènes, ARP Creative, SELECT pistes, SEQ effets, SAVE sons) : 1re touche blanche = 1. Sur une piste, ARP / SEQ / GLO + touche blanche affiche le geste : relâcher ARP / SEQ / GLO d'abord l'applique (menthe), la touche d'abord l'annule. ARP tenu + K1 (encodeur 3) : la FORCE des gestes créatifs ; ARP tenu + K2 (encodeur 4), la boucle en lecture : MOTION REC ; ARP + 1re touche noire : MOTION CLEAR ([21](21-commandes-fm1-smk37.md)) |
| **16 pads** : 2 pads de réglage à droite, 14 pads de jeu (pendant le logo et l'aide : une lumière fait le tour dans le sens horaire, un tour en 1,6 s, suivie d'une traîne qui s'éteint sur les trois pads derrière, sa couleur glissant sur la roue : rouge, orange, jaune, menthe, bleu, violet ; elle part du pad en haut à gauche ; un pad appuyé à ce moment arrête le logo et l'aide, sans rien faire d'autre ; puis tous les pads restent éteints une demi-seconde avant leur mode) | en haut à droite **MODE** : tenu seul un instant, la **carte des pads** s'affiche à l'écran (comme le clavier pour un bouton de couche) ; une tape fait le tour **CLIPS** (jaune) → **DRUMS** (rouge) → **LIVE 1** (PERFORM, menthe, la couleur du live) → **LIVE 2** (violet) → **SCÈNES** (bleu) → **MIDI** (blanc) ; le pad prend la couleur du mode ; le titre le dit (« LIVE 1 LOOP », « LIVE 2 MUTE ») et la carte des pads reste 4 s à l'écran, ou jusqu'à ce qu'on touche quelque chose (LIVE 1 / LIVE 2 : jusqu'à un bouton ou un pad). En bas à droite **REC** : REC + un pad agit **tout de suite** (un clip armé, une scène sauvée, un kit choisi) ; en LIVE 1 et LIVE 2 c'est leur **bascule** à la place (verte) : LIVE 1 ↔ LIVE 2. **PAD/STEP** fait aussi le tour des modes (voyant éteint : PERFORM) |
| pads en **CLIPS** | un clip = une phrase jouée sur la ligne choisie (une piste ou A), avec son son. **REC + pad** l'arme tout de suite (le pad clignote rouge toutes les 1/4 s, la ligne passe vert sombre à l'écran) ; la **première note** lance la prise (vert vif qui remplit la ligne, toute la largeur = 4 mesures, le maximum) ; **son pad ou REC** la termine (un autre pad, MODE ou un bouton aussi), son propre pad la termine et la joue. Longueur arrondie au temps, au plus **4 mesures / 48 notes**, 14 clips. **Une tape = SINGLE** : une fois, tout de suite, depuis sa première note. **Le pad encore l'arrête** (une fois ou en boucle). **Le pad tenu, puis REC** = **LOOP** : verrouillé, en boucle, en mesure (clignote vert / violet, une demi-seconde chacun). **REC + un pad plein** : REPLACE (l'ancien reste jusqu'à la première note). **SHIFT + pad** : effacé. Couleurs : éteint = vide, rouge = batterie, vert = acid, rose = son USER, bleu = les autres ; vif = en lecture. Les clips jouent le son actuel de la ligne, ne s'enregistrent pas dans la boucle et ne sont pas sauvés (hors tension : perdus) |
| pads en **DRUMS** | le **kit de batterie propre aux pads** (pas une piste) : 14 sons, Do2 (grosse caisse) en bas à gauche, comme les boîtes à rythmes ; sortie sur le **canal MIDI 10**. **REC tenu** : les neuf kits sur les neuf premiers pads (la rangée du haut, puis les deux premiers du bas) (tous, même les cachés ; vif = celui des pads) ; REC + pad = ce kit, tout de suite, gardé (SAVE). La pression = un **roulement** calé sur la grille, plus rapide en appuyant plus fort : 1/8, puis 1/16, puis 1/32, un cran toutes les 1/4 s au plus (la pression des pads monte vite : il passait direct à 1/32) ; en relâchant, il ralentit ou s'arrête tout de suite. Pas enregistré dans les boucles |
| pads en **LIVE 2** (violet) | ce qu'il faut lancer vite en jouant, un pad chacun. En haut : **MUTE 1–4** (les mutes des pistes, comme SELECT + touche : même état), **MUTE ALL**, **RESTART** (toutes les pistes au début), **CLEAR TRACK** (la piste choisie ; ENV l'annule). En bas : **LOOP REC** (comme GLOBE : tapé, LOOP REC de barre de mesure à barre de mesure ; tenu 0,4 s, GRAB ; rouge, rouge clignotant pendant la prise, menthe tenu), **UNDO**, **REDO** (ambre quand il y a quelque chose), **MOD** (ce que fait la molette mod, à tour de rôle : MORPH, FILTER, DELAY, CRUSH, DRIVE, PAN de la piste choisie ; le pad dans sa couleur), **A VOL**, **1/2** (la boucle de la piste choisie deux fois plus courte : sa première moitié ; ENV l'annule), **FX** (page de boutons suivante, comme FX tapé ; le pad dans la couleur de la page). Le pad en bas à droite (vert) revient à LIVE 1. Couleurs en haut : mutes verts (rouges coupés), MUTE ALL rose, RESTART vert, CLEAR TRACK blanc |
| pads en **LIVE 1** (PERFORM, par défaut) | 14 effets de jeu groupés par couleur : en haut le temps, boucles 1 mesure à 1/16 (cyan ; une boucle en cours clignote à sa propre longueur, OCT− / OCT+ la changent), SLICER (violet ; la piste choisie, OCT− / OCT+ sa longueur), DELAY (jaune) ; en bas FILTRE fermé / ouvert (orange), CRUSH (jaune), BREAK, SOLO (rouge), **LOOP EDIT** (violet, vif quand il est ouvert : le pad encore le ferme ; sombre sans boucle sur la piste), TOUT ARRÊTER (blanc). TOUT COUPÉ reste sur les touches (SEQ + touche) ; MUTE ALL est sur LIVE 2. DRIVE et DRUMS ONLY restent sur les touches ; LOOP 1/32 par OCT+ depuis 1/16. Tenir = tant que tenu ; tape courte = verrouillé. **Pression** sur un filtre / delay / crush tenu : effleurer = 40 %, appuyer fort = 100 % |
| pads en **SCÈNES** | rangée du haut + le pad en bas à gauche : scènes 1–8 (à la mesure suivante en lecture ; vif : la dernière, pâle : enregistrée, sombre : vide) ; **REC + pad** (ou SHIFT + pad) la SAUVE (rose) ; puis mute / unmute des pistes 1–4, les quatre (rouge qui clignote vite quand tout est coupé), **A VOL** (vert qui respire pendant qu'il tourne) |
| pads en **MIDI** | 14 notes depuis Do2 sur le **canal MIDI 16** seulement (USB et prise MIDI OUT), aucun son interne : pour une boîte à rythmes ou un sampler |
| pads + un bouton de couche tenu | les 16 emplacements de la couche, quel que soit le mode : GLO + pads 1–8 rappellent les scènes, 9–16 les mémorisent… |
| HOME + 4e touche noire (Sol#3) | **LOOP EDIT** : les notes de la boucle une par une (SELECT, une touche = hauteur, K1–K4 position / longueur / vélocité / hauteur, REC efface, EDIT ajoute, EDIT tenu + touches : un accord) |
| **les 12 boutons de droite** | dans l'ordre du FM-1. En haut : ARP, NOTE REPEAT = SEL, SCALE = ENV (annuler), CHORD = LFO (refaire), GLOBE = EDIT, BT = GLO. En bas : PATCH = HOME, PARA = SAVE, FX, SEQ, PLAY, REC |
| **boutons de gauche** | KNOB BANK = SHIFT, FADER BANK ; **<** = TAP (tenu : MAP CONTROL), **>** = le mode des pads |
| **8 boutons rotatifs** | K1 la piste (SELECT), K2 le son (PRESET), K3–K6 les K1–K4 du FM-1, K7 le tempo, K8 MASTER |
| **pads** | leur propre mode seulement (CLIPS / DRUMS / PERFORM / SCÈNES / MIDI) : ils ne suivent jamais un bouton de couche tenu (les touches et l'écran le font) |
| **4 faders** | volume des pistes 1 à 4 (100 % aux 4/5 de la course) |
| **FADER BANK** | fait tourner trois banques : **volumes** → **macros** ENERGY, SPACE, TENSION, DENSITY (voyant allumé) → **USER**, ce que MAP CONTROL leur donne (voyant qui clignote) |
| **HOME** + touche blanche 8 (Do4), HOME relâché d'abord | **SOUNDS** : les sons que PRESET propose. L'écran reste ouvert HOME relâché (les deux mains libres). Une ligne par famille F1–F9 : toute la ligne rouge = famille masquée, « F2 » en bleu = en partie, en vert = tout proposé ; un carré par son ; sur la ligne choisie, le nom du son choisi (et sous le titre sa position « 3/5 », sa famille et ON / HIDDEN). Le nom de chaque famille prend sa couleur. SELECT la ligne, PRESET le son, SEL proposé (vert) / masqué (rouge), OCT− / OCT+ toute la famille masquée / proposée. Dernière ligne **→ NEXT PAGE** (l'aide dit « <- PRESET -> ») : PRESET ou OCT passe à **MAP CONTROL** (OCT− : **OPTION CONTROL**), qui ont la même dernière ligne ; une liste plus longue que l'écran a une barre de défilement à droite. N'importe quel bouton de menu (HOME, FX, ARP, SEQ, GLO, SAVE) ferme et enregistre. Un son masqué continue de jouer là où il est ; PRESET et les sauts de famille le sautent |
| **FX** + touches blanches 1–7 | les pages de boutons tout de suite (SOUND, MOOD, LIVE, SETUP, USER, EQ / DRUM EQ, DIST, dans leur couleur) |
| **FX** + la 3e touche noire (Fa#3), FX relâché d'abord | **FX RESET** : la ligne telle que faite (effets coupés, réactivée, octave 0) |
| **FX** + la 1re touche noire (Do#3), FX relâché d'abord | la molette de pitch : **BEND** ↔ **PAN** (gardé). En PAN, la molette envoie la piste choisie à gauche (vers le haut) ou à droite (vers le bas), au centre au repos |
| **vélocité des touches** | courbée : le jeu doux a plus de nuances (moitié linéaire, moitié racine carrée) |
| **molette de pitch** | par défaut ±2 demi-tons sur la piste sélectionnée (au repos : rien) ; réglable dans MAP CONTROL |
| **molette de modulation** | par défaut **MORPH** entre les deux dernières scènes rappelées (sinon aftertouch) ; réglable |
| **pédale** | tient les notes (sustain) |
| K1–K4 | **FX tenu + un bouton** (toutes les pages sauf SETUP) : les autres pistes, A comprise, rejoignent la valeur de la piste choisie en 5 crans (barres menthe). La page de boutons affichée (FX change de page : SOUND, MOOD (l'ancien MACRO : chaque piste le sien), LIVE, SETUP, USER, **EQ** (la sortie : BASS, MID, TREBLE, MID FREQ), DRUM EQ, **DIST** (vert, une piste synthé ou A : MODE TUBE / HARD / FOLD, DRIVE, CRUSH, VOLUME) ; ordre et pages affichées : MAP CONTROL) |
| **SHIFT + K1–K4** | la page LIVE (MORPH, SWING, PUMP, LEVEL), sans quitter la page affichée |
| SELECT / PAGE / PRESETS | piste / tempo / son (comme SELECT, ALGO, PRESET sur le FM-1) |
| **MASTER** (8e encodeur) | volume général |
| ENV | UNDO de la piste sélectionnée ; **SHIFT + ENV** : REDO (rien sur A : que du live) |
| **SHIFT + SELECT** (ou ARP + SELECT) | **SOUND EDIT** : tous les paramètres du son, LFO calés sur le tempo, matrice de modulation (voir le manuel) |
| SELECT (tenu : couche des pistes — ses touches noires comme celles du FM-1 : 1re (Do#3) MUET LES 4, 4e (Sol#3) A VOL ; appuyé : valide un son en attente ; tenu + molette SELECT : pointer une ligne, depuis A : échange), SEQ (tenu : couche des effets), FX (pages des boutons) | comme sur le FM-1 |
| HOME, SAVE, ARP, GLO, PLAY, REC, EDIT | comme sur le FM-1 ([05](https://github.com/Tom-Rfid/OpenVALive_FM-1/blob/dev/docs/_FR/05-utilisation-fm1.md)) |
| **Bluetooth** | tapé : TAP tempo ; **tenu une demi-seconde : MAP CONTROL** |
| **MIDI OUT** (prise TRS) | horloge, START/STOP et notes : tout ce qui sort en USB sort aussi là (CLOCK OUT : l'horloge continue transport arrêté ; CLOCK IN / OUT gardés par SAVE ALL) |
| **MIDI in** (USB) | les notes jouent la piste sélectionnée ; un **preset `.syx` Yamaha DX7 (une voix)** devient son son et est gardé en son USER ([Presets .syx DX7](#presets-syx-dx7)) |

### MAP CONTROL et OPTION CONTROL : les pages, ce que font les faders, les molettes et les boutons

**Tiens le bouton Bluetooth** (ou GLO + SEL) : **MAP CONTROL** s'ouvre. D'abord les pages de boutons dans l'ordre de
FX (PRESETS en déplace une, PAGE l'affiche / la masque), puis les boutons de MOOD, LIVE, EQ et USER (K1 à K4
chacune), FADER 1 à 4 (la banque USER) et les molettes PITCH et MOD. **HOME + touche blanche 7 (Si3)** ouvre **OPTION
CONTROL** : DRUM KEYS (ORIGINAL / GM), **PERC 1–6** (chaque touche ré# / sol# du clavier de batterie, de Ré#3 à Sol#5,
sa propre percussion), KEYS ON SCREEN, HELP AT START (les pages d'aide après le logo), **QUANTIZE** et **QUANT FORCE** (plus bas), et pour T1–T4 et A la page qu'amène un nouveau son (SAME PAGE : aucune). Sur une
ligne **EDIT** remet sa valeur par défaut ; la dernière ligne, MENU, passe à SOUNDS / MAP CONTROL / OPTION CONTROL
avec PRESETS ou OCT. Gardé à la fermeture, sans SAVE.

| Geste dans la page | Effet |
|---|---|
| bouger un fader, une molette, tourner K1–K4 | sa ligne est choisie (et le fader, la molette continuent de jouer) |
| SELECT | ligne précédente / suivante |
| PRESETS | la cible : LEVEL, ENERGY, SPACE, TENSION, DENSITY, MORPH, SWING, PUMP, **FILTER, RESO, DRIVE, DELAY, CHORUS, CRUSH, DECAY**, SOUND (un bouton du son de la piste), TEMPO (60–180), BEND, AFTER (aftertouch), **MIDI CC**, BASS, MID, TREBLE, MID FREQ (l'EQ de sortie), **PAN** (une piste à gauche / droite, cran au milieu), -- (rien) |
| PAGE | l'option : la piste (1–4, ou la piste sélectionnée), ALL (toutes les pistes, pour les effets), le bouton du son, le numéro de CC (0–127, par exemple pour piloter la T-8) |
| EDIT | la ligne revient à sa valeur par défaut |
| tape sur Bluetooth, ou un bouton de menu (HOME, FX, ARP, SEQ, GLO, SAVE), ou SEL | ferme la page ; la carte est gardée dans la flash (et avec SAVE) |

Les **effets** tiennent leur valeur sur les pistes choisies tant que la commande est levée ; **tout en bas** (sous
2 %), les sons reviennent tels qu'ils sont enregistrés. Réglages d'usine : K1–K4 = FILTER, RESO, DELAY, CHORUS sur
la piste sélectionnée ; faders USER = FILTER, DELAY, DRIVE, CRUSH sur tout le mix ; PITCH = BEND ; MOD = MORPH.

Couleurs des pads : effets **bleu** (boucles), **orange** (filtre, delay, drive, crush), **rouge** (breaks), blanc
(tout arrêter) ; allumé fort = en cours, moyen = verrouillé. GLO : scènes mémorisées en bleu, la dernière plus
claire. SELECT : pistes en vert (rouge = coupée). ARP : violet. SAVE : sons gardés en ambre. DRUMS : rouge, le pad s'allume quand on
frappe. CLIPS : selon le son (rouge batterie, vert acid, rose USER, bleu les autres), vif en lecture, rouge qui clignote
pendant la prise. MIDI : blanc.

## Enregistrer : quatre gestes (pas à pas : [06](06-enregistrer-en-live.md))

Tout s'enregistre pendant la lecture (à l'arrêt : « PLAY FIRST »), sur la piste choisie, toujours de barre de mesure
à barre de mesure. Chaque prise est un pas d'annulation : ENV l'annule, LFO la remet.

| Je veux… | Geste | Ce qui se passe |
|---|---|---|
| **faire une nouvelle boucle** | **GLOBE tapé**, jouer, **GLOBE tapé** encore | **LOOP REC.** La prise part de la barre la plus proche du premier appui et finit sur la barre la plus proche du second, à une demi-mesure près : appuie un peu tard, elle part du « 1 » suivant ; un peu tôt, ce que tu viens de jouer est dedans. À la fin, si tu appuies tard, la mesure en cours est finie d'abord. De 1 à 12 mesures (3, 5, 7 aussi). L'ancienne boucle de la piste se tait pendant que tu joues. À droite de la ligne : « 3/4 BARS » (orange : 3 mesures, le repère suivant à 4, un multiple de la boucle de la piste), « 4 BARS » en menthe : la longueur qui tombe juste avec les autres boucles. |
| **garder ce que je viens de jouer** | **GLOBE tenu** 0,4 s | **GRAB.** Rien à armer : la phrase que tu viens de jouer (depuis ta dernière mesure de silence, 12 mesures au plus) devient la boucle, de la barre de sa première note à la barre la plus proche de l'appui. Pour le jeu libre : tu improvises, tu attrapes le bon moment. |
| **remplacer un passage** | **REC tenu** + touches | **PUNCH.** Dès la première touche, l'ancienne boucle de la piste se tait et ce que la tête de lecture croise est remplacé par ce que tu joues, jusqu'à REC relâché (« PUNCH DONE »). |
| **ajouter une couche** | **REC tapé** | **Overdub.** La boucle tourne et chaque tour ajoute ce que tu joues ; REC encore l'arrête. |

Conseil : GRAB est le plus simple sur une piste vide ou mutée (la phrase devient la boucle sans l'ancienne dans les pieds). Sur une piste qui joue, il remplace sa boucle : jouer en live par-dessus puis attraper, c'est une façon de repartir sur une nouvelle couche.

Mouvement : **ARP ou REC tenu + K1..K4**, la boucle en lecture, enregistre la piste de mouvement de ce bouton (une
mesure de mouvement, en boucle), là où MOTION K1..K4 le dit dans OPTION CONTROL (CUTOFF, RESO, DELAY, PW au départ) ;
les notes ne bougent pas. La ligne de la piste la montre en cyan en lecture (violet à l'arrêt). ARP + 1re touche
noire l'efface.

Dans OPTION CONTROL : **DELAY TIME SYNC** (les delays en durées de note au tempo, par défaut) ou FREE, **REVERB** (une
reverb sur le master, de OFF à 100 %) et **REVERB SIZE** (ROOM / HALL). Une piste réactivée pendant la lecture revient
sur la mesure suivante (son numéro clignote jusque-là). La touche de perform SLICER est le gate rythmique (elle coupe la
deuxième moitié de chaque tranche, en rythme).

Ensuite, LOOP EDIT (HOME + 4e touche noire, ou SEL + 3e touche noire) montre la boucle note par note.

Sur les pads : le pad LOOP REC de LIVE 2 fait comme GLOBE (tapé / tenu) ; le pad 14 de LIVE 1 ouvre LOOP EDIT.

## Quantize : les boucles en place, toujours jouées

À la fin d'une prise (REC éteint, CAPTURE, STOP), ses notes sont recalées sur la grille en deux temps :

1. **Le départ** : la première note de la prise va sur la double-croche la plus proche, et toute la prise bouge
   avec elle. Les écarts entre tes notes restent tels que tu les as joués.
2. **La force** : chaque note fait ensuite une partie du chemin vers sa propre double-croche. QUANT FORCE dit
   jusqu'où : **0 %** laisse ton jeu tel quel, **100 %** met chaque note sur la grille (le son « robot »), **60 %**
   (par défaut) amène une note jouée 30 ms en retard à 12 ms : en place, et toujours jouée.

Une note à un tiers de double-croche ou plus de la grille (un triolet, une note poussée exprès) reste où elle est ;
un flam (deux coups à moins de ~25 ms) bouge d'un bloc. **AUTO** (par défaut) trouve aussi les roulements, trois
coups ou plus bien plus rapprochés qu'une double-croche, et les cale sur la triple-croche (1/32) ou le triolet de
double-croche, selon leur allure. **1/16** garde la double-croche partout ; **OFF** laisse tout tel que joué. Pendant
la prise tu l'entends comme tu la joues ; UNDO enlève toute la prise.

QUANTIZE et QUANT FORCE sont des réglages, pas des commandes de live : **OPTION CONTROL** (HOME + touche blanche 7, Si3),
gardés avec les réglages (ouvrir un live set ne les change pas). EDIT sur l'une des deux lignes : AUTO à 60 %.

## A, la ligne live

Tourne SELECT après la piste 4 : la ligne **A** sous les pistes passe en menthe. Les touches jouent alors le son propre
de A, en direct par-dessus les boucles, sans l'enregistrer (PRESETS le choisit parmi les sons de synthé). Tape **ARP**
pour un arpège des touches tenues : UP, DOWN, UP/DOWN, RANDOM, OFF. Avec A sélectionnée, les effets de jeu, CLEAR
et le Creative Engine agissent sur toutes les pistes (pas d'UNDO / REDO sur A : que du live) ; avec une piste sélectionnée, sur elle seule.
SELECT + 5e pad coupe les quatre pistes (A continue) et quitte A ; SELECT + 6e pad = CLEAR. Une nouvelle longueur de
LOOP pendant qu'une boucle tourne la redivise (même début, comme une boucle DJ) ; relâchée, la musique reprend à la
double-croche suivante, en rythme.

## Presets .syx DX7

Envoie au clavier une **voix DX7 de Yamaha** en **USB MIDI** — n'importe quel utilitaire SysEx, ou un fichier `.syx`
d'une voix (`F0 43 0n 00 01 1B … F7`, 163 octets) — et la piste sélectionnée **T1–T4** la prend comme son VA. La voix
est lue comme une paire FM à deux opérateurs : les deux opérateurs les plus forts sont la porteuse et le modulateur, le
niveau du modulateur ouvre le filtre et son rapport de fréquence accorde OSC2, son désaccord fin donne l'accord fin,
les deux enveloppes et les LFO suivent ceux de la voix, le feedback est la résonance. Les deux oscillateurs sont des
triangles, ce que le VA a de plus proche du sinus d'un opérateur. C'est une interprétation, pas une conversion : le VA
n'est pas un moteur FM. L'enveloppe de hauteur, la transposition, le numéro d'algorithme et les points de rupture et
courbes des opérateurs sont abandonnés (le VA n'a pas ces paramètres), et chorus, delay et phaser restent éteints.

La voix est gardée tout de suite en **son USER** (la flash, un court silence) et la piste la joue : le premier
emplacement USER libre, ou le son importé que la piste joue déjà, pour qu'un preset renvoyé après l'avoir modifié sur
l'ordinateur le remplace au lieu de remplir les huit. **SOUND EDIT** (SHIFT + SELECT) le modifie ensuite comme
n'importe quel son, et **SAVE + une touche** le range à nouveau (touches 9–16 : un autre emplacement). L'écran dit
`DX7 USER n` avec le nom DX7 ; l'emplacement, lui, affiche `-- NA --` comme origine (le nom DX7 n'a pas de place dans
un son USER).

- **Une voix par message** : une banque de 32 voix (`F0 43 0n 09 20 00 … F7`) est refusée (`DX7 .SYX — ONE VOICE AT A
  TIME`). Un fichier de plusieurs messages d'une voix en donne une toutes les ~150 ms (les paramètres vont au son
  quelques-uns à la fois) : laisse ce délai à l'expéditeur, sinon la voix suivante est perdue.
- La même voix deux fois en moins d'une seconde n'est prise qu'une fois (le SDK peut livrer deux fois les mêmes
  octets).
- Une **piste de batterie** prend d'abord un son de synthé (INIT), puis la voix.
- Testé sur ordinateur seulement (test hôte, `fm1-base` et `smk37_open`) : la façon dont le SDK livre le SysEx n'est pas
  encore essayée sur le matériel.

## Synchroniser la Roland T-8

1. Câble **TRS-MIDI type A** de la prise MIDI OUT du SMK-37 à l'entrée MIDI de la T-8 (la T-8 est en type A).
2. Sur la T-8 : *MIDI Clock Sync* en **AUTO** (ou **MIDI**).
3. Sur le SMK-37 : **PATCH (HOME) + la 13e touche blanche** (La4), PATCH relâché d'abord : CLOCK OUT allumé.
4. PLAY : la T-8 démarre avec OpenVALive, au même tempo ; STOP l'arrête.

Les notes de la piste 2 sortent sur le canal 2 : la basse de la T-8 les joue si elle écoute ce canal.

## Plan de test (l'Elite d'abord)

Note pour chaque ligne : ✅, ❌ (et ce qui se passe), ou ? (pas compris).

| # | Geste | Attendu |
|---|---|---|
| **0** | **Installation** | |
| 0.1 | `fm1_install.py --port SMK --info` avant | l'identité actuelle (`SMK-37 Elite_…`) |
| 0.2 | installer le paquet Elite | « done », le clavier redémarre |
| 0.3 | `--info` après | `SMK-37 Elite_037` |
| **1** | **Démarrage** | |
| 1.1 | allumer | « OPENVALIVE », puis l'écran du FM-1 (en-tête, oscilloscope, 4 pistes, boutons) |
| 1.2 | jouer une touche | du son (casque / sortie), l'oscilloscope bouge |
| 1.3 | éteindre, rallumer en tenant HOME | « SAFE START » |
| **2** | **Commandes** | |
| 2.1 | chaque touche, doux puis fort | toutes jouent ; la vélocité change le son |
| 2.2 | OCT− / OCT+ | l'octave change (affichée) |
| 2.3 | pads en PERFORM : tenir le pad 1 en lecture | boucle d'une mesure tant que tenu ; pad bleu vif |
| 2.4 | taper le pad 7 (FL-) | FILTRE FERMÉ verrouillé ; le 2e pad en partant de la droite en bas (ALL OFF) l'arrête |
| 2.5 | tenir le 2e pad du bas (DLY) et appuyer de plus en plus | le delay monte avec la pression |
| 2.6 | MODE (en haut à droite) jusqu'à DRUMS (rouge) ; tenir REC, pad 2, lâcher REC | les pads jouent leur kit, grosse caisse en bas à gauche ; REC tenu : 5 pads rouges ; le kit 2 est pris |
| 2.6b | sur la batterie, tenir un pad en appuyant de plus en plus fort, puis relâcher la pression | roulement 1/8, puis 1/16, puis 1/32 (affiché ROLL) ; il s'arrête |
| 2.6c | MODE jusqu'à SCÈNES (bleu) : REC + pad 2 (tout de suite), puis pad 2, puis le 2e pad du bas deux fois | scène 2 enregistrée (titre vert), rappelée (pad bleu vif) ; piste 1 coupée puis remise |
| 2.7 | MODE jusqu'à CLIPS (jaune) : REC + pad 1 ; jouer quelques notes ; pad 1 | le pad clignote rouge toutes les 1/4 s, la ligne se remplit de vert ; pad 1 : le clip joue une fois (SINGLE), pad 1 encore : stop ; pad 1 tenu puis REC : LOOP en mesure (vert / violet), pad 1 : stop |
| 2.7b | MODE jusqu'à MIDI (blanc), un pad | une note sur le canal 16 (DAW / MIDI OUT), aucun son interne |
| 2.8 | faders 1–4 | volume de chaque piste (message LEVEL n) |
| 2.9 | FADER BANK, puis faders | ENERGY, SPACE, TENSION, DENSITY ; voyant allumé |
| 2.9b | FADER BANK encore (USER, voyant qui clignote), fader 2 monté puis tout en bas | le delay arrive sur tout le mix, puis s'en va |
| 2.9c | tenir Bluetooth : MAP CONTROL ; bouger le fader 1, tourner PRESETS jusqu'à MIDI CC, PAGE sur 74, taper Bluetooth | la ligne FADER 1 est choisie ; fermé ; le fader 1 (banque USER) envoie le CC 74 |
| 2.10 | molette de pitch | la note se plie, revient au centre |
| 2.11 | 2 scènes rappelées, molette de modulation | MORPH glisse de l'une à l'autre |
| 2.12 | pédale | les notes tiennent jusqu'au relâchement |
| 2.13 | les 8 encodeurs | K1–K4 la page, SELECT piste, PAGE tempo, PRESETS son, MASTER volume |
| 2.14 | SHIFT + K3 | PUMP |
| 2.15 | ENV, puis SHIFT + ENV | UNDO, REDO |
| 2.16 | Bluetooth tapé 4 fois | TAP, le tempo suit (tenu : MAP CONTROL) |
| 2.17 | voyants des boutons | PLAY allumé en lecture, REC en enregistrement, SAVE quand il y a à sauver |
| **3** | **Live** | |
| 3.1 | REC, jouer, REC | boucle enregistrée |
| 3.2 | en lecture : GLOBE (EDIT) tapé tôt dans une mesure, jouer 2 mesures, GLOBE tapé tôt dans la mesure suivante | la prise part du « 1 » de la mesure de l'appui (ligne verte), l'ancienne boucle se tait ; « 2 BARS » à droite ; GLOBE : « LOOP CAPTURED T1 2 BARS » tout de suite |
| 3.2b | une piste de 4 mesures qui joue ; une autre piste : GLOBE tapé tard dans une mesure, jouer 5 mesures, GLOBE tapé tard dans la 5e | la prise part du « 1 » suivant ; à droite « 1/4 BARS » … « 4 BARS » (menthe) … « 5/8 BARS » (orange) ; GLOBE : la 5e mesure est finie d'abord, puis « LOOP CAPTURED T2 5 BARS » |
| 3.2c | sans rien armer : jouer une phrase de 3 mesures, puis GLOBE tenu 1 s tôt dans la mesure suivante | « GRAB TO THE BAR », puis « LOOP CAPTURED … 3 BARS » : la phrase est la boucle ; ENV la retire |
| 3.2d | en lecture, sur une piste avec une boucle : REC tenu, jouer quelques touches (la plus à gauche aussi) pendant un tour, relâcher REC | dès la première touche « PUNCH », l'ancienne boucle se tait ; relâché : « PUNCH DONE », la boucle = ce qui a été joué, REC ne s'allume pas ; ENV la remet |
| 3.3 | GLO + pads 9 et 10, puis GLO + pads 1 et 2 | scènes mémorisées puis rappelées à la mesure suivante |
| 3.4 | GLO + PLAY | la chaîne de scènes |
| 3.5 | ARP + pads | Creative Engine (MUTATE, FILL…) |
| **4** | **MIDI OUT et T-8** | |
| 4.1 | brancher la T-8, SELECT + pad 9, PLAY | la T-8 démarre en même temps, au même tempo |
| 4.2 | changer le tempo (PAGE) | la T-8 suit |
| 4.3 | STOP | la T-8 s'arrête |
| **5** | **Sauvegarde** | |
| 5.1 | PARA (SAVE) + Do#4 (SAVE ALL), PARA lâché en premier | « SAVING », PARA clignote, puis « SAVED » en vert ; PARA seul ne sauve rien |
| 5.2 | éteindre, rallumer | le set revient (boucles, sons, scènes) |
| **6** | **Ordinateur** | |
| 6.1 | USB : un DAW voit le port MIDI | notes et horloge sortent ; une note entrante joue la piste |
| 6.2 | audio USB | le son du clavier arrive dans le DAW ; le son de l'ordinateur sort du clavier |
| **7** | **Charge** | |
| 7.1 | 4 pistes en boucle, beaucoup de notes | pas de craquement ; le CPU affiché reste sous 80 % |
| **8** | **Retour (si besoin)** | |
| 8.1 | atelier SMK37 OPEN → *Switch to Open firmware* ou *Restore factory V16* | le firmware de M-VAVE revient |

À me renvoyer : les lignes ❌ avec ce qui se passe, une photo de l'écran au démarrage, la sortie de `--info`.

**Pour le Pro** : le même plan avec le paquet `-pro-`. Le Pro et l'Elite ont la même carte et le même scanner dans
le kit de M-VAVE ; les différences de modèle sont gérées par le SDK.

## Construire soi-même

```bash
bash ~/fm1-base/tools/get_toolchain.sh                    # la toolchain JieLi Linux (JIELI_TOOLCHAIN)
git clone https://github.com/m-vave/smk37_open ~/smk37_open
git -C ~/smk37_open checkout $(cat targets/smk37/SMK37_OPEN_COMMIT)
python3 targets/smk37/build.py --model elite --smk37-open ~/smk37_open --fm1-base ~/fm1-base
python3 targets/smk37/build.py --test --smk37-open ~/smk37_open --fm1-base ~/fm1-base   # sans toolchain
```

Le script fait ce que `sdk/Build.ps1` de M-VAVE fait sous Windows : compile nos fichiers et le scanner de M-VAVE,
lie avec le SDK, et emballe avec le chargeur de mise à jour du SDK (écrivain de paquet porté de `Package.cs`, MIT).
Il vérifie que le tas du SDK garde ses 48 Kio (en listant sinon ce qui prend la RAM) et que les interruptions et le scan du panneau sont en RAM interne. L'écrivain de paquet donne des fichiers identiques octet pour octet à `Package.cs` de M-VAVE (vérifié avec mono sur une image d'essai, 17 nov. 2026).

Comment c'est fait : [targets/smk37/README.md](../../targets/smk37/README.md).

**Les thèmes** (`va/profiles/` d'OpenVALive CORE : kids...) : `--profile kids` compile le firmware de ce thème à partir
du même code (`build/elite-kids/openvalive-smk37-elite-kids-X.fwsc`, son propre build id ; `--test --profile kids` le
test hôte). La CI compile electro et chaque thème, pour l'Elite et le Pro : `OpenVALive-SMK37-Elite-Kids-X.zip`, etc.,
avec les mêmes installeurs.
