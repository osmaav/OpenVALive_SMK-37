// SPDX-License-Identifier: GPL-3.0-or-later
// The browser installer (web/install/smk37web.js) against a simulated SMK-37 on a fake Web MIDI, as
// tests/install_test.py does for smk37_install.py: the keyboard's firmware answers its update state (cmd 49), takes
// a package only once armed (cmd 50: the image's length and the build id), reads the head and starts its update
// loader ("ota-SMK37" and 16 hex digits), which reads the package and writes it; then the keyboard comes back.
//   node tests/web_install_test.mjs OpenVALive-SMK37-Elite-X.zip
import fs from "fs";
import { pack7, unpack7 } from "../web/install/fm1ota.js";
import { SmkUpdater, packagesOf } from "../web/install/smk37web.js";

let fails = 0;
const check = (ok, msg) => { console.log(`${msg.padEnd(66)} ${ok ? "ok" : "FAIL"}`); if (!ok) fails++; };
const zipPath = process.argv[2];
const zip = { name: zipPath.split("/").pop(), arrayBuffer: async () => fs.readFileSync(zipPath) };
const [pkg] = await packagesOf([zip]);
check(/^SMK-37 (Pro|Elite)_\d+$/.test(pkg.product) && pkg.buildId.length === 32, `the zip: ${pkg.name}, ${pkg.product}, its build id`);

const HS_QUERY = [0xF0, 0x00, 0x32, 0x45, 0x00, 0x00, 0x00, 0x40, 0x7F, 0xF7].join();
const UPGRADE = [0xF0, 0x22, 0x24, 0x35, 0x7F, 0xF7].join();
const ascii = (s) => [...s].map((c) => c.charCodeAt(0));

class FakeSMK {
  constructor({ family = 9, installed = new Uint8Array(32) } = {}) {
    this.family = family; this.installed = installed; this.mode = "app"; this.armed = null;
    this.served = 0; this.bad = 0; this.written = false; this.reboots = 0; this.cmds = [];
    this.input = { name: "SMK-37 ELITE", state: "connected", open: async () => {}, onmidimessage: null };
    this.output = { name: "SMK-37 ELITE", state: "connected", open: async () => {}, send: (b) => this.rx(Array.from(b)) };
    this.access = { inputs: new Map([["i", this.input]]), outputs: new Map([["o", this.output]]) };
  }
  get ident() { return this.mode === "loader" ? "ota-SMK37" + "0123456789abcdef" : `SMK-37 ${this.family === 9 ? "Elite" : "Pro"}_037`; }
  tx(bytes) { setTimeout(() => this.input.onmidimessage && this.input.onmidimessage({ data: Uint8Array.from(bytes) }), 1); }
  reply(cmd, payload) {
    let s = 0;
    for (const b of payload) s += b;
    this.tx([0xF0, ...pack7([0, 0x59, cmd, payload.length & 0xFF, payload.length >> 8, 0, ...payload, ~s & 0xFF]), 0xF7]);
  }
  request(addr, len) {
    this.waiting = { addr, len };
    const u = [0, 0x59, 0x30, 8, 0, 0, 0, addr & 0xFF, (addr >>> 8) & 0xFF, (addr >>> 16) & 0xFF, (addr >>> 24) & 0xFF, len & 0xFF, (len >> 8) & 0xFF, 0];
    let s = 0;
    for (let i = 6; i < 14; i++) s += u[i];
    this.tx([0xF0, ...pack7([...u, ~s & 0xFF]), 0xF7]);
  }
  next() { if (this.queue.length) this.request(...this.queue.shift()); }
  rx(d) {
    if (this.output.state !== "connected") throw new Error("disconnected");
    if (d.join() === HS_QUERY) {
      const t = ascii(this.ident);
      this.tx([0xF0, ...pack7([0, 0x59, 0x11, 0, 0, 0, ...t, ...new Array(28 - t.length).fill(0)]), 0xF7]);
      return;
    }
    if (d.join() === UPGRADE) {
      if (this.mode === "loader") { this.queue = [[0, 512], [512, 512], [0x1000, 512], [0xF0000000, 8]]; this.next(); return; }
      /* unarmed: the head, then nothing (as the real one: stops answering after 9 requests) */
      this.queue = this.armed ? [[0, 64], [64, 160], [0x200, 512], [0x400, 512], [0xE0000000, 8]] : [[0, 64], [64, 160]];
      this.next();
      return;
    }
    const u = unpack7(d.slice(1, -1));
    if (u[0] === 0 && u[1] === 0x59 && (u[2] === 49 || u[2] === 50) && this.mode === "app") {
      this.cmds.push(u[2]);
      if (u[2] === 49) {
        this.reply(49, [...ascii("FMC1"), 0, this.family, 0, 1, 0, 0, 0, 0, 0, 0, ...this.installed, 0]);
      } else {
        const b = u.slice(6, 6 + (u[3] | (u[4] << 8)));
        const len = b[2] | (b[3] << 8) | (b[4] << 16) | (b[5] << 24);
        this.armed = { len, id: b.slice(6, 38) };
        this.reply(50, [0]);
      }
      return;
    }
    if (this.waiting && u[2] === 0x30) {
      const { addr, len } = this.waiting;
      const want = addr >= 0xE0000000 ? ascii("success").concat(0) : Array.from(pkg.image.subarray(addr, addr + len));
      if (u.slice(14, 14 + want.length).join() !== want.join()) this.bad++;
      this.waiting = null;
      this.served++;
      if (addr === 0xE0000000) return this.restart("loader");
      if (addr === 0xF0000000) { this.written = true; return this.restart("app"); }
      this.next();
    }
  }
  restart(mode) {
    setTimeout(() => { this.input.state = this.output.state = "disconnected"; }, 20);
    setTimeout(() => {
      this.mode = mode;
      this.input.state = this.output.state = "connected";
      if (mode === "app") this.reboots++;
    }, 1000);
  }
}

const install = (dev, p = pkg, again) => new SmkUpdater(dev.access, process.env.DEBUG ? console.log : undefined).install(p.image, p.product, process.env.DEBUG ? (...a) => console.log("step", ...a) : () => {}, p.buildId, again);
const family = pkg.product.includes("Elite") ? 9 : 8;
{
  const dev = new FakeSMK({ family });
  let got = null, err = null;
  try { got = await install(dev); } catch (e) { err = e; }
  check(!err && got === pkg.product, `installs, and the keyboard comes back (${err ? err.code + " " + err.message : got})`);
  check(dev.cmds.join() === "49,50" && dev.armed && dev.armed.len === pkg.image.length, "armed first (cmd 49, then 50 with the image's length)");
  check(dev.armed && dev.armed.id.join() === Array.from(pkg.buildId).join(), "armed with the package's build id");
  check(dev.written && dev.bad === 0 && dev.reboots === 1, "every read answered with the package; written, restarted");
}
{
  const dev = new FakeSMK({ family: family === 9 ? 8 : 9 });
  let err = null;
  try { await install(dev); } catch (e) { err = e; }
  check(err && err.code === "model" && !dev.armed && dev.served === 0, "the other model's keyboard: refused, nothing asked");
}
{
  let asked = 0;
  const dev = new FakeSMK({ family, installed: pkg.buildId });
  let err = null;
  try { await install(dev, pkg, async () => { asked++; return false; }); } catch (e) { err = e; }
  check(asked === 1 && err && err.code === "same" && !dev.armed, "the very same build: asked, and left alone when not wanted");
}
console.log(fails ? "WEB INSTALL TEST FAILED" : "web install test passed");
process.exit(fails ? 1 : 0);
