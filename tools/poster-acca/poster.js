const pptxgen = require("pptxgenjs");

const pres = new pptxgen();
pres.defineLayout({ name: "ACCA_POSTER", width: 48, height: 36 });
pres.layout = "ACCA_POSTER";                 // must be set before any slide
pres.author = "Pranav Anil Singh";
pres.title  = "Restaurant Table, Order and Kitchen Queue Manager";

const INK   = "111111";
const BODY  = "222222";
const MUTED = "555555";
const MAROO = "7B1E3A";   // CSC CUC cougar maroon
const PURPL = "6B2FA0";   // CSC CUC purple
const GREEN = "00B050";   // the template's own accent
const RULE  = "CFCFCF";
const PANEL = "F4F2F7";
const TERM  = "14110F";

const HEAD = 36, SUB = 30, TEXT = 27, SMALL = 23;
const COLS = [0.8, 12.6, 24.4, 36.2];
const CW   = 10.9;

const s = pres.addSlide();
s.background = { color: "FFFFFF" };

// ---------------------------------------------------------------- header
s.addImage({ path: "image3.JPG", x: 2.0, y: 0.4, w: 4.0, h: 4.6 });
s.addImage({ path: "image1.jpg", x: 40.8, y: 0.4, w: 6.7, h: 4.3 });
s.addImage({ path: "image4.jpeg", x: 7.2, y: 1.6, w: 2.0, h: 2.6 });
s.addImage({ path: "image4.jpeg", x: 37.6, y: 1.6, w: 2.0, h: 2.6 });

s.addShape(pres.shapes.RECTANGLE, { x: 9.5, y: 0.35, w: 27.8, h: 4.35,
  fill: { color: GREEN }, line: { color: GREEN }, objectName: "titleBand" });
s.addText("Restaurant Table, Order & Kitchen Queue Manager",
  { x: 9.8, y: 0.6, w: 27.2, h: 1.9, fontSize: 54, bold: true, color: "FFFFFF",
    align: "center", valign: "middle", isTextBox: true, margin: 0 });
s.addText("A menu-driven C++ application built on four hand-written templated data structures",
  { x: 9.8, y: 2.55, w: 27.2, h: 0.65, fontSize: 25, italic: true, color: "EAF7EE",
    align: "center", valign: "middle", isTextBox: true, margin: 0 });
s.addText("PRANAV ANIL SINGH      ·      Faculty Advisor: Dr. Victor Govindaswamy      ·      CSC-6021 Data Structures and Algorithms II",
  { x: 9.8, y: 3.24, w: 27.2, h: 0.55, fontSize: 21, bold: true, color: "FFFFFF",
    align: "center", valign: "middle", isTextBox: true, margin: 0 });
s.addText("Concordia University Chicago",
  { x: 9.8, y: 3.82, w: 27.2, h: 0.5, fontSize: 20, color: "EAF7EE",
    align: "center", valign: "middle", isTextBox: true, margin: 0 });
s.addShape(pres.shapes.RECTANGLE, { x: 0.8, y: 5.5, w: 46.4, h: 0.06,
  fill: { color: MAROO }, line: { color: MAROO }, objectName: "headRule" });

// ---------------------------------------------------------------- helpers
let secN = 0;
function heading(x, y, text) {
  // The template marks every section with a solid green bar, not a bare word.
  // That bar is what visually separates one section from the next.
  s.addShape(pres.shapes.RECTANGLE, { x, y, w: CW, h: 0.82,
    fill: { color: GREEN }, line: { color: GREEN },
    objectName: "bar" + (++secN) });
  s.addText(text, { x: x + 0.22, y, w: CW - 0.44, h: 0.82, fontSize: HEAD, bold: true,
    color: "FFFFFF", valign: "middle", isTextBox: true, margin: 0 });
  return y + 1.02;
}
function para(x, y, text, size, colour) {
  size = size || TEXT;
  const perLine = (CW * 72) / (size * 0.485);
  const lines = Math.max(1, Math.ceil(text.length / perLine));
  const h = lines * size * 1.26 / 72 + 0.10;
  s.addText(text, { x, y, w: CW, h, fontSize: size, color: colour || BODY,
    isTextBox: true, margin: 0, fit: "shrink" });
  return y + h + 0.20;
}
function bullets(x, y, items, size) {
  size = size || TEXT;
  let yy = y;
  items.forEach(t => {
    const perLine = (CW * 72 - 40) / (size * 0.485);
    const lines = Math.max(1, Math.ceil(t.length / perLine));
    const h = lines * size * 1.26 / 72 + 0.10;
    s.addShape(pres.shapes.OVAL, { x: x + 0.06, y: yy + 0.21, w: 0.17, h: 0.17,
      fill: { color: GREEN }, line: { color: GREEN }, objectName: "b" + (secN) + yy });
    s.addText(t, { x: x + 0.42, y: yy, w: CW - 0.42, h, fontSize: size, color: BODY,
      isTextBox: true, margin: 0, fit: "shrink" });
    yy += h + 0.22;
  });
  return yy + 0.06;
}
function label(x, y, text) {
  s.addText(text, { x, y, w: CW, h: 0.58, fontSize: SUB, bold: true, color: MAROO,
    isTextBox: true, margin: 0 });
  return y + 0.64;
}
function terminal(x, y, lines, size) {
  size = size || 20;
  const h = lines.length * size * 1.34 / 72 + 0.5;
  s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x, y, w: CW, h, rectRadius: 0.02,
    fill: { color: TERM }, line: { color: TERM }, objectName: "term" + y });
  s.addText(lines.map((t, i) => ({ text: t, options: { breakLine: i < lines.length - 1,
    color: t.indexOf("!!") === 0 ? "E8A09A" : (t.indexOf("->") === 0 ? "9FD9A7" : "E4E9EE") } })),
    { x: x + 0.25, y: y + 0.2, w: CW - 0.5, h: h - 0.4, fontSize: size,
      fontFace: "Consolas", isTextBox: true, margin: 0, lineSpacingMultiple: 1.12 });
  return y + h + 0.2;
}

// ================================================================ COLUMN 1
let y = 6.2;
const x1 = COLS[0];
y = heading(x1, y, "Abstract");
y = para(x1, y, "A restaurant floor is three queues of different shapes at once: parties waiting for a table, tickets waiting on the kitchen rail, and orders waiting to be paid. This application models all three in one menu-driven C++ program covering the full service workflow from seating to payment.");
y = para(x1, y, "The goal was not to use a library, but to build the containers underneath it. Every structure holding domain data is implemented from scratch and templated. No Standard Library container holds a single domain object.");
y = para(x1, y, "All demonstration data is synthetic. No real personal, financial or payment information exists anywhere in the project.", TEXT, MUTED);

y += 0.3;
y = heading(x1, y, "Key OOP Concepts");
y = bullets(x1, y, [
  "Encapsulation — every data member private; validating setters mean an invariant cannot be broken from outside.",
  "Inheritance and runtime polymorphism — MenuItem to FoodItem, BeverageItem and SpecialItem; Order to DineInOrder and TakeoutOrder.",
  "Composition — Restaurant owns tables, orders, menu items, tickets and payments, and destroying it destroys all of them.",
  "Rule of Three — five owning classes each implement destructor, copy constructor and copy assignment.",
  "Operator overloading — eight operators, each where it reads naturally: << == < + += - * and subscript.",
  "Templates and cascading templates — HashMap<int, Stack<string>> compiles and is exercised by the test suite.",
  "const correctness — every getter and every query a report uses is const; read-only parameters are const references.",
]);

// ================================================================ COLUMN 2
y = 6.2;
const x2 = COLS[1];
y = heading(x2, y, "Data Structures, and Why");
[["Queue<T>  —  kitchen rail",
  "Tickets cook in arrival order. Linked rather than a fixed array, so it can never report a false overflow. Enqueue and dequeue are O(1)."],
 ["Stack<T>  —  undo history",
  "Only the newest action can safely be reversed; an older one may have been built on top of it. That is LIFO by definition."],
 ["HashMap<K,V>  —  order lookup",
  "Orders are fetched by id constantly. Separate chaining rather than open addressing, because deletion unlinks a node with no tombstone bookkeeping."],
 ["ArrayList<T>  —  lines and reports",
  "Contiguous and indexable, with a stable merge sort at O(n log n) so ties in a ranked report keep insertion order."],
].forEach(([h, b]) => { y = label(x2, y, h); y = para(x2, y, b); });
y = para(x2, y, "All four own heap memory and are verified leak-free with leaks --atExit.", SMALL, MUTED);

y += 0.3;
y = heading(x2, y, "System Architecture");
const layers = [
  ["PRESENTATION", "main.cpp — four lines of wiring\nMenuSystem — ten submenus, every prompt", PURPL],
  ["CONTROL", "Restaurant — composition root and the\nonly owner of every domain object", MAROO],
  ["DOMAIN", "MenuItem (+3)  Order (+2)  Table\nKitchenTicket  Payment  Money  OrderLine", "B07B00"],
  ["DATA STRUCTURES", "Queue  Stack  HashMap  ArrayList\nall templated, all Rule of Three", "2E7D32"],
  ["PERSISTENCE / PERF", "Persistence — CSV save, load, backup\nBenchmark — std::chrono measurement", "1565A0"],
];
layers.forEach(([name, body, colour], i) => {
  const ly = y + i * 1.62;
  s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: x2, y: ly, w: CW, h: 1.36, rectRadius: 0.03,
    fill: { color: "FFFFFF" }, line: { color: colour, width: 2.5 }, objectName: "arch" + i });
  s.addText(name, { x: x2 + 0.25, y: ly + 0.1, w: CW - 0.5, h: 0.42, fontSize: 22, bold: true,
    color: colour, isTextBox: true, margin: 0 });
  s.addText(body, { x: x2 + 0.25, y: ly + 0.5, w: CW - 0.5, h: 0.8, fontSize: 19, color: BODY,
    isTextBox: true, margin: 0, lineSpacingMultiple: 1.1 });
  if (i < layers.length - 1) {
    s.addShape(pres.shapes.LINE, { x: x2 + CW / 2, y: ly + 1.36, w: 0, h: 0.26,
      line: { color: MUTED, width: 2, endArrowType: "triangle" }, objectName: "archarrow" + i });
  }
});
y += layers.length * 1.62 + 0.1;
y = para(x2, y, "Each layer depends only on the one beneath it. Restaurant never prints; MenuSystem never computes a total. That is why main() holds four lines and not the application.", SMALL, MUTED);

// ================================================================ COLUMN 3
y = 6.2;
const x3 = COLS[2];
y = heading(x3, y, "Persistence and Error Handling");
y = bullets(x3, y, [
  "Five CSV files — meta, menu, tables, orders, payments. The format is documented in the README.",
  "Money is stored as an integer number of CENTS. A double cannot represent 0.10 exactly, so a bill summed in doubles drifts; cents reload to the same total.",
  "Lines are added to an order BEFORE its status is applied, because a PAID order rejects new items — the same guard that protects it at runtime.",
  "A failed load CLEARS the restaurant rather than leaving half a file in memory, and names the file and line that failed.",
  "Every prompt reads a whole line and parses it, so a stray letter cannot leave the stream in a failed state.",
]);
y = terminal(x3, y, [
  "!! menu.csv line 1 id: 'NOT_A_NUMBER'",
  "   is not a whole number",
  "-> starting empty so nothing is",
  "   overwritten by accident",
]);

y += 0.2;
y = heading(x3, y, "The Application Running");
y = terminal(x3, y, [
  "Order #5002  DINE-IN  table 12  party of 8",
  "  server Andre  [PAID]",
  "   8 x Chef Tasting Plate  $18.00  $144.00",
  "  Subtotal                        $144.00",
  "  Tax                              $14.76",
  "  Gratuity  (18%, party of 8)      $25.92",
  "  TOTAL                           $184.68",
  "",
  "KITCHEN RAIL (2 waiting, FIFO)",
  "  Ticket 9002  order #5003  P3  10m",
  "  Ticket 9003  order #5004  P3   6m",
  "",
  "ORDER HASH TABLE",
  "  buckets 101   collisions 0",
  "  longest chain 1   load factor 0.040",
], 19);

y += 0.25;
y = heading(x3, y, "Future Directions");
y = para(x3, y, "PROPOSED, NOT IMPLEMENTED: a balanced tree index for range queries over order times; a binary heap if true priority dispatch were ever needed; demand forecasting from the stored sales history. None of these exist in the submitted code.", SMALL);

y += 0.15;
y = heading(x3, y, "Project Repository");
s.addText("github.com/Pranavxoxo/CSC6021-Restaurant-Manager",
  { x: x3, y: y, w: CW, h: 0.55, fontSize: 22, bold: true, color: MAROO,
    fontFace: "Consolas", isTextBox: true, margin: 0 });
y = para(x3, y + 0.6, "Complete source, both UML diagrams, this poster, the slide deck, the performance log and the full commit history.", SMALL, MUTED);

// ================================================================ COLUMN 4
y = 6.2;
const x4 = COLS[3];
y = heading(x4, y, "Performance");
// Drawn with shapes rather than addChart: a native chart is invisible in the
// exported JPG, and the poster has to carry the evidence in every format.
(function barChart(cx, cy, cw, ch) {
  const PAD_L = 1.45, PAD_R = 0.25, PAD_T = 1.40, PAD_B = 1.05;
  const plotW = cw - PAD_L - PAD_R, plotH = ch - PAD_T - PAD_B;
  const baseY = cy + PAD_T + plotH, peak = 0.016;
  const data = [["n = 250", 0.0020, 0.0017], ["n = 1000", 0.0020, 0.0035], ["n = 4000", 0.0022, 0.0150]];

  s.addShape(pres.shapes.RECTANGLE, { x: cx, y: cy, w: cw, h: ch,
    fill: { color: "FFFFFF" }, line: { color: RULE, width: 1 }, objectName: "chartFrame" });

  for (let i = 0; i <= 4; i++) {
    const gy = baseY - plotH * i / 4;
    s.addShape(pres.shapes.LINE, { x: cx + PAD_L, y: gy, w: plotW, h: 0,
      line: { color: i === 0 ? BODY : "E4E4E4", width: i === 0 ? 1.5 : 1 }, objectName: "grid" + i });
    s.addText((peak * i / 4).toFixed(3), { x: cx + 0.1, y: gy - 0.2, w: 1.2, h: 0.4,
      fontSize: 15, color: MUTED, align: "right", valign: "middle", isTextBox: true, margin: 0 });
  }
  // kept inside the left gutter so it cannot collide with the legend
  s.addText("ms", { x: cx + 0.1, y: cy + 0.14, w: 1.25, h: 0.34,
    fontSize: 14, color: MUTED, align: "right", isTextBox: true, margin: 0 });

  const groupW = plotW / data.length, barW = groupW * 0.24;
  data.forEach(([label, hash, scan], i) => {
    const gx = cx + PAD_L + groupW * i + groupW / 2;
    [[hash, MAROO], [scan, "1565A0"]].forEach(([v, colour], j) => {
      const bh = (v / peak) * plotH;
      const bx = gx - barW * 1.25 + j * barW * 1.5;
      s.addShape(pres.shapes.RECTANGLE, { x: bx, y: baseY - bh, w: barW, h: bh,
        fill: { color: colour }, line: { color: colour }, objectName: "bar" + i + j });
      s.addText(v.toFixed(4), { x: bx - 0.07, y: baseY - bh - 0.42, w: barW + 0.14, h: 0.36,
        fontSize: 13, color: BODY, align: "center", isTextBox: true, margin: 0 });
    });
    s.addText(label, { x: gx - groupW / 2, y: baseY + 0.12, w: groupW, h: 0.45,
      fontSize: 18, bold: true, color: BODY, align: "center", isTextBox: true, margin: 0 });
  });

  [[MAROO, "HashMap lookup x1000  —  O(1) average"], ["1565A0", "Linear scan by status  —  O(n)"]]
    .forEach(([colour, text], i) => {
      const ly = cy + 0.18 + i * 0.36;
      s.addShape(pres.shapes.RECTANGLE, { x: cx + PAD_L, y: ly, w: 0.26, h: 0.26,
        fill: { color: colour }, line: { color: colour }, objectName: "leg" + i });
      s.addText(text, { x: cx + PAD_L + 0.4, y: ly - 0.06, w: 8.5, h: 0.4,
        fontSize: 16, color: BODY, valign: "middle", isTextBox: true, margin: 0 });
    });
})(x4, y, CW, 6.4);

y += 6.6;
y = para(x4, y, "The dataset grows 16 times across these three runs. The hash lookup stays flat at about 0.002 ms; the linear scan grows roughly nine times, in step with n.", SMALL);
y = para(x4, y, "A measurement is evidence, not proof. A fast lookup does not demonstrate O(1) — it is consistent with it. What supports the claim is the SHAPE of the two curves as n grows, which is why the suite runs at several dataset sizes rather than one. The linear scan is included purely as the contrast case.", SMALL, MUTED);

y += 0.25;
y = heading(x4, y, "Testing and Results");
s.addTable([
  [{ text: "Suite", options: { bold: true } }, { text: "Checks", options: { bold: true } }],
  ["ds_smoke — containers, deep copy, rehash", "23"],
  ["domain_smoke — polymorphism, clone", "22"],
  ["workflow_smoke — service flow, invariants", "34"],
  ["restaurant_smoke — ownership, undo, reports", "45"],
  ["persistence_smoke — round trip, corrupt files", "25"],
], { x: x4, y: y, w: CW, colW: [8.5, 2.4], fontSize: 20, color: BODY, fontFace: "Calibri",
     border: { type: "solid", color: RULE, pt: 1 }, fill: { color: "FFFFFF" },
     rowH: 0.52, valign: "middle", margin: [0.04, 0.12, 0.04, 0.12] });
y += 3.35;
s.addText("149 checks   ·   0 bytes leaked   ·   0 warnings",
  { x: x4, y: y, w: CW, h: 0.55, fontSize: 22, bold: true, color: GREEN, isTextBox: true, margin: 0 });
y += 0.8;

y = heading(x4, y, "Conclusion and Lessons");
y = bullets(x4, y, [
  "Storing money as a double would have been the quietest bug in the project; integer cents removed a whole class of error before it happened.",
  "invalid_argument derives from logic_error, so catching the base first made the derived handler unreachable. The compiler found it, not a test.",
  "Owning polymorphic pointers forces a virtual clone(): the copier only has a base pointer and cannot know which constructor to call.",
  "Kitchen escalation is O(n) on purpose so the common dequeue stays O(1). There is no free structure, only a choice about where the cost goes.",
], SMALL);


// ---------------------------------------------------------------- footer
s.addShape(pres.shapes.RECTANGLE, { x: 0.8, y: 35.1, w: 46.4, h: 0.04,
  fill: { color: RULE }, line: { color: RULE }, objectName: "footRule" });
s.addText("CSC-6021 Individual OOP Portfolio Project      ·      C++17, no Standard Library containers for domain data      ·      17 classes, 4 templated ADTs, ~5,600 lines, 149 tests",
  { x: 0.8, y: 35.25, w: 46.4, h: 0.5, fontSize: 19, color: MUTED, align: "center", isTextBox: true, margin: 0 });

(async () => {
  await pres.writeFile({ fileName: "ACCA-Poster-Restaurant-Manager.pptx" });
  console.log("poster written");
})();
