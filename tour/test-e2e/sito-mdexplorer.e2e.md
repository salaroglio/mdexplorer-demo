---
type: Test
title: Il sito di MdExplorer
mde:
  e2e:
    baseUrl: https://www.mdexplorer.net
    siteMap: mappa-sito-mdexplorer.md
    artifacts: sito-mdexplorer.e2e/
---
# Il sito di MdExplorer

## T1 — La pagina iniziale si apre
1. Apri `/it/`
2. ✔ Il titolo della pagina è "MdExplorer — Dove persone e agenti AI lavorano sugli stessi documenti"
3. ✔ Compare il testo "Un IDE, ma il linguaggio è il tuo"

## T2 — Dalla pagina iniziale al grafo del codice
1. Apri `/it/`
2. Premi il link "Come funziona il grafo del codice →"
3. ✔ L'URL contiene "/it/code-graph/"
4. ✔ Compare il testo "Una mappa che non indovina"

## Artefatti

## Esiti
