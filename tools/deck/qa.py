import re, sys, zipfile, posixpath
from xml.dom.minidom import parseString

DECK = sys.argv[1]
EMU_IN = 914400.0
SLIDE_W, SLIDE_H = 13.333, 7.5
problems = []

z = zipfile.ZipFile(DECK)
names = z.namelist()

for required in ("[Content_Types].xml", "ppt/presentation.xml", "ppt/_rels/presentation.xml.rels"):
    if required not in names:
        problems.append("missing required part: " + required)

def slide_no(n):
    return int(re.search(r"(\d+)", n.split("/")[-1]).group(1))

slides  = sorted([n for n in names if re.match(r"ppt/slides/slide\d+\.xml$", n)], key=slide_no)
layouts = [n for n in names if re.match(r"ppt/slideLayouts/slideLayout\d+\.xml$", n)]
charts  = [n for n in names if re.match(r"ppt/charts/chart\d+\.xml$", n)]
notes   = [n for n in names if re.match(r"ppt/notesSlides/notesSlide\d+\.xml$", n)]
print("parts: %d slides, %d layouts, %d charts, %d notes pages, %d total"
      % (len(slides), len(layouts), len(charts), len(notes), len(names)))

for n in names:
    if n.endswith(".xml") or n.endswith(".rels"):
        try:
            parseString(z.read(n))
        except Exception as e:
            problems.append("malformed XML in %s: %s" % (n, e))

for rel in [x for x in names if x.endswith(".rels")]:
    base = posixpath.dirname(posixpath.dirname(rel))
    body = z.read(rel).decode("utf-8", "ignore")
    for rid, target, mode in re.findall(r'Id="([^"]+)"[^>]*Target="([^"]+)"([^>]*)', body):
        if "External" in mode or target.startswith("http"):
            continue
        if target.startswith("/"):
            resolved = target.lstrip("/")          # absolute part name, valid OPC
        else:
            resolved = posixpath.normpath(posixpath.join(base, target))
        if resolved not in names:
            problems.append("broken relationship %s in %s -> %s" % (rid, rel, target))

pres_xml = z.read("ppt/presentation.xml").decode("utf-8", "ignore")
print("presentation child order:",
      " -> ".join(re.findall(r"<p:(sldMasterIdLst|notesMasterIdLst|sldIdLst|sldSz|notesSz)", pres_xml)))

print("\n--- slides ---")
for n in slides:
    xml = z.read(n).decode("utf-8", "ignore")
    num = slide_no(n)
    runs = re.findall(r"<a:t>([^<]*)</a:t>", xml)
    title = next((r for r in runs if r.strip()), "(no text)")
    flags = ("  [chart]" if "chart" in xml and "graphicFrame" in xml else "") + \
            ("  [table]" if "<a:tbl>" in xml else "")
    print("  %2d. %-50s runs=%-4d chars=%-5d%s" % (num, title[:50], len(runs),
          sum(len(r) for r in runs), flags))

    for m in re.finditer(r'<a:off x="(-?\d+)" y="(-?\d+)"\s*/>\s*<a:ext cx="(\d+)" cy="(\d+)"\s*/>', xml):
        x, y, cx, cy = (int(v) / EMU_IN for v in m.groups())
        if x < -0.01 or y < -0.01:
            problems.append("slide %d: shape starts off-canvas at (%.2f, %.2f)" % (num, x, y))
        if x + cx > SLIDE_W + 0.01:
            problems.append("slide %d: shape ends at x=%.2f, past the %.2f edge" % (num, x + cx, SLIDE_W))
        if y + cy > SLIDE_H + 0.01:
            problems.append("slide %d: shape ends at y=%.2f, past the %.2f edge" % (num, y + cy, SLIDE_H))

    for r in runs:
        if re.search(r"lorem|ipsum|\bTODO\b|\[insert|xxxx+", r, re.I):
            problems.append("slide %d: placeholder text left behind: %r" % (num, r[:60]))

# ---- text fit estimate (approximate: catches gross overflow, not near misses)
print("\n--- text fit estimate ---")
for n in slides:
    xml = z.read(n).decode("utf-8", "ignore")
    num = slide_no(n)
    for sp in re.findall(r"<p:sp>.*?</p:sp>", xml, re.S):
        geo = re.search(r'<a:off x="(-?\d+)" y="(-?\d+)"\s*/>\s*<a:ext cx="(\d+)" cy="(\d+)"\s*/>', sp)
        if not geo:
            continue
        w_in = int(geo.group(3)) / EMU_IN
        h_in = int(geo.group(4)) / EMU_IN
        paras = re.findall(r"<a:p>.*?</a:p>", sp, re.S)
        if not paras:
            continue
        total_lines, max_sz = 0, 0
        for para in paras:
            text = "".join(re.findall(r"<a:t>([^<]*)</a:t>", para))
            szs = [int(x) / 100.0 for x in re.findall(r'sz="(\d+)"', para)]
            sz = max(szs) if szs else 18.0
            max_sz = max(max_sz, sz)
            if not text:
                total_lines += 1
                continue
            chars_per_line = max(1, (w_in * 72.0) / (sz * 0.50))
            total_lines += max(1, -(-len(text) // int(chars_per_line)))
        need_in = total_lines * max_sz * 1.22 / 72.0
        if need_in > h_in * 1.12:
            problems.append("slide %d: text may overflow its box (needs ~%.2f\" in a %.2f\" box, %d lines at %gpt)"
                            % (num, need_in, h_in, total_lines, max_sz))

print("\n--- result ---")
if problems:
    print("%d problem(s):" % len(problems))
    for p in problems:
        print("  " + p)
    sys.exit(1)
print("no structural, relationship, geometry or placeholder problems found")
