# Slide deck generator

Regenerates `docs/Restaurant-Manager-Presentation.pptx`.

```bash
cd tools/deck
npm install pptxgenjs
node build.js
python3 qa.py Restaurant-Manager-Presentation.pptx
```

- `theme.js` — the palette and fonts.
- `apply_theme.js` — writes that palette into the deck's theme part, which
  pptxgenjs cannot do itself, so colours live in one place.
- `build.js` — thirteen slides across four layouts and four sections. The two UML
  figures are drawn as **native PowerPoint shapes**, not images, so they stay sharp
  at any zoom and can be edited in PowerPoint.
- `qa.py` — dependency-free checks: required parts, XML well-formedness, every
  relationship target resolves, no shape outside the slide, no placeholder text left
  behind, and an approximate text-fit estimate.

The full-resolution UML diagrams and the A0 poster live in `docs/` and
`docs/diagrams/`, generated separately by `tools/make_uml.py` and
`tools/make_poster.py`.
