/*
 * Writes the project's palette into the generated deck's theme part.
 *
 * pptxgenjs can set theme fonts but not theme colours, so scheme colours in the
 * deck would otherwise resolve to Office's stock palette. This rewrites the
 * <a:clrScheme> block inside ppt/theme/theme1.xml after the file is written.
 *
 *   const { applyTheme } = require("./apply_theme.js");
 *   await applyTheme("deck.pptx", THEME);
 */

const fs = require("fs");
const JSZip = require("jszip");   // installed alongside pptxgenjs

const SLOTS = ["dk1", "lt1", "dk2", "lt2",
               "accent1", "accent2", "accent3", "accent4", "accent5", "accent6",
               "hlink", "folHlink"];

function esc(text) {
  return String(text).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
                     .replace(/"/g, "&quot;");
}

async function applyTheme(file, theme) {
  const zip = await JSZip.loadAsync(fs.readFileSync(file));
  const name = Object.keys(zip.files).find(n => /^ppt\/theme\/theme\d+\.xml$/.test(n));
  if (!name) throw new Error("no theme part found in " + file);

  let xml = await zip.file(name).async("string");

  const scheme = SLOTS.map(slot => {
    const hex = (theme.colors[slot] || "000000").replace("#", "").toUpperCase();
    // dk1 and lt1 are conventionally system colours; srgbClr is accepted for all.
    return `<a:${slot}><a:srgbClr val="${hex}"/></a:${slot}>`;
  }).join("");

  xml = xml.replace(/<a:clrScheme name="[^"]*">[\s\S]*?<\/a:clrScheme>/,
                    `<a:clrScheme name="${esc(theme.name)}">${scheme}</a:clrScheme>`);
  xml = xml.replace(/(<a:theme[^>]*\sname=")[^"]*(")/, `$1${esc(theme.name)}$2`);

  zip.file(name, xml);
  fs.writeFileSync(file, await zip.generateAsync({ type: "nodebuffer" }));
}

module.exports = { applyTheme };
