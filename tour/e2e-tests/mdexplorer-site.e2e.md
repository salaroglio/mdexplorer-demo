---
type: Test
title: Il sito di MdExplorer
mde:
  e2e:
    baseUrl: https://www.mdexplorer.net
    siteMap: mappa-sito-mdexplorer.md
    artifacts: mdexplorer-site.e2e/
---
# Il sito di MdExplorer

## T1 — La pagina iniziale si apre
1. Apri `/`
2. ✔ Il titolo della pagina è "MdExplorer — Where people and AI agents work on the same documents"
3. ✔ Compare il testo "An IDE, but the language is yours"

## T2 — Dalla pagina iniziale al grafo del codice
1. Apri `/`
2. Premi il link "How the code graph works →"
3. ✔ L'URL contiene "/code-graph/"
4. ✔ Compare il testo "A map that does not guess"

## Artefatti

## Esiti
