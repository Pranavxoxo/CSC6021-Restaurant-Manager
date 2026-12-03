import re, sys, zipfile
from xml.sax.saxutils import unescape
EMU = 914400.0
deck = sys.argv[1]
z = zipfile.ZipFile(deck)
pres = z.read("ppt/presentation.xml").decode("utf-8","ignore")
m = re.search(r'sldSz[^/]*cx="(\d+)"[^/]*cy="(\d+)"', pres)
SW, SH = int(m.group(1))/EMU, int(m.group(2))/EMU

def slideno(n): return int(re.search(r"(\d+)", n.split("/")[-1]).group(1))
slides = sorted([n for n in z.namelist() if re.match(r"ppt/slides/slide\d+\.xml$", n)], key=slideno)

total = 0
for sn in slides:
    xml = z.read(sn).decode("utf-8","ignore")
    num = slideno(sn)
    shapes = []
    for sp in re.findall(r"<p:sp>.*?</p:sp>", xml, re.S):
        g = re.search(r'<a:off x="(-?\d+)" y="(-?\d+)"\s*/>\s*<a:ext cx="(\d+)" cy="(\d+)"\s*/>', sp)
        if not g: continue
        x, y, w, h = (int(v)/EMU for v in g.groups())
        # entities must be decoded or "<<" counts as 8 characters, not 2
        runs = [unescape(t) for t in re.findall(r"<a:t>([^<]*)</a:t>", sp) if t.strip()]
        szs = [int(v)/100 for v in re.findall(r'sz="(\d+)"', sp)]
        shapes.append(dict(x=x, y=y, w=w, h=h, text=" ".join(runs),
                           sz=max(szs) if szs else 18.0))
    texts = [s for s in shapes if s["text"]]

    # text-bearing shapes that overlap each other by a meaningful area
    for i in range(len(texts)):
        for j in range(i+1, len(texts)):
            a, b = texts[i], texts[j]
            ox = min(a["x"]+a["w"], b["x"]+b["w"]) - max(a["x"], b["x"])
            oy = min(a["y"]+a["h"], b["y"]+b["h"]) - max(a["y"], b["y"])
            if ox > 0.06 and oy > 0.06:
                area = ox*oy
                smaller = min(a["w"]*a["h"], b["w"]*b["h"])
                if area > smaller * 0.22:
                    total += 1
                    print("  slide %-2d TEXT OVERLAP %.2fx%.2f in : %-34s | %-34s"
                          % (num, ox, oy, a["text"][:34], b["text"][:34]))

    # text that escapes the container panel it is supposed to sit inside.
    # Containers are the large text-free rectangles; a caption leaking past
    # one is invisible to a shape-vs-shape or shape-vs-slide check.
    panels = [sh for sh in shapes if not sh["text"] and sh["w"] > 6 and sh["h"] > 6]
    for t in texts:
        host = None
        for pn in panels:
            if (t["x"] >= pn["x"] - 0.4 and t["x"] + t["w"] <= pn["x"] + pn["w"] + 0.4
                    and t["y"] >= pn["y"] - 0.4):
                host = pn
                break
        if host is None:
            continue
        per = max(1.0, (t["w"]*72.0)/(t["sz"]*0.48))
        lines = max(1, -(-len(t["text"])//int(per)))
        bottom = t["y"] + max(t["h"], lines * t["sz"] * 1.28 / 72.0)
        if bottom > host["y"] + host["h"] - 0.08:
            total += 1
            print("  slide %-2d ESCAPES PANEL  text ends %.2f\", panel ends %.2f\" : %s"
                  % (num, bottom, host["y"] + host["h"], t["text"][:42]))

    # text whose estimated height exceeds its own box
    for s in texts:
        per = max(1.0, (s["w"]*72.0)/(s["sz"]*0.48))
        lines = max(1, -(-len(s["text"])//int(per)))
        need = lines * s["sz"] * 1.28 / 72.0
        if need > s["h"] * 1.18:
            total += 1
            print("  slide %-2d TEXT TOO TALL  needs %.2f\" in %.2f\" : %s"
                  % (num, need, s["h"], s["text"][:48]))
print("%s -> %d issue(s)" % (deck.split("/")[-1], total))
