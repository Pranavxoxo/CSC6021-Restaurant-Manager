# Slide deck generator

Regenerates `docs/CSC6021-Restaurant-Manager.pptx`.

```bash
cd tools/deck
npm install pptxgenjs
SKILL=<path to the pptx skill> NODE_PATH=$PWD/node_modules node build.js
python3 qa.py CSC6021-Restaurant-Manager.pptx
```

- `theme.js` — the Terracotta Service palette and fonts, applied to the deck theme
  so colours can be changed in one place.
- `build.js` — thirteen slides across four layouts and four sections. The two UML
  figures are drawn as **native PowerPoint shapes**, not images, so they stay sharp
  at any zoom and can be edited in PowerPoint.
- `qa.py` — dependency-free checks: required parts, XML well-formedness, every
  relationship target resolves, no shape outside the slide, no placeholder text left
  behind, and an approximate text-fit estimate.

The full-resolution UML diagrams and the A0 poster live in `docs/` and
`docs/diagrams/`, generated separately by `tools/make_uml.py` and
`tools/make_poster.py`.
