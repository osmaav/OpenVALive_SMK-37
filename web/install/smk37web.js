// SPDX-License-Identifier: GPL-3.0-or-later
// OpenVALive: installing a package on the SMK-37 from the browser (Web MIDI, SysEx).
//
// fm1-base's updater (fm1ota.js, MPL-2.0) does the update, as fm1_install.py does for the command line; this adds what
// the SMK-37's own firmware asks first, as scripts/smk37_install.py does: a keyboard running an SMK37 OPEN SDK firmware
// (OpenVALive's too: "SMK-37 Elite_037") takes only a package it has been told about. cmd 49 reads its update state
// ("FMC1", family 8 Pro / 9 Elite, state, the installed build), cmd 50 arms it with [1, family, the image's length
// (32-bit LE), the build id (32 B)]. Unarmed, it reads the package's head and stops answering after 9 requests.
// M-VAVE's own firmware tells no update state: installed without it.
// The build id is the package's NAME.build_id (64 hex digits), in the same zip.

import { Updater, query } from "./fm1ota.js";
import { productOf, logicalImage, checkUfw } from "./fm1pkg.js";

export const SMK_OPEN = /^(SMK-37 (Pro|Elite)_\d+|SMK37[PE]_OPEN_\d{3})$/;
const FAMILY = { Pro: 8, Elite: 9 };
const IS_OTA = (id) => /^ota-/i.test(id.model);

function fail(code, msg, detail = "") { const e = new Error(msg); e.code = code; e.detail = detail; return e; }
const hex = (a) => Array.from(a, (b) => b.toString(16).padStart(2, "0")).join("");

export class SmkUpdater extends Updater {
  constructor(access, log) {
    super(access, log);
    this.setNames(["smk", "openvalive"]);
  }

  // full install: running firmware -> armed -> loader -> new firmware. again(): asked when the keyboard already runs
  // this very build (it may refuse it: then it stops after 9 requests, nothing written)
  async install(image, product, onStep, buildId, again = async () => false) {
    const step = onStep || (() => {});
    const dev = await this.findAny((id) => !IS_OTA(id));
    if (!dev) throw fail("notfound", "SMK-37 not found (USB cable, and no other app using its MIDI port?)");
    this.log(`found: ${dev.id.text} on "${dev.name}"`);
    const model = product.split("_")[0];
    if (dev.id.model !== model) { dev.link.close(); throw fail("model", `the keyboard is ${dev.id.text}, the package is for ${product}`, dev.id.text); }
    if (SMK_OPEN.test(dev.id.text)) await this.smkArm(dev, image, product, buildId, again);
    try { return await this.stages(dev, image, product, step); } finally { this.unwatch(); }
  }

  async smkArm(dev, image, product, buildId, again) {
    const cap = await query(dev.link, 49);
    if (!cap) { this.log(`${dev.id.text} tells no update state (M-VAVE's own firmware): installed without the announcement`); return; }
    if (cap.length !== 47 || String.fromCharCode(...cap.slice(0, 4)) !== "FMC1" || ![8, 9].includes(cap[5]) || cap[7] !== 1) {
      dev.link.close();
      throw fail("stopped", `${dev.id.text} did not tell its update state (${hex(cap)}): nothing was written`);
    }
    const kind = product.split("_")[0].split(" ").pop();
    if (cap[5] !== FAMILY[kind]) {
      dev.link.close();
      throw fail("model", `the keyboard is an SMK-37 ${cap[5] === 8 ? "Pro" : "Elite"}, the package is for ${product}`, dev.id.text);
    }
    if (cap[6] !== 0) {
      dev.link.close();
      throw fail("busy", `${dev.id.text} is busy with another update (state ${cap[6]}): switch it off and on, then install again`);
    }
    if (hex(cap.slice(14, 46)) === hex(buildId)) {
      this.log(`${dev.id.text} already runs this very build`);
      if (!(await again())) { dev.link.close(); throw fail("same", "the keyboard already runs this build: nothing written"); }
      this.log("trying it again, as asked: the keyboard may refuse the very same build (it then stops after 9 requests)");
    }
    this.log(`update state: family ${cap[5]}, state ${cap[6]}, installed build ${hex(cap.slice(14, 22))}…`);
    const n = image.length;
    const ack = await query(dev.link, 50, [1, cap[5], n & 0xFF, (n >>> 8) & 0xFF, (n >>> 16) & 0xFF, (n >>> 24) & 0xFF, ...buildId]);
    if (!ack || ack.length !== 1 || ack[0] !== 0) {
      dev.link.close();
      throw fail("stopped", `${dev.id.text} refused the package (${ack ? hex(ack) : "no reply"}): nothing was written`);
    }
    this.log(`armed: the package's build ${hex(buildId.slice(0, 8))}…, ${n} B`);
  }
}

// a package: the .fwsc's bytes and its build id's text -> { product, image, buildId, name }
export function smkPackage(name, fwsc, buildIdText) {
  const product = productOf(fwsc);
  if (!/^SMK-37 (Pro|Elite)_\d+$/.test(product)) throw fail("badpkg", `${name} is not an SMK-37 package (it is for ${product || "nothing known"})`);
  const image = logicalImage(fwsc);
  checkUfw(image);
  const h = (buildIdText || "").trim().toLowerCase();
  if (!/^[0-9a-f]{64}$/.test(h)) throw fail("badpkg", `the build id beside ${name} is missing or not 64 hex digits`);
  return { name, product, image, buildId: Uint8Array.from(h.match(/../g), (x) => parseInt(x, 16)) };
}

// the files of a zip (stored or deflated): { name: Uint8Array }
export async function unzip(buf) {
  const d = new DataView(buf.buffer, buf.byteOffset, buf.byteLength);
  let e = buf.length - 22;
  while (e >= 0 && d.getUint32(e, true) !== 0x06054B50) e--;
  if (e < 0) throw fail("badpkg", "not a zip file");
  let p = d.getUint32(e + 16, true);
  const count = d.getUint16(e + 10, true), out = {};
  for (let i = 0; i < count; i++) {
    if (d.getUint32(p, true) !== 0x02014B50) throw fail("badpkg", "a damaged zip file");
    const method = d.getUint16(p + 10, true), csize = d.getUint32(p + 20, true);   // (the central entry's: always set)
    const nlen = d.getUint16(p + 28, true), xlen = d.getUint16(p + 30, true), clen = d.getUint16(p + 32, true);
    const local = d.getUint32(p + 42, true);
    const name = new TextDecoder().decode(buf.subarray(p + 46, p + 46 + nlen));
    p += 46 + nlen + xlen + clen;
    if (!/\.(fwsc|build_id)$/i.test(name)) continue;
    const start = local + 30 + d.getUint16(local + 26, true) + d.getUint16(local + 28, true);
    const raw = buf.subarray(start, start + csize);
    if (method === 0) out[name.split("/").pop()] = raw.slice();
    else if (method === 8) {
      const s = new Blob([raw]).stream().pipeThrough(new DecompressionStream("deflate-raw"));
      out[name.split("/").pop()] = new Uint8Array(await new Response(s).arrayBuffer());
    } else throw fail("badpkg", `${name}: a zip compression this page does not read`);
  }
  return out;
}

// files picked by hand (a zip, or a .fwsc and its .build_id) -> the packages in them
export async function packagesOf(files) {
  const all = {};
  for (const f of files) {
    const b = new Uint8Array(await f.arrayBuffer());
    if (/\.zip$/i.test(f.name)) Object.assign(all, await unzip(b));
    else all[f.name] = b;
  }
  const out = [];
  for (const n of Object.keys(all).filter((k) => /\.fwsc$/i.test(k))) {
    const id = all[n.replace(/\.fwsc$/i, ".build_id")];
    out.push(smkPackage(n, all[n], id ? new TextDecoder().decode(id) : ""));
  }
  if (!out.length) throw fail("badpkg", "no .fwsc package among the files");
  return out;
}
