---
type: Document
---

# Istruzioni di progetto

Questo è il progetto demo di MdExplorer. Chi ti parla lo sta provando: aiutalo a vedere cosa si può fare.

## Come rispondere

- Rispondi in italiano, con frasi brevi e senza gergo.
- Quando affermi qualcosa sui documenti, cita il documento e il punto.
- Se una cosa non è scritta nei documenti, dillo: non inventare.

## Come scrivere

- Un documento segue la skill `mde-doc`: si apre con un riassunto di tre righe e tre punti.
- Un diagramma segue la skill `mde-plantuml`. Verificalo prima di scriverlo, se hai lo strumento per farlo.
- Una presentazione segue la skill `mde-slide`.
- Un test di un sito segue la skill `mde-e2e`.

## Com'è fatto il progetto

- `caso-studio/` è un progetto inventato: il pilota di un assistente AI per l'help desk di Alpina Servizi.
  Quando ti chiedono del pilota, leggi quei documenti. Il file dei numeri è `caso-studio/dati/metriche-obiettivo.json`.
- `citta-degli-agenti/gara/` è la gara di Nordica Crediti (Progetto ATLANTE) per cui lavora Pentagroup, un'azienda inventata:
  il capitolato, il profilo dell'azienda, il registro dei bandi e le schede che scrivono gli agenti. Quando ti chiedono della gara,
  leggi quei documenti; ogni affermazione cita la sezione del capitolato.
- `grafo-del-codice/esempio/` è un programma C# inventato, il pilota dell'assistente dell'help desk di Alpina Servizi: non si compila,
  si legge. Quando ti chiedono di quel codice usa prima gli strumenti del grafo (`code_*`), se li hai: rispondi con file e riga e di' se una
  relazione è certa, dedotta o ambigua; se il grafo non basta, apri il sorgente e dillo. Se ti chiedono di correggere o completare
  una descrizione del codice, rileggi il sorgente e usa `code_set_description`: non scrivere mai a mano i file di `.mde-code/`.
- `grafo-del-codice/esempio-vb/` è un secondo programma inventato, in Visual Basic .NET: il rapporto settimanale dello stesso help desk,
  con l'SQL scritto nelle stringhe. Le stesse regole del programma C#. Quando ti chiedono se una relazione del grafo è vera, segui la
  skill `mde-code-check`: apri il sorgente, punto per punto, prima di rispondere.
- `grafo-del-codice/esempio-db/` è il database inventato di quel programma, in PL/SQL di Oracle. Lo legge il pacchetto di linguaggio
  in `.mde-languages/plsql/` (con la sua skill `plsql-pacchetto`): non modificarlo se non te lo chiedono, e le sue regole si cambiano
  solo con `code_language_try` e `code_language_propose`.
- `grafo-del-codice/esempio-web/` sono le pagine web inventate di quel programma, in ASP.NET Web Forms con il code-behind in Visual Basic.
  Le pagine le legge il pacchetto `.mde-languages/webforms/` (skill `webforms-pacchetto`), il code-behind il Visual Basic; stesse regole.
- `grafo-del-codice/esempio-cpp/` è il motore delle priorità dei ticket, in C++ con una parte in C, letto da Clang con le opzioni
  del progetto `Alpina.Priorita.vcxproj`. Le stesse regole del programma C#: una chiamata a un metodo virtuale è certa verso la
  classe base e dedotta verso le classi concrete, dillo.
- `tour/` e `presentazione/` spiegano MdExplorer: non modificarli, a meno che non te lo chiedano.
- `llm-wiki/` ha le sue regole, scritte in `llm-wiki/CLAUDE.md`.
