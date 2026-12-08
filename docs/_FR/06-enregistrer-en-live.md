# 06 — Enregistrer en live, pas à pas

Tout ici marche sur le SMK-37 et sur son jumeau, avec les mêmes gestes. Sur le SMK-37 : **GLOBE** fait les boucles,
**REC** enregistre par-dessus, **SCALE** annule et **CHORD** rétablit (8 pas par piste). Les pads LIVE 2 ont aussi LOOP REC (tapé / tenu, comme GLOBE), les mutes, UNDO et REDO. Les boucles jouent sur une
horloge commune ; l’écran montre la boucle de chaque piste sur sa ligne, la tête de lecture allant de gauche à droite.

Avant tout : **PLAY** (enregistrer demande le transport en marche ; à l’arrêt, l’écran dit « PLAY FIRST »), et choisis
la piste avec SELECT (K1) (1 à 4 ; après 4 vient **A**, la ligne live, qui se joue et ne s’enregistre jamais).

## Les quatre gestes d’un coup d’œil

| Je veux… | Geste | Nom |
|---|---|---|
| faire une nouvelle boucle, de barre à barre | **GLOBE tapé**, je joue, **GLOBE tapé** encore | LOOP REC |
| garder ce que je viens de jouer, sans rien avoir armé | **GLOBE tenu** 0,4 s | GRAB |
| remplacer un passage d’une boucle | **REC tenu** + touches | PUNCH |
| ajouter une couche à chaque tour | **REC tapé** (encore pour arrêter) | overdub |

Chaque prise est un pas d’annulation : **SCALE** la retire, **CHORD** la remet.

## LOOP REC : de barre à barre

![LOOP REC](../img/rec-looprec-fr.svg)

1. Les boucles jouent. Tape **GLOBE** : il clignote vite, un signe infini rouge s’affiche, l’ancienne boucle de la piste
   se tait.
2. Joue. La ligne se peint en vert depuis le début de la prise ; à sa droite, sa longueur et le prochain repère.
3. Tape **GLOBE** encore (ou n’importe quel bouton de menu, ou choisis une autre ligne) : la prise se termine sur la
   barre la plus proche de cet appui. « LOOP CAPTURED T1 3 BARS ». Aucune note jouée : « NO NOTE », rien ne change.

Les deux appuis n’ont jamais besoin d’être exacts : chacun va à la **barre la plus proche, une demi-mesure de chaque
côté**.

![Où elle démarre](../img/rec-snap-fr.svg)

- Appuyé un peu en retard (juste après le « 1 ») : la prise démarre sur ce « 1 », avec les notes jouées depuis.
- Appuyé en avance (tard dans la mesure d’avant) : elle démarre sur le « 1 » suivant.
- À la fin, appuyé tard dans une mesure : la mesure est d’abord finie. Appuyé juste après une barre : elle se termine
  dessus, et ce que tu as joué depuis est déjà le tour suivant de la boucle.
- N’importe quelle longueur, de 1 à 12 mesures (3, 5, 7 aussi). À 12, elle se termine d’elle-même.

**Les repères** à droite de la ligne aident à t’arrêter sur une longueur qui va avec les autres boucles :
« 3/4 BARS » en orange (tu es à 3, la prochaine longueur qui va est 4), « 4 BARS » en menthe (cette longueur va :
arrête maintenant).

**La première boucle règle les autres** : chaque piste vide prend sa longueur (et son départ), et REC dessus enregistre
dans cette longueur. Une piste qui a déjà des notes garde la sienne.

### Exemples

**Une basse de 4 mesures sur la batterie.** La batterie joue sur T4. Choisis T2, tape **GLOBE** juste avant un « 1 »,
joue tes 4 mesures, tape **GLOBE** quand la ligne dit « 4 BARS » en menthe. La basse tourne avec la batterie.

**Une phrase qui démarre en retard.** Tu tapes **GLOBE** un temps après le « 1 » : pas de souci, la prise démarre sur ce
« 1 » et garde les notes jouées pendant ce temps.

**Une boucle de 3 mesures contre 4.** Arrête-toi sur « 3/4 BARS » (orange) au lieu de « 4 BARS » : la boucle fait
3 mesures et glisse contre la batterie, une polyrythmie ; elle se recale toutes les 12 mesures.

**Une boucle lancée n’importe où.** Lancée à la mesure 5, le « 1 » d’une boucle de 3 mesures est quand même à gauche de
sa ligne, et sa tête de lecture repart de là à chaque tour :

![Le « 1 » de la boucle](../img/rec-phase-fr.svg)

## GRAB : garder ce que tu viens de jouer

![GRAB](../img/rec-grab-fr.svg)

Joue librement, sans rien armer. Quand une phrase était bonne, **tiens GLOBE 0,4 s** : la phrase (jusqu’à ta dernière
mesure de silence, 12 mesures au plus) devient la boucle, de la barre de sa première note à la barre la plus proche
de l’appui. À l’arrêt, GRAB prend la dernière phrase et lance le transport avec elle.

**Exemple : improviser, puis attraper.** Sur une piste vide ou coupée, improvise sur la batterie. Après une phrase qui
te plaît, tiens GLOBE : elle boucle tout de suite, en mesure. Sur une piste qui joue, GRAB remplace sa boucle : joue
par-dessus puis attrape, pour lancer une nouvelle couche.

## PUNCH : remplacer un passage

![PUNCH](../img/rec-punch-fr.svg)

**Tiens REC et joue** : dès la première touche, l’ancienne boucle de la piste se tait et ce que la tête de lecture
croise est remplacé par ce que tu joues, jusqu’à REC relâché (« PUNCH DONE »). Le reste de la boucle ne bouge pas.

**Exemple : un nouveau break.** Le dernier temps de la boucle est faible. Tiens REC juste avant, joue le break, lâche
REC après. Pas bon ? **SCALE**.

## Overdub : couche par couche

![Overdub](../img/rec-overdub-fr.svg)

**Tape REC** : la boucle tourne et chaque tour ajoute ce que tu joues ; tape REC encore pour arrêter. Idéal pour la
batterie : la grosse caisse au premier tour, la caisse claire au deuxième, le charley au troisième.

## Quantize : en place, toujours joué

À la fin d’une prise, ses notes sont ramenées vers la grille (QUANTIZE et QUANT FORCE dans OPTION CONTROL, AUTO à 60 %
par défaut) : la première note va sur la double croche la plus proche et le reste suit ; chaque note fait ensuite une
partie du chemin vers sa propre double croche. Un glissé sur les touches garde son rythme, un doublé rapide reste deux
notes, les roulements vont aux triples croches ou aux triolets.

## Jouer les boucles

| Geste | Ce que ça fait |
|---|---|
| **NOTE REPEAT + touches blanches 1–4** | couper / rétablir les pistes 1–4. Couper est immédiat ; rétablir en lecture attend (la touche et la ligne de la piste clignotent vite) |
| **NOTE REPEAT + 2e touche noire** | **UNMUTE ON** : BAR (retour à la mesure suivante) ou LP (retour au début de la boucle de la piste : sa phrase depuis sa première note) |
| **NOTE REPEAT + touche blanche 5** | **MO**, MUTE OTHERS : la piste choisie seule ; encore : les mutes comme avant |
| **NOTE REPEAT + 1re touche noire** | MUTE ALL (A continue) |
| **SEQ + touches blanches 1–5** | boucles de jeu 1 mesure … 1/16 : elles redivisent la boucle en cours (une boucle de DJ) ; SEQ tapé relâche à la double croche suivante |
| **BT + touches blanches** | scènes : 1–8 charger, 9–16 sauver (les sons et les mutes, pas les boucles) |
| **OCT− / OCT+**, une boucle de jeu en cours | la boucle deux fois plus longue / plus courte |

![UNMUTE ON](../img/rec-unmute-fr.svg)

## Motion lanes : enregistrer le mouvement d’un bouton

![Motion lane](../img/rec-motion-fr.svg)

La boucle en lecture, **tiens ARP (ou REC) et tourne K3..K6** : le mouvement de ce bouton est enregistré sur une mesure
(16 pas) et rejoué à chaque mesure. Chaque bouton sa piste de mouvement, quatre par piste ; où va chacun se règle dans
OPTION CONTROL (MOTION K1..K4 : CUTOFF, RESO, DELAY, PW au départ). La ligne de la piste le montre en cyan. ARP + la
1re touche noire l’efface.

## Tout garder

Le live set (les quatre pistes et A : sons, boucles, mutes, volumes, les 8 scènes, les réglages) **s’enregistre tout
seul** quand le transport est arrêté, 3 s après le dernier changement. PARA + sa 6e touche noire (**SAVE ALL**)
enregistre tout de suite. Éteins après un STOP : ce qui a été fait en lecture depuis le dernier arrêt n’est pas gardé.

## Si quelque chose ne va pas

| Il… | Pourquoi, et que faire |
|---|---|
| dit « PLAY FIRST » | enregistrer demande le transport en marche : PLAY |
| dit « NO NOTE » | rien n’a été joué sur la piste choisie pendant la prise |
| une piste ne revient pas tout de suite | elle attend la mesure suivante (ou le début de sa boucle, UNMUTE ON LP) : sa touche clignote |
| une boucle n’est pas où je l’attendais | SCALE annule la prise ; LOOP EDIT (PATCH + la 4e touche noire) la montre note par note |
