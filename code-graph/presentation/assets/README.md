---
type: Document
title: The assets of the code graph presentation
---

# The assets of the code graph presentation

## TL;DR

The backgrounds and the cover illustration of the presentation [Code, explained by the code](../code-graph.md)
are separate files, in this folder. The slides refer to them by name: to change one, just replace the file, without
touching the slides. The screenshots of the app, instead, live with the trials, in `../../trials/assets/schermate/`.

- Two animated SVG backgrounds, a dark one for the opening and the closing and a light one for the other slides, and the animated cover illustration.
- A crop of the graph page, made on purpose for the slide «The graph, in cascade».
- The animations are **inside** each SVG; no image contains text, so they work for every language.

## The files

| File | What it shows | Size | Where it is used |
|---|---|---|---|
| `grafo-sfondo.svg` | a night sky with a network of files and symbols at the bottom and in the corners; the inferred relations flow dashed, and small lights run along the relations like queries | 1280 × 720 | opening and closing |
| `grafo-sfondo-chiaro.svg` | the same network, barely hinted at the top and bottom | 1280 × 720 | all the other slides |
| `codice-in-grafo.svg` | a source file read line by line that becomes a graph: first the nodes, then the relations coloured by type, the inferred ones dashed | 660 × 290 | cover |
| `cascata.png` | crop of `../../trials/assets/schermate/grafo-cascata.png`: `Gestisci` with its calls and the card with the description | 1215 × 640 | «The graph, in cascade» |

The colours are those of the rest of the presentation: blue for calls, green for *implements*, amber for references
to types, purple for inheritance.

## How the slides refer to them

A background is a comment on the first line of the slide:

```markdown
<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->
```

An illustration or a screenshot is an image inside the slide:

```markdown
<img src="assets/codice-in-grafo.svg" alt="A source file that becomes a graph" width="500">
<img src="../trials/assets/schermate/analisi-con-mark.png" alt="Description with Mark completed" width="340">
```

## How they were made

The SVGs are written by a Python program, `grafo.py`, which lives in `docs-internal/pitch/asset-generatori/` of the MdExplorer
development repository, next to the one for the agent city assets. It is only needed by those who want to retouch them: the
slides use the SVG files, not the program. The screenshots are the real app, captured during a trial on 13/10/2026
on the example program; those of the «Development environment» window were redone on 23/10/2026, when the
window got its two steps, today «Analyse the code» and «Describe with Mark».

[Back to the section](../../README.md)
