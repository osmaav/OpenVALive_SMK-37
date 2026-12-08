# The browser installer

`index.html` installs an OpenVALive package on the SMK-37 from Chrome or Edge, over Web MIDI (SysEx): the same update
as `scripts/smk37_install.py` (FLASH-SMK37.bat). `smk37web.js` arms the keyboard (cmd 49 / 50: the image's length and
the build id) and hands over to fm1-base's updater.

| File | What | Licence |
| --- | --- | --- |
| `index.html`, `smk37web.js` | the page, the SMK-37's arming and the zip reader | GPL-3.0-or-later |
| `fm1ota.js`, `fm1pkg.js`, `fm1ports.js` | fm1-base's updater ([charlesvestal/fm1-base](https://github.com/charlesvestal/fm1-base) `web/`, at 0a31f39); `fm1ota.js` changed (its header says how) | MPL-2.0 |

To publish it, copy this folder to the site with a `firmware/` folder beside `index.html`: the packages
(`.fwsc` and `.build_id`, as in the release zips) and `firmware.json`:

```json
[{"title": "OpenVALive 0.1.2 (Elite)", "fwsc": "openvalive-smk37-elite-0.1.2.fwsc", "build_id": "openvalive-smk37-elite-0.1.2.build_id"}]
```

Without it the page still installs a file picked by hand (a release zip, or a `.fwsc` with its `.build_id`).
Web MIDI needs HTTPS (or localhost). Test: `node tests/web_install_test.mjs OpenVALive-SMK37-Elite-X.zip`.

# L'installeur dans le navigateur

`index.html` installe un paquet OpenVALive sur le SMK-37 depuis Chrome ou Edge, en Web MIDI (SysEx) : la même mise à
jour que `scripts/smk37_install.py` (FLASH-SMK37.bat). `smk37web.js` arme le clavier (cmd 49 / 50 : la taille de
l'image et le build id) puis passe la main à l'updater de fm1-base.

Pour le publier : copier ce dossier sur le site avec un dossier `firmware/` à côté d'`index.html` (les `.fwsc` et
`.build_id` des zips de release, et `firmware.json` comme ci-dessus). Sans lui, la page installe un fichier choisi à la
main (un zip de release, ou un `.fwsc` avec son `.build_id`). Web MIDI demande HTTPS (ou localhost).
