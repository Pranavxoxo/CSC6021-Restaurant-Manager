const pptxgen = require("pptxgenjs");
const THEME = require("./theme.js");

const pres = new pptxgen();
pres.layout = "LAYOUT_WIDE";            // 13.3 x 7.5 inches - set BEFORE any slide
pres.theme = { headFontFace: THEME.headFontFace, bodyFontFace: THEME.bodyFontFace };
pres.author = "Pranav Anil Singh";
pres.title  = "Restaurant Table, Order and Kitchen Queue Manager";
pres.subject = "CSC-6021 Individual OOP Portfolio Project";

const C = pres.SchemeColor;
const T = THEME.colors;

// ---------------------------------------------------------------- layouts

pres.defineSlideMaster({
  title: "TITLE_DARK",
  background: { color: T.accent6 },
  objects: [
    { placeholder: { options: { name: "title", type: "title", x: 0.9, y: 2.25, w: 11.5, h: 1.5,
        fontSize: 42, bold: true, color: C.background1, align: "left", valign: "bottom" }, text: " " } },
    { placeholder: { options: { name: "body", type: "body", x: 0.95, y: 3.9, w: 11.4, h: 1.9,
        fontSize: 16, color: T.accent2, valign: "top" }, text: " " } },
  ],
});

pres.defineSlideMaster({
  title: "CONTENT",
  background: { color: C.background1 },
  objects: [
    { placeholder: { options: { name: "title", type: "title", x: 0.6, y: 0.42, w: 12.1, h: 0.72,
        fontSize: 32, bold: true, color: C.text1, align: "left", valign: "middle" }, text: " " } },
    { text: { text: "Pranav Anil Singh  |  CSC-6021  |  Restaurant Table, Order & Kitchen Queue Manager",
        options: { x: 0.6, y: 6.92, w: 10.2, h: 0.3, fontSize: 10, color: T.accent5, isTextBox: true, margin: 0 } } },
  ],
  slideNumber: { x: 12.1, y: 6.92, w: 0.6, h: 0.3, align: "right", fontSize: 10, color: T.accent5 },
});

pres.defineSlideMaster({
  title: "SECTION_DARK",
  background: { color: T.accent1 },
  objects: [
    { placeholder: { options: { name: "title", type: "title", x: 0.9, y: 3.0, w: 11.5, h: 1.0,
        fontSize: 38, bold: true, color: C.background1, align: "left", valign: "middle" }, text: " " } },
    { placeholder: { options: { name: "body", type: "body", x: 0.95, y: 4.0, w: 11.4, h: 0.9,
        fontSize: 15, color: "F7E4E1", valign: "top" }, text: " " } },
  ],
});

// ---------------------------------------------------------------- helpers

let CARD = 0;
function card(slide, x, y, w, h, opts) {
  opts = opts || {};
  slide.addShape(pres.shapes.ROUNDED_RECTANGLE, {
    x, y, w, h, rectRadius: 0.06,
    fill: { color: opts.fill || C.background2 },
    line: { color: opts.line || T.lt2, width: 1 },
    shadow: { type: "outer", color: "C9BFB6", blur: 6, offset: 1, angle: 90, opacity: 0.35 },
    objectName: "card" + (++CARD),
  });
}

function numberDot(slide, x, y, label, colour) {
  slide.addShape(pres.shapes.OVAL, {
    x, y, w: 0.42, h: 0.42, fill: { color: colour || T.accent1 }, line: { color: colour || T.accent1 },
    objectName: "dot" + label,
  });
  slide.addText(String(label), { x, y, w: 0.42, h: 0.42, align: "center", valign: "middle",
    fontSize: 15, bold: true, color: C.background1, isTextBox: true, margin: 0 });
}

// ================================================================ SECTION 1
pres.addSection({ title: "Overview" });

let s = pres.addSlide({ masterName: "TITLE_DARK", sectionTitle: "Overview" });
s.addText("Restaurant Table, Order & Kitchen Queue Manager", { placeholder: "title" });
s.addText([
  { text: "A menu-driven C++17 application built on four hand-written templated data structures", options: { breakLine: true, fontSize: 17, color: "E8DCD6" } },
  { text: "Pranav Anil Singh", options: { breakLine: true, bold: true, fontSize: 16, color: C.background1 } },
  { text: "CSC-6021 Data Structures and Algorithms II  ·  Instructor: Dr. Victor Govindaswamy", options: { breakLine: true, fontSize: 14, color: T.accent2 } },
  { text: "Concordia University Chicago  ·  Individual OOP Portfolio Project", options: { fontSize: 14, color: T.accent2 } },
], { placeholder: "body" });
s.addShape(pres.shapes.RECTANGLE, { x: 0.95, y: 2.1, w: 1.5, h: 0.08, fill: { color: T.accent1 }, line: { color: T.accent1 }, objectName: "titleMark" });
s.addNotes("Open here. Name, course, instructor. One sentence: the point of the project is not the restaurant, it is that every container holding domain data is one I wrote.");

// ---------------------------------------------------------------- problem
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Overview" });
s.addText("A restaurant floor is three queues at once", { placeholder: "title" });

const problems = [
  ["1", "Parties waiting for a table", "Seating has to respect capacity and never double-seat a table. The smallest table that fits should be used, or a two-top takes the eight-top a later group needs.", T.accent1],
  ["2", "Tickets waiting on the rail", "The kitchen cooks in arrival order. Strict FIFO, with one deliberate exception for an allergy refire.", T.accent4],
  ["3", "Orders waiting to be paid", "A bill is a historical record. Once paid it is final, and the table it occupied is released.", T.accent2],
];
problems.forEach(([n, head, body, colour], i) => {
  const x = 0.6 + i * 4.12;
  card(s, x, 1.45, 3.86, 2.95);
  numberDot(s, x + 0.28, 1.72, n, colour);
  s.addText(head, { x: x + 0.28, y: 2.28, w: 3.3, h: 0.6, fontSize: 17, bold: true, color: C.text1, isTextBox: true, margin: 0 });
  s.addText(body, { x: x + 0.28, y: 2.92, w: 3.3, h: 1.3, fontSize: 13, color: T.dk2, isTextBox: true, margin: 0 });
});

card(s, 0.6, 4.72, 12.1, 1.55, { fill: T.lt2 });
s.addText("The goal was not to use a library, but to build the containers underneath it.", { x: 0.95, y: 4.95, w: 11.4, h: 0.4, fontSize: 19, bold: true, color: T.accent1, isTextBox: true, margin: 0 });
s.addText("Every structure holding domain data — the kitchen queue, the undo stack, the order index and the line-item list — is implemented from scratch and templated. No STL container holds a single domain object. All demonstration data is synthetic.",
  { x: 0.95, y: 5.4, w: 11.4, h: 0.8, fontSize: 13.5, color: T.dk2, isTextBox: true, margin: 0 });
s.addNotes("Three queues of different shapes. That framing is why the project needs a queue, a stack and a hash table rather than one container.");


// ================================================================ SECTION 2
pres.addSection({ title: "Design" });

s = pres.addSlide({ masterName: "SECTION_DARK", sectionTitle: "Design" });
s.addText("Design", { placeholder: "title" });
s.addText("Architecture, the class model, and the four structures underneath it", { placeholder: "body" });

// ---------------------------------------------------------------- Figure 1
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Design" });
s.addText("Figure 1 — organisational and system architecture", { placeholder: "title" });

const layers = [
  ["PRESENTATION",       "main.cpp  ·  MenuSystem — ten submenus, every prompt",                          T.accent4],
  ["CONTROL",            "Restaurant — composition root, the only owner of domain objects",               T.accent1],
  ["DOMAIN",             "MenuItem (+3)  ·  Order (+2)  ·  Table  ·  KitchenTicket  ·  Payment  ·  Money", T.accent3],
  ["DATA STRUCTURES",    "Queue  ·  Stack  ·  HashMap  ·  ArrayList — all templated, all Rule of Three",   "7A5C9E"],
  ["PERSISTENCE & PERF", "Persistence — CSV save, load, backup  ·  Benchmark — std::chrono",               T.accent2],
];
layers.forEach(([name, body, colour], i) => {
  const y = 1.42 + i * 0.92;
  s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 1.5, y, w: 8.6, h: 0.74, rectRadius: 0.05,
    fill: { color: C.background1 }, line: { color: colour, width: 2 }, objectName: "layer" + i });
  s.addText(name, { x: 1.75, y, w: 2.6, h: 0.74, fontSize: 13, bold: true, color: colour, valign: "middle", isTextBox: true, margin: 0 });
  s.addText(body, { x: 4.25, y, w: 5.7, h: 0.74, fontSize: 11.5, color: T.dk2, valign: "middle", isTextBox: true, margin: 0 });
  if (i < layers.length - 1) {
    s.addShape(pres.shapes.LINE, { x: 5.8, y: y + 0.74, w: 0, h: 0.18,
      line: { color: T.accent5, width: 1.5, endArrowType: "triangle" }, objectName: "arrow" + i });
  }
});

card(s, 10.4, 1.42, 2.35, 4.22, { fill: T.lt2 });
s.addText("Each layer depends only on the one beneath it.", { x: 10.6, y: 1.62, w: 1.98, h: 0.8, fontSize: 13, bold: true, color: T.accent1, isTextBox: true, margin: 0 });
s.addText([
  { text: "Restaurant never prints.", options: { breakLine: true, bold: true } },
  { text: "MenuSystem never computes a total.", options: { breakLine: true, bold: true } },
  { text: "", options: { breakLine: true } },
  { text: "That is why main() is four lines of wiring and the application is not inside it.", options: {} },
], { x: 10.6, y: 2.5, w: 1.98, h: 3.0, fontSize: 11.5, color: T.dk2, isTextBox: true, margin: 0 });
s.addText("Full-resolution version: docs/diagrams/01-architecture-uml.svg", { x: 0.6, y: 6.5, w: 7, h: 0.3, fontSize: 10, italic: true, color: T.accent5, isTextBox: true, margin: 0 });
s.addNotes("Point top to bottom. The sentence that matters: each layer depends only on the one beneath it, Restaurant never prints and MenuSystem never computes a total.");

// ---------------------------------------------------------------- Figure 2
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Design" });
s.addText("Figure 2 — class model: two hierarchies and one owner", { placeholder: "title" });

s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 4.6, y: 1.35, w: 4.1, h: 0.95, rectRadius: 0.05,
  fill: { color: T.accent1 }, line: { color: T.accent1 }, objectName: "rootBox" });
s.addText([
  { text: "Restaurant\n", options: { bold: true, fontSize: 16, color: C.background1 } },
  { text: "composition root · owns every domain object", options: { fontSize: 10.5, color: "F7E4E1" } },
], { x: 4.6, y: 1.35, w: 4.1, h: 0.95, align: "center", valign: "middle", isTextBox: true, margin: 0 });

function hierarchy(x, base, baseNote, kids, colour) {
  s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x, y: 2.95, w: 3.8, h: 0.9, rectRadius: 0.05,
    fill: { color: C.background1 }, line: { color: colour, width: 2 }, objectName: "base" + x });
  s.addText([
    { text: base + "\n", options: { bold: true, italic: true, fontSize: 15, color: colour } },
    { text: baseNote, options: { fontSize: 10.5, color: T.dk2 } },
  ], { x, y: 2.95, w: 3.8, h: 0.9, align: "center", valign: "middle", isTextBox: true, margin: 0 });
  const w = (3.8 - (kids.length - 1) * 0.14) / kids.length;
  kids.forEach(([k, note], i) => {
    const kx = x + i * (w + 0.14);
    s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: kx, y: 4.35, w, h: 1.0, rectRadius: 0.05,
      fill: { color: T.lt2 }, line: { color: T.lt2 }, objectName: "kid" + x + i });
    s.addText([
      { text: k + "\n", options: { bold: true, fontSize: 11.5, color: C.text1 } },
      { text: note, options: { fontSize: 9.5, color: T.dk2 } },
    ], { x: kx + 0.06, y: 4.35, w: w - 0.12, h: 1.0, align: "center", valign: "middle", isTextBox: true, margin: 0 });
    s.addShape(pres.shapes.LINE, { x: kx + w / 2, y: 4.1, w: 0, h: 0.25,
      line: { color: T.accent5, width: 1.25 }, objectName: "gl" + x + i });
  });
  s.addShape(pres.shapes.LINE, { x: x + 0.3, y: 4.1, w: 3.2, h: 0, line: { color: T.accent5, width: 1.25 }, objectName: "bar" + x });
  s.addShape(pres.shapes.LINE, { x: x + 1.9, y: 3.85, w: 0, h: 0.25, line: { color: T.accent5, width: 1.25 }, objectName: "stem" + x });
}
hierarchy(0.6, "MenuItem", "abstract · virtual sellingPrice, clone · validating getters and setters", [
  ["FoodItem", "spice adds\nprep time"], ["BeverageItem", "over 16oz\n+25%"], ["SpecialItem", "discount,\nportions"]], T.accent3);
hierarchy(8.9, "Order", "abstract · virtual total, serviceCharge, clone · validating getters and setters", [
  ["DineInOrder", "18% gratuity\nparty of 6+"], ["TakeoutOrder", "flat $1.50\npackaging"]], T.accent4);

[[2.5, "owns 1..*"], [10.8, "owns 0..*"]].forEach(([x, label], i) => {
  s.addShape(pres.shapes.LINE, { x: i === 0 ? 4.6 : 8.7, y: 1.95, w: i === 0 ? -2.1 : 2.1, h: 1.0,
    line: { color: T.accent5, width: 1.5 }, objectName: "own" + i });
  s.addText(label, { x: x - 0.5, y: 2.3, w: 1.6, h: 0.3, fontSize: 10, color: T.dk2, align: "center", isTextBox: true, margin: 0 });
});

card(s, 0.6, 5.62, 12.1, 0.82, { fill: T.lt2 });
s.addText([
  { text: "Why clone() exists:  ", options: { bold: true, color: T.accent1 } },
  { text: "Restaurant owns raw MenuItem* and Order*, so it needs the Rule of Three. The copy constructor cannot copy the pointers — that is a double free — and cannot call a concrete constructor either, because it only has a base pointer. So every polymorphic class has a virtual clone(), and the copy asks each object to copy itself.", options: { color: T.dk2 } },
], { x: 0.9, y: 5.78, w: 11.5, h: 0.55, fontSize: 12, isTextBox: true, margin: 0 });
s.addNotes("This is the design explanation to give if asked for one. Full class diagram with attributes, operations and multiplicities is docs/diagrams/02-class-uml.svg in the repo.");

// ---------------------------------------------------------------- the four ADTs
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Design" });
s.addText("Four containers, written from scratch", { placeholder: "title" });

const ds = [
  ["Queue<T>", "Kitchen rail", T.accent1,
   "Tickets cook in arrival order. Linked rather than a fixed array, so it can never report a false overflow.",
   "enqueue / dequeue  O(1)"],
  ["Stack<T>", "Undo history", T.accent4,
   "Only the newest action can safely be reversed — an older one may have been built on top of it. LIFO by definition.",
   "push / pop  O(1)"],
  ["HashMap<K,V>", "Order lookup by id", "7A5C9E",
   "Separate chaining, not open addressing: deletion unlinks a node with no tombstone bookkeeping. Rehashes past 0.75.",
   "insert / at  O(1) average"],
  ["ArrayList<T>", "Order lines, reports", T.accent2,
   "Contiguous and indexable, with a stable merge sort so ties in a ranked report keep insertion order.",
   "add  O(1) amortised · sort  O(n log n)"],
];
ds.forEach(([name, use, colour, why, big], i) => {
  const x = 0.6 + (i % 2) * 6.2;
  const y = 1.4 + Math.floor(i / 2) * 2.3;
  card(s, x, y, 5.9, 2.05);
  s.addShape(pres.shapes.OVAL, { x: x + 0.28, y: y + 0.26, w: 0.3, h: 0.3, fill: { color: colour }, line: { color: colour }, objectName: "dsdot" + i });
  s.addText(name, { x: x + 0.72, y: y + 0.18, w: 2.9, h: 0.45, fontSize: 16, bold: true, color: C.text1, fontFace: "Consolas", isTextBox: true, margin: 0 });
  s.addText(use, { x: x + 3.5, y: y + 0.22, w: 2.2, h: 0.38, fontSize: 12, bold: true, color: colour, align: "right", isTextBox: true, margin: 0 });
  s.addText(why, { x: x + 0.3, y: y + 0.72, w: 5.3, h: 0.78, fontSize: 12, color: T.dk2, isTextBox: true, margin: 0 });
  s.addText(big, { x: x + 0.3, y: y + 1.52, w: 5.3, h: 0.35, fontSize: 11.5, bold: true, color: colour, isTextBox: true, margin: 0 });
});
s.addText("Cascading templates:  HashMap<int, Stack<std::string>>  compiles and is exercised by the test suite.",
  { x: 0.6, y: 6.15, w: 12.1, h: 0.35, fontSize: 12.5, italic: true, color: T.accent1, isTextBox: true, margin: 0 });
s.addNotes("If asked why a hash table and not a tree: lookup by id is the hot path, I do not need ordered traversal by id, so I paid nothing for ordering I was not using.");

// ---------------------------------------------------------------- C++ feature map
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Design" });
s.addText("Where each C++ feature actually lives", { placeholder: "title" });

const feat = [
  ["Encapsulation", "Every data member private. Setters validate, so an invariant cannot be broken from outside.", "Table::setSeats refuses to resize an occupied table"],
  ["const correctness", "Read-only parameters are const T&. Every getter and every query a report uses is const.", "findOrder has a const and a non-const overload"],
  ["Constructors", "Default and parameterised on every class; copy constructors where copying is meaningful.", "DineInOrder(id, epoch, table, server, party)"],
  ["Copy semantics", "Rule of Three on all five owning classes. Deep copy, verified leak-free.", "Restaurant copy clones every MenuItem* and Order*"],
  ["Operator overloading", "Eight operators, each where it reads naturally rather than for the sake of it.", "<<  ==  <  +  +=  -  *  []"],
  ["Templates", "Four container templates, plus a cascading instantiation exercised by the tests.", "HashMap<int, Stack<std::string>>"],
  ["Header organisation", "One class per header, #ifndef guards throughout, templates split .h / .tpp.", "include/ds, domain, core, io, perf, ui"],
];
feat.forEach(([name, body, example], i) => {
  const y = 1.32 + i * 0.73;
  s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 0.6, y, w: 12.1, h: 0.64, rectRadius: 0.04,
    fill: { color: i % 2 ? C.background1 : T.lt2 }, line: { color: i % 2 ? T.lt2 : T.lt2, width: 1 },
    objectName: "feat" + i });
  s.addText(name, { x: 0.82, y, w: 2.25, h: 0.64, fontSize: 12.5, bold: true, color: T.accent1,
    valign: "middle", isTextBox: true, margin: 0 });
  s.addText(body, { x: 3.12, y, w: 5.5, h: 0.64, fontSize: 11.5, color: T.dk2,
    valign: "middle", isTextBox: true, margin: 0 });
  s.addText(example, { x: 8.75, y, w: 3.75, h: 0.64, fontSize: 10.5, color: C.text1,
    fontFace: "Consolas", valign: "middle", isTextBox: true, margin: 0 });
});
s.addNotes("Do not read this slide out. Point at two rows: const correctness and the cascading template. The right-hand column is where to look in the code if asked.");

// ---------------------------------------------------------------- polymorphism
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Design" });
s.addText("One call, different behaviour", { placeholder: "title" });

s.addText("Every row below is the same line of code running against a different concrete type. The caller holds only a base pointer and never asks what it is holding.",
  { x: 0.6, y: 1.28, w: 12.1, h: 0.55, fontSize: 13.5, color: T.dk2, isTextBox: true, margin: 0 });

const rows = [
  [{ text: "Call site", options: { bold: true } }, { text: "Concrete type", options: { bold: true } }, { text: "What happens", options: { bold: true } }, { text: "Result", options: { bold: true } }],
  ["item->sellingPrice()", "BeverageItem  20oz", "Over 16oz takes a 25% size upcharge", "$3.00 → $3.75"],
  ["item->sellingPrice()", "SpecialItem  25% off", "Discount applied to the base price", "$24.00 → $18.00"],
  ["item->prepMinutes()", "FoodItem  spice 3", "Hot dishes need an extra pass on the line", "14m → 16m"],
  ["item->prepMinutes()", "SpecialItem", "Fired on a dedicated pan, plates faster", "12m → 10m"],
  ["order->serviceCharge()", "DineInOrder  party of 8", "Automatic 18% gratuity on large parties", "$144.00 → $25.92"],
  ["order->serviceCharge()", "TakeoutOrder", "Flat packaging fee instead of gratuity", "$1.50"],
];
s.addTable(rows, {
  x: 0.6, y: 1.92, w: 12.1, colW: [2.9, 2.5, 4.6, 2.1],
  fontSize: 12, color: T.dk2, fontFace: "Calibri",
  border: { type: "solid", color: "E6DFD8", pt: 1 },
  fill: { color: C.background1 },
  rowH: 0.46, valign: "middle",
  margin: [0.06, 0.12, 0.06, 0.12],
});
card(s, 0.6, 5.5, 12.1, 0.95, { fill: T.lt2 });
s.addText([
  { text: "The point:  ", options: { bold: true, color: T.accent1 } },
  { text: "adding a fourth kind of menu item or a third kind of order means writing one new class. No call site changes, because no call site ever asks what type it is holding.", options: { color: T.dk2 } },
], { x: 0.9, y: 5.72, w: 11.5, h: 0.6, fontSize: 13, isTextBox: true, margin: 0 });
s.addNotes("Read one row out loud rather than all six. The 20oz drink is the clearest: one menu row covers every size.");

// ================================================================ SECTION 3
pres.addSection({ title: "Evidence" });

// ---------------------------------------------------------------- worked trace
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Evidence" });
s.addText("Worked trace — finding order 5002 in the hash table", { placeholder: "title" });

const steps = [
  ["1", "Hash the key", "hashKey(5002) returns 5002 — integer keys hash to themselves, so the work is in the modulo, not the hash."],
  ["2", "Pick the bucket", "5002 % 101 = 54.  101 is prime, which spreads consecutive order ids across buckets instead of clustering them."],
  ["3", "Walk the chain", "buckets_[54] holds a short linked list. Compare keys along it until one matches or the chain ends."],
  ["4", "Return or throw", "A match returns a reference to the Order*. No match throws out_of_range — the caller never gets a null it forgot to check."],
];
steps.forEach(([n, head, body], i) => {
  const y = 1.35 + i * 1.05;
  s.addShape(pres.shapes.OVAL, { x: 0.62, y: y + 0.04, w: 0.4, h: 0.4,
    fill: { color: T.accent1 }, line: { color: T.accent1 }, objectName: "step" + i });
  s.addText(n, { x: 0.62, y: y + 0.04, w: 0.4, h: 0.4, align: "center", valign: "middle",
    fontSize: 14, bold: true, color: C.background1, isTextBox: true, margin: 0 });
  s.addText(head, { x: 1.18, y, w: 6.2, h: 0.4, fontSize: 14.5, bold: true, color: C.text1, isTextBox: true, margin: 0 });
  s.addText(body, { x: 1.18, y: y + 0.38, w: 6.2, h: 0.62, fontSize: 11.5, color: T.dk2, isTextBox: true, margin: 0 });
  if (i < 3) s.addShape(pres.shapes.LINE, { x: 0.82, y: y + 0.46, w: 0, h: 0.58,
    line: { color: T.lt2, width: 2 }, objectName: "stepline" + i });
});

s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 7.7, y: 1.35, w: 5.0, h: 2.5, rectRadius: 0.05,
  fill: { color: "1C1714" }, line: { color: "1C1714" }, objectName: "traceTerm" });
s.addText([
  { text: "bucket 52  -> (empty)\n", options: { color: "7F8C99" } },
  { text: "bucket 53  -> 5103\n", options: { color: "7F8C99" } },
  { text: "bucket 54  -> 5002 -> 5305\n", options: { color: T.accent3 } },
  { text: "              ^ match, 1 compare\n", options: { color: T.accent2 } },
  { text: "bucket 55  -> (empty)\n", options: { color: "7F8C99" } },
  { text: "\nbuckets 101  collisions 0\nlongest chain 1  load 0.040", options: { color: "D8E2EC" } },
], { x: 7.92, y: 1.55, w: 4.6, h: 2.2, fontSize: 11.5, fontFace: "Consolas", isTextBox: true, margin: 0 });

card(s, 7.7, 4.05, 5.0, 1.85, { fill: T.lt2 });
s.addText("Why this is O(1) on average", { x: 7.95, y: 4.22, w: 4.5, h: 0.35, fontSize: 14, bold: true, color: C.text1, isTextBox: true, margin: 0 });
s.addText("The cost is one modulo plus the length of one chain. Load factor is held under 0.75 by rehashing, so chains stay short — the measured longest chain here is 1. If every key collided the chain would be length n and lookup would degrade to O(n), which is why the program reports longestChain() rather than asserting O(1).",
  { x: 7.95, y: 4.6, w: 4.5, h: 1.2, fontSize: 11, color: T.dk2, isTextBox: true, margin: 0 });
s.addNotes("This is the worked trace the brief asks for. Walk the four steps, then point at the bucket listing on the right.");

// ---------------------------------------------------------------- persistence
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Evidence" });
s.addText("Persistence and error handling", { placeholder: "title" });

const pts = [
  ["Money is stored as integer cents", "A double cannot represent 0.10 exactly, so a bill summed in doubles drifts. Cents reload to the same total, to the cent."],
  ["Lines load before status is applied", "A PAID order rejects new items — the same guard that protects it at runtime would otherwise reject its own saved data."],
  ["A failed load clears the object", "Half a file in memory is worse than none. The error names the file and the line that failed."],
  ["Prompts read a whole line and parse it", "A stray letter cannot leave the stream in a failed state and spin the menu forever."],
];
pts.forEach(([head, body], i) => {
  const y = 1.38 + i * 1.12;
  s.addShape(pres.shapes.OVAL, { x: 0.62, y: y + 0.06, w: 0.34, h: 0.34, fill: { color: T.accent1 }, line: { color: T.accent1 }, objectName: "pdot" + i });
  s.addText(String(i + 1), { x: 0.62, y: y + 0.06, w: 0.34, h: 0.34, align: "center", valign: "middle", fontSize: 13, bold: true, color: C.background1, isTextBox: true, margin: 0 });
  s.addText(head, { x: 1.12, y, w: 6.0, h: 0.42, fontSize: 15, bold: true, color: C.text1, isTextBox: true, margin: 0 });
  s.addText(body, { x: 1.12, y: 0.42 + y, w: 6.0, h: 0.62, fontSize: 12, color: T.dk2, isTextBox: true, margin: 0 });
});

s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 7.6, y: 1.38, w: 5.1, h: 2.5, rectRadius: 0.05,
  fill: { color: "1C1714" }, line: { color: "1C1714" }, objectName: "term1" });
s.addText([
  { text: "$ cat data/orders.csv\n", options: { color: T.accent2 } },
  { text: "DINEIN,5002,PAID,1764000100,1,\n  301,Chef Tasting Plate,1800,8\n  |12,Andre,8\n", options: { color: "D8E2EC" } },
  { text: "\nTAKEOUT,5003,OPEN,1764000200,1,\n  102,Garden Salad,950,1\n  |Guest-77,18:45,0", options: { color: "D8E2EC" } },
], { x: 7.82, y: 1.56, w: 4.7, h: 2.2, fontSize: 10.5, fontFace: "Consolas", isTextBox: true, margin: 0 });

s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 7.6, y: 4.08, w: 5.1, h: 1.55, rectRadius: 0.05,
  fill: { color: "1C1714" }, line: { color: "1C1714" }, objectName: "term2" });
s.addText([
  { text: "!! menu.csv line 1 id: 'NOT_A_NUMBER'\n   is not a whole number\n", options: { color: "E8A09A" } },
  { text: "-> starting empty so nothing is\n   overwritten by accident", options: { color: T.accent2 } },
], { x: 7.82, y: 4.26, w: 4.7, h: 1.25, fontSize: 10.5, fontFace: "Consolas", isTextBox: true, margin: 0 });

s.addText("Five CSV files — meta, menu, tables, orders, payments. The format is documented in the README.",
  { x: 7.6, y: 5.78, w: 5.1, h: 0.5, fontSize: 11.5, italic: true, color: T.accent5, isTextBox: true, margin: 0 });
s.addNotes("Demo beat: save, exit, relaunch, pull the paid order back up and show the same totals to the cent.");

// ---------------------------------------------------------------- performance
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Evidence" });
s.addText("What the timing does and does not prove", { placeholder: "title" });

s.addChart(pres.charts.BAR, [
  { name: "HashMap lookup x1000", labels: ["n = 250", "n = 1000", "n = 4000"], values: [0.0020, 0.0020, 0.0022] },
  { name: "Linear scan by status", labels: ["n = 250", "n = 1000", "n = 4000"], values: [0.0017, 0.0035, 0.0150] },
], {
  x: 0.6, y: 1.35, w: 7.5, h: 4.0,
  barDir: "col", barGapWidthPct: 60,
  chartColors: [T.accent1, T.accent4],
  showTitle: true, title: "Elapsed time as the dataset grows 16x", titleFontSize: 13,
  titleColor: T.dk2, titleFontFace: "+mn-lt",
  showValue: true, dataLabelPosition: "outEnd", dataLabelFontSize: 9,
  dataLabelColor: T.dk2, dataLabelFontFace: "+mn-lt", dataLabelFormatCode: "0.0000",
  showLegend: true, legendPos: "b", legendFontSize: 10, legendColor: T.dk2, legendFontFace: "+mn-lt",
  catAxisLabelColor: T.dk2, catAxisLabelFontSize: 11, catAxisLabelFontFace: "+mn-lt",
  valAxisLabelColor: T.dk2, valAxisLabelFontSize: 10, valAxisLabelFontFace: "+mn-lt",
  valAxisTitle: "milliseconds", showValAxisTitle: true, valAxisTitleFontSize: 10,
  valAxisTitleColor: T.dk2, valAxisTitleFontFace: "+mn-lt",
  valGridLine: { color: "E6DFD8", size: 1 }, catGridLine: { style: "none" },
  objectName: "perfChart",
});

card(s, 8.4, 1.35, 4.3, 1.65, { fill: T.lt2 });
s.addText("16x more data", { x: 8.65, y: 1.5, w: 3.8, h: 0.4, fontSize: 17, bold: true, color: T.accent1, isTextBox: true, margin: 0 });
s.addText([
  { text: "Hash lookup", options: { bold: true, color: T.accent1 } },
  { text: "  0.0020 → 0.0022 ms   (1.1x)\n", options: { color: T.dk2 } },
  { text: "Linear scan", options: { bold: true, color: T.accent4 } },
  { text: "  0.0017 → 0.0150 ms   (8.8x)", options: { color: T.dk2 } },
], { x: 8.65, y: 1.95, w: 3.8, h: 0.95, fontSize: 12.5, isTextBox: true, margin: 0 });

card(s, 8.4, 3.2, 4.3, 2.15);
s.addText("Evidence, not proof", { x: 8.65, y: 3.38, w: 3.8, h: 0.4, fontSize: 15, bold: true, color: C.text1, isTextBox: true, margin: 0 });
s.addText("A fast lookup does not demonstrate O(1) — it is consistent with O(1). What supports the claim is the shape of the two curves as n grows, which is why the suite runs at several sizes rather than one. The linear scan is in the suite purely as the contrast case.",
  { x: 8.65, y: 3.8, w: 3.8, h: 1.45, fontSize: 12, color: T.dk2, isTextBox: true, margin: 0 });

s.addText("Measured with std::chrono on synthetic data in a throwaway restaurant · results appended to data/performance.log · hash diagnostics report buckets, collisions and longest chain",
  { x: 0.6, y: 5.62, w: 12.1, h: 0.6, fontSize: 11.5, italic: true, color: T.accent5, isTextBox: true, margin: 0 });
s.addNotes("Say the key line out loud: the timing does not prove the complexity class, it is consistent with it. Then show menu 8 option 6 for the hash diagnostics.");

// ---------------------------------------------------------------- testing
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Evidence" });
s.addText("Testing and results", { placeholder: "title" });

[["149", "checks passing", T.accent1], ["0", "bytes leaked", T.accent2], ["0", "warnings  -Wall -Wextra", T.accent4]].forEach(([n, label, colour], i) => {
  const x = 0.6 + i * 4.12;
  card(s, x, 1.35, 3.86, 1.5);
  s.addText(n, { x: x + 0.25, y: 1.48, w: 3.4, h: 0.85, fontSize: 54, bold: true, color: colour, isTextBox: true, margin: 0 });
  s.addText(label, { x: x + 0.25, y: 2.32, w: 3.4, h: 0.4, fontSize: 13, color: T.dk2, isTextBox: true, margin: 0 });
});

const suites = [
  [{ text: "Suite", options: { bold: true } }, { text: "Checks", options: { bold: true } }, { text: "What it covers", options: { bold: true } }],
  ["ds_smoke", "23", "FIFO and LIFO order, deep copy, empty-structure errors, duplicate keys, rehashing, cascading templates"],
  ["domain_smoke", "22", "Runtime polymorphism, virtual clone, operator overloads, validation, templated merge sort"],
  ["workflow_smoke", "34", "Full service workflow, table invariants, status finality, gratuity and packaging rules"],
  ["restaurant_smoke", "45", "Composition root ownership, Rule of Three on the root, undo, search, reports"],
  ["persistence_smoke", "25", "Save and reload exactness, corrupt files, truncated records, missing directories"],
];
s.addTable(suites, {
  x: 0.6, y: 3.1, w: 12.1, colW: [2.4, 1.0, 8.7],
  fontSize: 12, color: T.dk2, fontFace: "Calibri",
  border: { type: "solid", color: "E6DFD8", pt: 1 },
  fill: { color: C.background1 }, rowH: 0.42, valign: "middle",
  margin: [0.06, 0.12, 0.06, 0.12],
});
s.addText("make tests  builds and runs all five suites · leaks --atExit confirms the Rule of Three on every owning class",
  { x: 0.6, y: 6.1, w: 12.1, h: 0.4, fontSize: 11.5, italic: true, color: T.accent5, isTextBox: true, margin: 0 });
s.addNotes("Run make tests live if there is time. It takes about two seconds.");

// ---------------------------------------------------------------- bug story
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Evidence" });
s.addText("A bug the compiler caught, and one the tests did not", { placeholder: "title" });

card(s, 0.6, 1.32, 5.9, 4.5);
s.addShape(pres.shapes.RECTANGLE, { x: 0.9, y: 1.58, w: 0.44, h: 0.44, fill: { color: T.accent1 }, line: { color: T.accent1 }, objectName: "bug1" });
s.addText("1", { x: 0.9, y: 1.58, w: 0.44, h: 0.44, align: "center", valign: "middle", fontSize: 15, bold: true, color: C.background1, isTextBox: true, margin: 0 });
s.addText("Unreachable exception handler", { x: 1.48, y: 1.56, w: 4.8, h: 0.48, fontSize: 16, bold: true, color: C.text1, isTextBox: true, margin: 0 });
s.addText("Ten menu handlers caught the base class first. Because std::invalid_argument derives from std::logic_error, the second handler could never run — every validation error was reported by the wrong branch.",
  { x: 0.9, y: 2.12, w: 5.3, h: 1.0, fontSize: 12, color: T.dk2, isTextBox: true, margin: 0 });
s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 0.9, y: 3.14, w: 5.3, h: 1.35, rectRadius: 0.05,
  fill: { color: "1C1714" }, line: { color: "1C1714" }, objectName: "bugterm1" });
s.addText([
  { text: "warning: exception of type\n'const std::invalid_argument&'\nwill be caught by earlier handler\n", options: { color: "E8A09A" } },
  { text: "note: for type 'const std::logic_error&'", options: { color: "7F8C99" } },
], { x: 1.08, y: 3.3, w: 5.0, h: 1.1, fontSize: 10.5, fontFace: "Consolas", isTextBox: true, margin: 0 });
s.addText([
  { text: "Fix:  ", options: { bold: true, color: T.accent1 } },
  { text: "catch the derived type first in all ten handlers. Found by -Wall -Wextra, not by a test — the messages happened to be identical, so behaviour looked correct.", options: { color: T.dk2 } },
], { x: 0.9, y: 4.62, w: 5.3, h: 1.0, fontSize: 12, isTextBox: true, margin: 0 });

card(s, 6.8, 1.32, 5.9, 4.5);
s.addShape(pres.shapes.RECTANGLE, { x: 7.1, y: 1.58, w: 0.44, h: 0.44, fill: { color: T.accent4 }, line: { color: T.accent4 }, objectName: "bug2" });
s.addText("2", { x: 7.1, y: 1.58, w: 0.44, h: 0.44, align: "center", valign: "middle", fontSize: 15, bold: true, color: C.background1, isTextBox: true, margin: 0 });
s.addText("The demo script was wrong, not the code", { x: 7.68, y: 1.56, w: 4.8, h: 0.48, fontSize: 16, bold: true, color: C.text1, isTextBox: true, margin: 0 });
s.addText("Running my own demo sequence end to end, the serve step failed. The seeded data leaves two tickets already on the rail, so cook-next correctly cooked an older order and mine was still waiting.",
  { x: 7.1, y: 2.12, w: 5.3, h: 1.0, fontSize: 12, color: T.dk2, isTextBox: true, margin: 0 });
s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x: 7.1, y: 3.14, w: 5.3, h: 1.35, rectRadius: 0.05,
  fill: { color: "1C1714" }, line: { color: "1C1714" }, objectName: "bugterm2" });
s.addText([
  { text: "cooked: Ticket 9002  order #5003\n", options: { color: "D8E2EC" } },
  { text: "cooked: Ticket 9003  order #5004\n", options: { color: "D8E2EC" } },
  { text: "cooked: Ticket 9004  order #5005\n", options: { color: T.accent3 } },
  { text: "!! the order must be READY before\n   it can be served", options: { color: "E8A09A" } },
], { x: 7.28, y: 3.3, w: 5.0, h: 1.1, fontSize: 10.5, fontFace: "Consolas", isTextBox: true, margin: 0 });
s.addText([
  { text: "Fix:  ", options: { bold: true, color: T.accent4 } },
  { text: "none in the code — the queue was right and the refusal was correct. The script now drains the rail and uses the moment to show that FIFO does not care who is watching.", options: { color: T.dk2 } },
], { x: 7.1, y: 4.62, w: 5.3, h: 1.0, fontSize: 12, isTextBox: true, margin: 0 });
s.addNotes("The second one is the better story: a failing step that turned out to be the data structure behaving correctly. Say that the lesson was to test the demonstration, not just the code.");

// ---------------------------------------------------------------- poster
s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Evidence" });
s.addText("Project poster", { placeholder: "title" });

const panels = [
  ["Abstract and goal", T.accent4], ["Architecture", "7A5C9E"], ["Performance", T.accent1],
  ["Key OOP concepts", T.accent2], ["Persistence and error handling", T.accent4], ["Testing and results", "7A5C9E"],
  ["Data structures, and why", T.accent3], ["The application running", T.accent2], ["Conclusion and lessons", T.accent3],
];
s.addShape(pres.shapes.RECTANGLE, { x: 3.65, y: 1.32, w: 6.0, h: 4.6, fill: { color: C.background1 }, line: { color: "D8CFC6", width: 1.5 }, objectName: "posterSheet" });
s.addShape(pres.shapes.RECTANGLE, { x: 3.65, y: 1.32, w: 6.0, h: 0.62, fill: { color: T.accent6 }, line: { color: T.accent6 }, objectName: "posterHead" });
s.addText("Restaurant Table, Order & Kitchen Queue Manager", { x: 3.8, y: 1.38, w: 5.7, h: 0.28, fontSize: 11, bold: true, color: C.background1, isTextBox: true, margin: 0 });
s.addText("Pranav Anil Singh  ·  CSC-6021  ·  Concordia University Chicago", { x: 3.8, y: 1.64, w: 5.7, h: 0.24, fontSize: 8, color: T.accent2, isTextBox: true, margin: 0 });
panels.forEach(([label, colour], i) => {
  const x = 3.82 + (i % 3) * 1.95;
  const y = 2.08 + Math.floor(i / 3) * 1.26;
  s.addShape(pres.shapes.ROUNDED_RECTANGLE, { x, y, w: 1.78, h: 1.1, rectRadius: 0.04,
    fill: { color: T.lt2 }, line: { color: colour, width: 1 }, objectName: "panel" + i });
  s.addText(label, { x: x + 0.08, y: y + 0.06, w: 1.62, h: 0.42, fontSize: 7.5, bold: true, color: colour, isTextBox: true, margin: 0 });
  for (let r = 0; r < 4; r++) {
    s.addShape(pres.shapes.RECTANGLE, { x: x + 0.08, y: y + 0.52 + r * 0.13, w: (r === 3 ? 1.0 : 1.62), h: 0.05,
      fill: { color: "DDD5CC" }, line: { color: "DDD5CC" }, objectName: "pl" + i + r });
  }
});
card(s, 0.6, 1.32, 2.85, 4.6, { fill: T.lt2 });
s.addText("A0 portrait, ACCA style", { x: 0.85, y: 1.55, w: 2.4, h: 0.4, fontSize: 14, bold: true, color: T.accent1, isTextBox: true, margin: 0 });
s.addText([
  { text: "Nine panels covering the abstract, OOP concepts, the four data structures, architecture, persistence, live output, timing with a chart, testing and lessons learned.\n\n", options: {} },
  { text: "Generated by a script from the same measurements the program produces, so it cannot drift away from the code.", options: { italic: true } },
], { x: 0.85, y: 2.0, w: 2.4, h: 3.6, fontSize: 11.5, color: T.dk2, isTextBox: true, margin: 0 });
card(s, 9.85, 1.32, 2.85, 4.6, { fill: T.lt2 });
s.addText("Where to find it", { x: 10.1, y: 1.55, w: 2.4, h: 0.4, fontSize: 14, bold: true, color: T.accent1, isTextBox: true, margin: 0 });
s.addText([
  { text: "docs/poster.svg\n", options: { fontFace: "Consolas", color: C.text1, bold: true } },
  { text: "in the repository, alongside the two UML diagrams and the generator scripts in tools/.\n\n", options: {} },
  { text: "github.com/Pranavxoxo/\nCSC6021-Restaurant-Manager", options: { fontFace: "Consolas", fontSize: 10, color: T.accent1 } },
], { x: 10.1, y: 2.0, w: 2.4, h: 3.6, fontSize: 11.5, color: T.dk2, isTextBox: true, margin: 0 });
s.addText("This slide is a schematic of the poster layout — the printable A0 file is docs/poster.svg in the repository.",
  { x: 0.6, y: 6.1, w: 12.1, h: 0.4, fontSize: 11, italic: true, color: T.accent5, isTextBox: true, margin: 0 });
s.addNotes("Show for about fifteen seconds. The real poster is the SVG in the repo; open it from there if the instructor wants a closer look.");

// ================================================================ SECTION 4
pres.addSection({ title: "Close" });

s = pres.addSlide({ masterName: "CONTENT", sectionTitle: "Close" });
s.addText("What building it taught me", { placeholder: "title" });

const lessons = [
  ["Money should never be a double", "Storing cents removed a whole class of error before it could happen. Binary floating point cannot represent 0.10, so a bill summed in doubles drifts a cent at a time and nobody notices until a reconciliation fails.", T.accent1],
  ["Catch order is not cosmetic", "invalid_argument derives from logic_error, so catching the base first made the derived handler unreachable. The compiler found it; I would not have.", T.accent4],
  ["Owning polymorphic pointers forces clone()", "A copy constructor that only has a base pointer cannot know which constructor to call. Virtual clone() is the answer, and the Rule of Three is what makes you confront it.", "7A5C9E"],
  ["Pick which operation to make slow", "Kitchen escalation is O(n) on purpose so the common dequeue stays O(1). A binary heap would invert that trade. There is no free structure, only a choice about where the cost goes.", T.accent2],
];
lessons.forEach(([head, body, colour], i) => {
  const x = 0.6 + (i % 2) * 6.2;
  const y = 1.4 + Math.floor(i / 2) * 2.45;
  card(s, x, y, 5.9, 2.2);
  s.addShape(pres.shapes.RECTANGLE, { x: x + 0.3, y: y + 0.3, w: 0.42, h: 0.42, fill: { color: colour }, line: { color: colour }, objectName: "lsq" + i });
  s.addText(String(i + 1), { x: x + 0.3, y: y + 0.3, w: 0.42, h: 0.42, align: "center", valign: "middle", fontSize: 15, bold: true, color: C.background1, isTextBox: true, margin: 0 });
  s.addText(head, { x: x + 0.86, y: y + 0.28, w: 4.8, h: 0.48, fontSize: 15, bold: true, color: C.text1, isTextBox: true, margin: 0 });
  s.addText(body, { x: x + 0.3, y: y + 0.88, w: 5.3, h: 1.15, fontSize: 12, color: T.dk2, isTextBox: true, margin: 0 });
});
card(s, 0.6, 6.32, 12.1, 0.72, { fill: T.lt2 });
s.addText([
  { text: "What I would improve next:  ", options: { bold: true, color: T.accent1 } },
  { text: "escape CSV fields instead of stripping commas; let the hash table shrink after a large dataset is cleared; and add a shape-aware layout check to the diagram generators so a clipped label fails the build rather than the eye.", options: { color: T.dk2 } },
], { x: 0.9, y: 6.46, w: 11.5, h: 0.5, fontSize: 12, isTextBox: true, margin: 0 });
s.addNotes("The improvement line at the bottom is required by the brief - do not skip it.");

// ---------------------------------------------------------------- closing
s = pres.addSlide({ masterName: "TITLE_DARK", sectionTitle: "Close" });
s.addText("Thank you", { placeholder: "title" });
s.addText([
  { text: "Restaurant Table, Order & Kitchen Queue Manager", options: { breakLine: true, bold: true, fontSize: 17, color: C.background1 } },
  { text: "17 classes  ·  4 templated containers  ·  5,300 lines  ·  149 tests  ·  0 leaks  ·  0 warnings", options: { breakLine: true, fontSize: 14, color: T.accent2 } },
  { text: "github.com/Pranavxoxo/CSC6021-Restaurant-Manager", options: { breakLine: true, fontSize: 14, color: "E8DCD6", fontFace: "Consolas" } },
  { text: "Pranav Anil Singh  ·  CSC-6021  ·  Dr. Victor Govindaswamy  ·  Concordia University Chicago", options: { fontSize: 12.5, color: T.accent5 } },
], { placeholder: "body" });
s.addShape(pres.shapes.RECTANGLE, { x: 0.95, y: 2.1, w: 1.5, h: 0.08, fill: { color: T.accent1 }, line: { color: T.accent1 }, objectName: "endMark" });
s.addNotes("Hand back to questions. The four most likely: why a hash table over a tree, what the worst case is, why it is not a priority queue, and show me where you need the Rule of Three.");

// ---------------------------------------------------------------- write
(async () => {
  await pres.writeFile({ fileName: "CSC6021-Restaurant-Manager.pptx" });
  const { applyTheme } = require(process.env.SKILL + "/scripts/apply_theme.js");
  await applyTheme("CSC6021-Restaurant-Manager.pptx", THEME);
  console.log("deck written and theme applied");
})();
