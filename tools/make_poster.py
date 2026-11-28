#!/usr/bin/env python3
"""
Generates the required professional poster as SVG (A0 portrait, 2384 x 3370 px).

  docs/poster.svg

Run:  python3 tools/make_poster.py
"""

import os

OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "docs")

INK   = "#172030"
MUTED = "#50606f"
RULE  = "#c3ccd6"
ACCENT= "#1f5fa8"
FONT  = "'DejaVu Sans','Helvetica Neue',Helvetica,Arial,sans-serif"
MONO  = "'DejaVu Sans Mono',Menlo,Consolas,monospace"

W, H  = 2384, 3370
MARGIN= 90
COLS  = 3
GUTTER= 54
COLW  = (W - 2 * MARGIN - (COLS - 1) * GUTTER) // COLS

BAND = {"a": "#eef4fb", "b": "#eef7f0", "c": "#fbf2e8", "d": "#f4eef9", "e": "#fdeeee"}
EDGE = {"a": "#3f7bc0", "b": "#4e9a63", "c": "#c2862c", "d": "#8257a6", "e": "#c25252"}

# Real measurements taken from a run of menu 8 -> 1 on the finished build.
BENCH = [
    (250,  0.0020, 0.0017),
    (1000, 0.0020, 0.0035),
    (4000, 0.0022, 0.0150),
]

parts = []
SPILLS = []


def fits(label, panel_y, panel_h, content_bottom):
    slack = (panel_y + panel_h) - content_bottom
    if slack < 14:
        SPILLS.append((label, int(slack)))


def esc(t):
    return t.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def text(x, y, s, size=24, fill=MUTED, weight="400", family=FONT, anchor="start"):
    parts.append(f'<text x="{x}" y="{y}" font-family="{family}" font-size="{size}" '
                 f'font-weight="{weight}" fill="{fill}" text-anchor="{anchor}">{esc(s)}</text>')


def wrapped(x, y, s, width_chars, size=24, leading=32, fill=MUTED):
    words, line, out = s.split(), "", []
    for w in words:
        trial = (line + " " + w).strip()
        if len(trial) > width_chars:
            out.append(line); line = w
        else:
            line = trial
    if line:
        out.append(line)
    for ln in out:
        text(x, y, ln, size=size, fill=fill)
        y += leading
    return y


def panel(x, y, w, h, title, kind):
    parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="14" fill="{BAND[kind]}" '
                 f'stroke="{EDGE[kind]}" stroke-width="2"/>')
    parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="62" rx="14" fill="{EDGE[kind]}"/>')
    parts.append(f'<rect x="{x}" y="{y+40}" width="{w}" height="22" fill="{EDGE[kind]}"/>')
    text(x + 24, y + 43, title, size=30, fill="#ffffff", weight="700")
    return y + 100


def bullets(x, y, items, width_chars=52, size=23, leading=31, gap=12):
    for it in items:
        parts.append(f'<circle cx="{x + 7}" cy="{y - 8}" r="5" fill="{ACCENT}"/>')
        y = wrapped(x + 26, y, it, width_chars, size=size, leading=leading)
        y += gap
    return y


def mono_block(x, y, w, lines, size=19, leading=25):
    h = len(lines) * leading + 28
    parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="8" fill="#10151d"/>')
    ty = y + 30
    for ln in lines:
        parts.append(f'<text x="{x + 18}" y="{ty}" font-family="{MONO}" font-size="{size}" '
                     f'fill="#d8e2ec">{esc(ln)}</text>')
        ty += leading
    return y + h + 20


def chart(x, y, w, h):
    """Grouped bars: hash lookup vs linear scan at three dataset sizes."""
    parts.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="10" fill="#ffffff" '
                 f'stroke="{RULE}" stroke-width="1.5"/>')
    pad_l, pad_b, pad_t = 110, 78, 96
    plot_w = w - pad_l - 40
    plot_h = h - pad_b - pad_t
    base_y = y + pad_t + plot_h
    peak = max(max(a, b) for _, a, b in BENCH)

    # horizontal gridlines
    for i in range(5):
        gy = base_y - plot_h * i / 4.0
        parts.append(f'<line x1="{x+pad_l}" y1="{gy}" x2="{x+pad_l+plot_w}" y2="{gy}" '
                     f'stroke="{RULE}" stroke-width="1" stroke-dasharray="4 5"/>')
        text(x + pad_l - 16, gy + 7, f"{peak*i/4.0:.3f}", size=18, anchor="end")
    text(x + 24, y + pad_t - 14, "elapsed (ms)", size=18, fill=MUTED)

    group_w = plot_w / len(BENCH)
    bar_w = group_w * 0.26
    for i, (n, lookup, scan) in enumerate(BENCH):
        gx = x + pad_l + group_w * i + group_w / 2
        for j, (val, colour, label) in enumerate(
                ((lookup, "#3f7bc0", "hash"), (scan, "#c25252", "scan"))):
            bh = (val / peak) * plot_h
            bx = gx - bar_w * 1.1 + j * bar_w * 1.2
            parts.append(f'<rect x="{bx}" y="{base_y - bh}" width="{bar_w}" height="{bh}" '
                         f'rx="4" fill="{colour}"/>')
            text(bx + bar_w / 2, base_y - bh - 12, f"{val:.4f}", size=17,
                 fill=MUTED, anchor="middle")
        text(gx, base_y + 34, f"n = {n}", size=21, fill=INK, anchor="middle", weight="600")

    parts.append(f'<line x1="{x+pad_l}" y1="{base_y}" x2="{x+pad_l+plot_w}" y2="{base_y}" '
                 f'stroke="{INK}" stroke-width="2"/>')
    # legend, stacked so it cannot run past the panel edge
    lx, ly = x + 28, y + 30
    for colour, label in (("#3f7bc0", "HashMap lookup x1000  -  O(1) average"),
                          ("#c25252", "Linear scan by status  -  O(n)")):
        parts.append(f'<rect x="{lx}" y="{ly-14}" width="18" height="18" rx="3" fill="{colour}"/>')
        text(lx + 28, ly + 1, label, size=19, fill=MUTED)
        ly += 26
    return y + h + 24


def build():
    # ---------------------------------------------------------------- header
    parts.append(f'<rect width="{W}" height="{H}" fill="#ffffff"/>')
    parts.append(f'<rect x="0" y="0" width="{W}" height="300" fill="{INK}"/>')
    text(MARGIN, 118, "Restaurant Table, Order & Kitchen Queue Manager",
         size=76, fill="#ffffff", weight="700")
    text(MARGIN, 176, "A menu-driven C++ application built on four hand-written templated data structures",
         size=32, fill="#9fb3c8")
    text(MARGIN, 248, "Pranav Anil Singh", size=34, fill="#ffffff", weight="700")
    text(MARGIN + 380, 248, "CSC-6021 Data Structures and Algorithms II   |   Instructor: Dr. Victor Govindaswamy",
         size=28, fill="#9fb3c8")
    text(W - MARGIN, 248, "Concordia University Chicago", size=28, fill="#9fb3c8", anchor="end")

    x1 = MARGIN
    x2 = MARGIN + COLW + GUTTER
    x3 = MARGIN + 2 * (COLW + GUTTER)
    top = 360

    # ---------------------------------------------------------------- col 1
    y = top
    h = 582
    iy = panel(x1, y, COLW, h, "ABSTRACT AND GOAL", "a")
    iy = wrapped(x1 + 26, iy,
        "A restaurant floor is three queues of different shapes at once: parties waiting for a "
        "table, tickets waiting on the kitchen rail, and orders waiting to be paid. This "
        "application models all three in one menu-driven C++ program.", 54, size=23, leading=31)
    iy += 14
    iy = wrapped(x1 + 26, iy,
        "The goal was not to use a library, but to build the containers underneath it. Every "
        "structure holding domain data - the kitchen queue, the undo stack, the order index and "
        "the line-item list - is implemented from scratch and templated. No STL container holds "
        "a single domain object.", 54, size=23, leading=31)
    iy += 14
    fits("ABSTRACT", y, h, wrapped(x1 + 26, iy,
        "All demonstration data is synthetic. No real personal, financial or payment information "
        "exists anywhere in the project.", 54, size=23, leading=31))
    y += h + 34

    h = 752
    iy = panel(x1, y, COLW, h, "KEY OOP CONCEPTS", "b")
    iy = bullets(x1 + 26, iy, [
        "Encapsulation - every data member is private; validating setters mean an invariant cannot be broken from outside.",
        "Inheritance and runtime polymorphism - MenuItem to FoodItem / BeverageItem / SpecialItem, Order to DineInOrder / TakeoutOrder. One call, different behaviour.",
        "Composition - Restaurant owns tables, orders, menu items, tickets and payments; destroying it destroys all of them.",
        "Rule of Three - the four containers own heap memory, so each implements destructor, copy constructor and copy assignment.",
        "Operator overloading - <<, ==, <, +, +=, -, * and subscript, each where it reads naturally.",
        "Templates and cascading templates - HashMap<int, Stack<string>> compiles and is exercised by the tests.",
    ], width_chars=52)
    fits("KEY OOP", y, h, iy)
    y += h + 34

    h = 700
    iy = panel(x1, y, COLW, h, "DATA STRUCTURES, AND WHY", "c")
    rows = [
        ("Queue<T>", "Kitchen rail", "Tickets cook in arrival order. Linked, so it can never report a false overflow. O(1) both ends."),
        ("Stack<T>", "Undo history", "Only the newest action can be safely reversed - an older one may have been built on top. LIFO by definition."),
        ("HashMap<K,V>", "Order lookup", "Orders are fetched by id constantly. Separate chaining, because deletion unlinks a node with no tombstones."),
        ("ArrayList<T>", "Lines, reports", "Contiguous and indexable, with a stable merge sort at O(n log n) for the ranked report."),
    ]
    for name, use, why in rows:
        text(x1 + 26, iy, name, size=26, fill=INK, weight="700", family=MONO)
        text(x1 + 300, iy, use, size=23, fill=ACCENT, weight="600")
        iy = wrapped(x1 + 26, iy + 32, why, 54, size=22, leading=29)
        iy += 20
    iy = wrapped(x1 + 26, iy,
        "All four verified leak-free with leaks --atExit.", 54, size=22, leading=29)

    # ---------------------------------------------------------------- col 2
    y = top
    h = 782
    iy = panel(x2, y, COLW, h, "ARCHITECTURE", "d")
    layers = [
        ("PRESENTATION", "main.cpp - 4 lines of wiring\nMenuSystem - 10 submenus, all prompts", "#3f7bc0"),
        ("CONTROL", "Restaurant - composition root,\nthe only owner of domain objects", "#4e9a63"),
        ("DOMAIN", "MenuItem(+3) Order(+2) Table\nKitchenTicket Payment Money OrderLine", "#c2862c"),
        ("DATA STRUCTURES", "Queue  Stack  HashMap  ArrayList\nall templated, all Rule of Three", "#8257a6"),
        ("PERSISTENCE / PERF", "Persistence - CSV save, load, backup\nBenchmark - std::chrono measurements", "#c25252"),
    ]
    ly = iy
    for label, body, colour in layers:
        parts.append(f'<rect x="{x2+26}" y="{ly}" width="{COLW-52}" height="86" rx="9" '
                     f'fill="#ffffff" stroke="{colour}" stroke-width="2.5"/>')
        text(x2 + 44, ly + 32, label, size=22, fill=colour, weight="700")
        for k, ln in enumerate(body.split("\n")):
            text(x2 + 44, ly + 58 + k * 24, ln, size=20, fill=MUTED)
        if label != "PERSISTENCE / PERF":
            parts.append(f'<path d="M {x2+COLW/2} {ly+86} L {x2+COLW/2} {ly+102}" '
                         f'stroke="{MUTED}" stroke-width="2"/>')
            parts.append(f'<path d="M {x2+COLW/2-7} {ly+96} L {x2+COLW/2} {ly+104} '
                         f'L {x2+COLW/2+7} {ly+96}" fill="none" stroke="{MUTED}" stroke-width="2"/>')
        ly += 106
    fits("ARCHITECTURE", y, h, wrapped(x2 + 26, ly + 8,
        "Each layer depends only on the one beneath it. Restaurant never prints; MenuSystem never "
        "computes a total.", 54, size=21, leading=27))
    y += h + 34

    h = 796
    iy = panel(x2, y, COLW, h, "PERSISTENCE AND ERROR HANDLING", "a")
    iy = bullets(x2 + 26, iy, [
        "Five CSV files: meta, menu, tables, orders, payments. The format is documented in the README.",
        "Money is stored as an integer number of CENTS. A double cannot represent 0.10 exactly, so a bill summed in doubles drifts; cents reload to the exact same total.",
        "Lines are added to an order BEFORE its status is applied, because a PAID order rejects new items - the same guard that protects it at runtime.",
        "A failed load CLEARS the restaurant rather than leaving half a file in memory, and names the file and line that failed.",
        "Every prompt reads a whole line and parses it, so a stray letter cannot leave the stream in a failed state and spin the menu forever.",
    ], width_chars=52)
    fits("PERSISTENCE", y, h, mono_block(x2 + 26, iy + 4, COLW - 52, [
        "!! menu.csv line 1 id: 'NOT_A_NUMBER'",
        "   is not a whole number",
        "-> starting empty so nothing is",
        "   overwritten by accident",
    ]))
    y += h + 34

    h = 500
    iy = panel(x2, y, COLW, h, "THE APPLICATION RUNNING", "b")
    mono_block(x2 + 26, iy, COLW - 52, [
        "Order #5002  DINE-IN  table 12  party of 8",
        "  server Andre  [PAID] (auto-gratuity applies)",
        "   8 x Chef Tasting Plate   $18.00   $144.00",
        "  Subtotal                           $144.00",
        "  Tax                                 $14.76",
        "  Gratuity                            $25.92",
        "  TOTAL                              $184.68",
        "",
        "KITCHEN RAIL (2 waiting, FIFO)",
        "  Ticket 9002  order #5003  P3  10m  [waiting]",
        "  Ticket 9003  order #5004  P3   6m  [waiting]",
        "",
        "ORDER HASH TABLE",
        "  buckets 101   collisions 0",
        "  longest chain 1   load factor 0.040",
    ])

    # ---------------------------------------------------------------- col 3
    y = top
    h = 830
    iy = panel(x3, y, COLW, h, "PERFORMANCE", "e")
    iy = chart(x3 + 26, iy, COLW - 52, 440)
    iy = wrapped(x3 + 26, iy,
        "The dataset grows 16 times across these three runs. The hash lookup stays flat at about "
        "0.002 ms; the linear scan grows roughly 9 times.", 54, size=22, leading=29)
    iy += 10
    wrapped(x3 + 26, iy,
        "A measurement is evidence, not proof. A fast lookup does not demonstrate O(1) - it is "
        "consistent with it. What supports the claim is the SHAPE of the two curves as n grows, "
        "which is why the suite runs at several sizes rather than one.",
        54, size=22, leading=29, fill=INK)
    y += h + 34

    h = 470
    iy = panel(x3, y, COLW, h, "TESTING AND RESULTS", "d")
    suites = [("ds_smoke", 23, "containers, deep copy, rehash"),
              ("domain_smoke", 22, "polymorphism, clone, operators"),
              ("workflow_smoke", 34, "service flow, invariants"),
              ("restaurant_smoke", 45, "ownership, undo, reports"),
              ("persistence_smoke", 25, "round trip, corrupt files")]
    text(x3 + 26, iy, "SUITE", size=20, fill=INK, weight="700")
    text(x3 + 350, iy, "CHECKS", size=20, fill=INK, weight="700")
    text(x3 + 460, iy, "COVERS", size=20, fill=INK, weight="700")
    iy += 14
    parts.append(f'<line x1="{x3+26}" y1="{iy}" x2="{x3+COLW-26}" y2="{iy}" stroke="{RULE}" stroke-width="1.5"/>')
    iy += 32
    for name, n, covers in suites:
        text(x3 + 26, iy, name, size=21, fill=MUTED, family=MONO)
        text(x3 + 350, iy, str(n), size=21, fill=INK, weight="700")
        text(x3 + 460, iy, covers, size=20, fill=MUTED)
        iy += 34
    iy += 10
    for line in ["149 checks passing", "0 bytes leaked (leaks --atExit)",
                 "0 warnings under -Wall -Wextra"]:
        text(x3 + 26, iy, line, size=24, fill=EDGE["b"], weight="700")
        iy += 34
    y += h + 34

    h = 560
    iy = panel(x3, y, COLW, h, "CONCLUSION AND LESSONS", "c")
    iy = bullets(x3 + 26, iy, [
        "Storing money as a double would have been the quietest bug in the project. Integer cents removed a whole class of error before it happened.",
        "Catch order matters: invalid_argument derives from logic_error, so catching the base first made the derived handler unreachable. The compiler found it.",
        "Owning polymorphic pointers forces a virtual clone(). Copying a Restaurant cannot work without it, because the copier does not know the concrete types.",
        "Escalation on the kitchen rail is O(n) on purpose, so the common dequeue stays O(1). A heap would invert that trade.",
    ], width_chars=52)
    y += h + 34

    h = 470
    iy = panel(x3, y, COLW, h, "FUTURE DIRECTIONS AND LINKS", "a")
    iy = wrapped(x3 + 26, iy,
        "PROPOSED, NOT IMPLEMENTED: a balanced tree index for range queries over order times; "
        "a binary heap if true priority dispatch were needed; demand forecasting from the stored "
        "sales history. None of these exist in the submitted code.",
        54, size=22, leading=29, fill=INK)
    iy += 20
    text(x3 + 26, iy, "GitHub", size=24, fill=INK, weight="700"); iy += 32
    text(x3 + 26, iy, "github.com/Pranavxoxo/CSC6021-Restaurant-Manager", size=21, fill=ACCENT, family=MONO); iy += 42
    text(x3 + 26, iy, "YouTube demo", size=24, fill=INK, weight="700"); iy += 32
    text(x3 + 26, iy, "(link to be added)", size=21, fill=MUTED, family=MONO)

    parts.append(f'<line x1="{MARGIN}" y1="{H-70}" x2="{W-MARGIN}" y2="{H-70}" stroke="{RULE}" stroke-width="1.5"/>')
    text(MARGIN, H - 34, "CSC-6021 Individual OOP Portfolio Project   |   C++17, no STL containers for domain data   |   "
                         "17 classes, 4 templated ADTs, ~5,600 lines", size=22, fill=MUTED)

    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" '
            f'height="{H}" font-family="{FONT}">' + "\n".join(parts) + "</svg>")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "poster.svg"), "w", encoding="utf-8") as f:
        f.write(build())
    print("wrote docs/poster.svg  (A0 portrait, 2384 x 3370)")
    if SPILLS:
        print("panels with content too close to or past their border:")
        for label, slack in SPILLS:
            print("  %-14s slack %dpx" % (label, slack))
    else:
        print("every measured panel contains its content")
