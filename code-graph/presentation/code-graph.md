---
type: Slide
title: Code, explained by the code
mde:
  document_type: slides
  reveal:
    theme: white
    config:
      width: 1280
      height: 720
      slideNumber: c/t
      transition: fade
      pdfSeparateFragments: false
---

<!-- .slide: data-background-color="#0a1322" data-background-image="assets/grafo-sfondo.svg" -->

<img src="assets/codice-in-grafo.svg" alt="A source file, line by line, becomes a graph of symbols and relations" width="500" style="margin:0 0 4px 0">

# Code, explained by the code <!-- .element: style="font-size:1.75em; margin-top:10px" -->

<p style="color:#cfd8e3; font-size:.8em">MdExplorer reads a program and turns it into a graph.<br><b style="color:#ffe08a">Mark queries it, and answers with the lines.</b></p>

Note:
What we will see: how MdExplorer turns a folder of code into a graph of symbols and relations, without AI, and how
the Mark agent then uses that graph to answer with facts and lines, not from memory; and how Mark writes, and corrects, what
each piece does. The case is the small help desk program of Alpina Servizi, the same as in the case study.
Eighteen slides, then the first five trials.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## The problem

<div style="display:flex; gap:26px; justify-content:center; margin-top:10px; text-align:left">

<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #f29900; border-radius:14px; padding:18px 24px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#f29900; font-weight:800; letter-spacing:.08em">A PROGRAM YOU DO NOT KNOW</div>
<div style="font-size:.66em; line-height:1.55; margin-top:8px">
the documentation is old<br>
whoever wrote it is gone<br>
«who calls this thing?» costs an afternoon
</div>
</div>

<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #1a73e8; border-radius:14px; padding:18px 24px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#1a73e8; font-weight:800; letter-spacing:.08em">AN AI THAT READS RANDOM FILES</div>
<div style="font-size:.66em; line-height:1.55; margin-top:8px">
it opens ten files, quotes three<br>
«it is probably called by…»<br>
no line to check
</div>
</div>

</div>

<div class="fragment fade-up" style="margin-top:30px; font-size:.9em">

A bigger AI is not what you need. **You need a map that does not guess.**

</div>

Note:
Two sides of the same problem: understanding a program is costly, and an AI without a map guesses. The answer is not a bigger
AI: it is giving the AI a map made by a program, which does not guess.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## The idea: two phases

<div style="display:flex; align-items:stretch; justify-content:center; gap:14px; margin-top:22px">

<div class="fragment fade-in" style="background:#fff; border-radius:16px; padding:22px 26px; box-shadow:0 8px 24px rgba(15,27,45,.12); width:270px">
<div style="font-size:.5em; color:#5f6368; font-weight:800; letter-spacing:.08em">THE PARSER</div>
<div style="font-size:1.35em; font-weight:800; color:#1a73e8; margin:6px 0">READS</div>
<div style="font-size:.6em; line-height:1.3">symbols, calls, lines.<br><b>Same code, same graph.</b></div>
</div>

<div style="font-size:1.6em; color:#8a99ad; align-self:center">→</div>

<div class="fragment fade-in" style="background:#fff; border-radius:16px; padding:22px 26px; box-shadow:0 8px 24px rgba(15,27,45,.12); width:270px">
<div style="font-size:.5em; color:#5f6368; font-weight:800; letter-spacing:.08em">THE GRAPH</div>
<div style="font-size:1.35em; font-weight:800; color:#188038; margin:6px 0">REMEMBERS</div>
<div style="font-size:.6em; line-height:1.3">graph files in Turtle in the project, on Git;<br>an index in the graph database (Fuseki)</div>
</div>

<div style="font-size:1.6em; color:#8a99ad; align-self:center">→</div>

<div class="fragment fade-in" style="background:#fff; border-radius:16px; padding:22px 26px; box-shadow:0 8px 24px rgba(15,27,45,.12); width:270px">
<div style="font-size:.5em; color:#5f6368; font-weight:800; letter-spacing:.08em">MARK</div>
<div style="font-size:1.35em; font-weight:800; color:#f29900; margin:6px 0">REASONS</div>
<div style="font-size:.6em; line-height:1.3">answers with file and line,<br>writes what each piece is for</div>
</div>

</div>

<div class="fragment fade-up" style="margin-top:34px; font-size:.9em">

**Algorithm where it is deterministic. AI where reasoning is needed.**

</div>

Note:
First phase: a parser reads the code and writes, for each file, a list of symbols and relations with the line. Same
code, same result, always. Then those facts live in text files in the project, and the graph database indexes them.
Finally Mark, the agent, queries the graph and reasons on it. The AI does not build the map: it uses it, and enriches it
where a judgement is needed, that is in saying what a piece of code is for.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## What is in the graph

<div style="display:flex; gap:20px; justify-content:center; margin-top:6px; text-align:left">

<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #1a73e8; border-radius:14px; padding:16px 20px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#1a73e8; font-weight:800; letter-spacing:.08em">NODES</div>
<div style="font-size:.58em; line-height:1.5; margin-top:8px">file · class · interface · method · constructor · property · field · parameter</div>
</div>

<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #7b61ff; border-radius:14px; padding:16px 20px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#7b61ff; font-weight:800; letter-spacing:.08em">RELATIONS</div>
<div style="font-size:.58em; line-height:1.5; margin-top:8px"><code>contains</code> · <code>inherits</code> · <code>implements</code> · <code>references</code> · <code>calls</code> · <code>instantiates</code> · <code>imports</code></div>
</div>

<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #188038; border-radius:14px; padding:16px 20px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#188038; font-weight:800; letter-spacing:.08em">CONFIDENCE</div>
<div style="font-size:.58em; line-height:1.5; margin-top:8px"><b>extracted</b> read in the code<br><b>inferred</b> deduced<br><b>ambiguous</b> several candidates</div>
</div>

</div>

<div class="fragment fade-up" style="margin-top:28px; font-size:.85em">

Every relation carries the **line** it is on. And on top, written by Mark: **what each file and each symbol is for**.

</div>

Note:
The nodes are the symbols of the language; there are seven relations; and every relation has a degree of confidence. It is the
most important part: the graph says whether it has read something or deduced it. And every relation knows which line it is on, so it can be
checked. On top of the facts, the descriptions: Mark writes those, and the graph remembers who wrote them.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## Why confidence matters

```csharp [1-2|4-5]
private readonly IMotoreRisposte _motore; // un'interfaccia
public void Gestisci(Ticket ticket)
{
    _archivio.Aggiungi(ticket);
    var proposta = _motore.Proponi(ticket); // quale motore? lo sa il costruttore
```

<div class="fragment fade-up" style="display:flex; gap:18px; justify-content:center; margin-top:16px; font-size:.6em; text-align:left">
<div style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:12px 18px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><code>Gestisci</code> <b>calls</b> <code>MotoreRisposteParoleChiave.Proponi</code> · <i>inferred</i></div>
<div style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:12px 18px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><code>Gestisci</code> <b>calls</b> <code>MotoreRisposteDiProva.Proponi</code> · <i>inferred</i></div>
</div>

<div class="fragment fade-up" style="margin-top:18px; font-size:.8em">

The graph **does not choose**: it marks two relations, both inferred.

</div>

Note:
The service calls Proponi on an interface that has two implementations. Which one really runs is decided by the constructor,
and the method does not know. The graph does not choose: it marks two relations, both inferred. When Mark answers «which engine
runs is decided by Main», it is reading exactly this. The comments in the code are in Italian, like the whole program:
«an interface», «which engine? the constructor knows».

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## Where it lives

<div style="display:flex; gap:26px; justify-content:center; margin-top:4px; text-align:left">

<div style="flex:1.3; background:#fff; border-top:8px solid #188038; border-radius:14px; padding:14px 22px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#188038; font-weight:800; letter-spacing:.08em">IN THE PROJECT, ON GIT</div>
<div style="font-size:.56em; line-height:1.6; margin-top:6px">
<code>.development.yml</code> the chosen languages<br>
<code>.mde-code/…/File.cs.ast.ttl</code> what the parser read<br>
<code>.mde-code/…/File.cs.doc.ttl</code> what Mark wrote
</div>
</div>

<div style="flex:1; background:#fff; border-top:8px solid #8a99ad; border-radius:14px; padding:14px 22px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:.55em; color:#5f6368; font-weight:800; letter-spacing:.08em">ON YOUR COMPUTER</div>
<div style="font-size:.56em; line-height:1.6; margin-top:6px">
the graph in the <b>graph database</b>: an index<br>
the report: rewritten<br>
<b>both rebuilt from the graph files</b>
</div>
</div>

</div>

<div class="fragment fade-up" style="margin-top:22px; text-align:left; background:#0f1b2d; color:#dbe6f5; border-radius:12px; padding:12px 18px; font-size:.42em; font-family:monospace; line-height:1.5; box-shadow:0 8px 24px rgba(15,27,45,.2)">
&lt;urn:mde:doc:5230…&gt; a code:Description ; code:describes &lt;urn:mde:sym:5230…&gt; ;<br>
&nbsp;&nbsp;code:summary "Calcola la quota di ticket chiusi al primo contatto…" ;<br>
&nbsp;&nbsp;code:writtenBy "mde-code-doc 5 / Claude Code (sonnet)" ; code:signatureHash "d70c…" .
</div>

Note:
The graph files are the truth and go to Git: whoever downloads the project has the graph ready without analysing again. They are in Turtle,
the standard format of RDF graphs: MdExplorer reads them, but so does any Apache Jena tool. The graph
database is an index: it can be deleted. Below, a real line: the description of TassoPrimoContatto, «computes the share of
tickets closed at the first contact», in Italian like the program, with who wrote it and the hash of the signature.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## How to turn it on

<div style="display:flex; gap:34px; align-items:center; justify-content:center">

<img src="../trials/assets/schermate/ambiente-di-sviluppo.png" alt="The Development environment window: C#, 15 files, ready" width="540" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28); border:1px solid #d6deea">

<div style="width:440px; text-align:left; font-size:.62em; line-height:1.4">

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>1 · Right-click on the folder</b><br>«Mark as development environment».
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #188038; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>2 · The window says what it found</b><br>C#, 15 files, <i>ready</i>: the compiler is already inside MdExplorer.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #f29900; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12)">
<b>3 · «Analyse the code»</b><br>In a couple of seconds the program is a graph, without AI, and Mark has the tools to read it.
</div>

</div>

</div>

Note:
One gesture. The window recognises the languages in the folder and says whether the extractor is ready. For C# it always is: it is
Roslyn, the compiler, inside MdExplorer. For other languages a grammar is downloaded, once. As soon as the analysis is
finished Mark has the graph tools; with Claude Code even in the conversation already open, with the other engines
from a new conversation.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## The languages

<div style="display:flex; flex-wrap:wrap; gap:16px; justify-content:center; margin-top:8px; text-align:left; font-size:.56em">

<div style="width:330px; background:#fff; border-top:8px solid #188038; border-radius:14px; padding:12px 18px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:1.25em; font-weight:800">C#</div>
Roslyn, the compiler: it resolves types and overloads. <b>Nothing to install.</b>
</div>

<div style="width:330px; background:#fff; border-top:8px solid #188038; border-radius:14px; padding:12px 18px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:1.25em; font-weight:800">PowerShell</div>
The official parser of the language. <b>Nothing to install.</b>
</div>

<div style="width:330px; background:#fff; border-top:8px solid #1a73e8; border-radius:14px; padding:12px 18px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:1.25em; font-weight:800">TypeScript · JavaScript</div>
tree-sitter, with the Angular metadata. One grammar, 1.5 MB.
</div>

<div style="width:330px; background:#fff; border-top:8px solid #1a73e8; border-radius:14px; padding:12px 18px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:1.25em; font-weight:800">Python</div>
tree-sitter. One grammar, 0.5 MB.
</div>

<div style="width:330px; background:#fff; border-top:8px solid #1a73e8; border-radius:14px; padding:12px 18px; box-shadow:0 8px 24px rgba(15,27,45,.12)">
<div style="font-size:1.25em; font-weight:800">Java</div>
tree-sitter, Spring recognised. One grammar, 0.5 MB.
</div>

<div style="width:330px; background:#f1f3f4; border-top:8px solid #8a99ad; border-radius:14px; padding:12px 18px">
<div style="font-size:1.25em; font-weight:800; color:#5f6368">Go · Rust</div>
<span style="color:#5f6368">coming</span>
</div>

</div>

Note:
C# and PowerShell are the best cases: there MdExplorer uses the real parser of the language, already in the package. The
other languages use tree-sitter, a syntax parser: it resolves by name, and when the name is not enough it says so
(ambiguous). The grammars come from mdexplorer.net, once per language.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## The graph, in cascade

<div style="display:flex; gap:30px; align-items:center; justify-content:center">

<img src="assets/cascata.png" alt="The graph page: ServizioAssistente open, Gestisci with its cascading calls and the card with the description" width="680" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28); border:1px solid #d6deea">

<div style="width:420px; text-align:left; font-size:.6em; line-height:1.4">

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>You start from the files</b><br>An open file shows only its entry points.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #188038; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>The + follows the calls</b><br>Into the other files too, one row under the other, like steps.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #f29900; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12)">
<b>The orange border</b><br>A method nobody calls stands out. Whatever gets in the way is hidden with a right-click.
</div>

</div>

</div>

Note:
The «Code graph» page. First the files, coloured by folder; an open file shows its entry points, and the plus
follows the calls in cascade, even across different files. One colour per relation, one stroke per confidence: solid is read,
dashed is deduced. Here ServizioAssistente: Gestisci adds to the archive and asks Proponi three times, once for
the interface and once for each implementation. The card on the right carries the description written by Mark.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## What each file is for

<div style="display:flex; gap:30px; align-items:center; justify-content:center">

<img src="../trials/assets/schermate/utilita-file.png" alt="The open file boxes, each with the sentence below that says what it is for" width="560" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28); border:1px solid #d6deea">

<div style="width:460px; text-align:left; font-size:.6em; line-height:1.4">

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #7b61ff; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>One or two sentences per file</b><br>Not the list of functions: why you would open it.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>«Purpose of the files»</b><br>Opens them all together; the arrow on the box opens one.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #188038; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12)">
<b>For Mark too</b><br>It sees them in the outline and in the overview, without opening the files.
</div>

</div>

</div>

Note:
On top of the map of the symbols you need a quick glance: what is this file for? Mark writes it once, in one
sentence, and the graph keeps it as an item of its own. You see it under each file, and Mark sees it when it asks for the structure of a
file or the overview of the program.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## The report

<div style="display:flex; gap:30px; align-items:center; justify-content:center; margin-top:4px">

<div style="flex:1; text-align:left; font-size:.68em; line-height:1.5">

A markdown document, rewritten at every analysis:

- symbols and relations, by type and by confidence
- the **most connected**: what everything depends on
- the biggest files, **with their purpose**
- what is **without a description**, what is **to review**

</div>

<div style="flex:1; display:grid; grid-template-columns:1fr 1fr; gap:12px; font-size:.55em">
<div class="fragment fade-up" style="background:#fff; border-radius:12px; padding:12px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><div style="font-size:2em; font-weight:800; color:#1a73e8">73</div>symbols in 15 files</div>
<div class="fragment fade-up" style="background:#fff; border-radius:12px; padding:12px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><div style="font-size:2em; font-weight:800; color:#7b61ff">152</div>relations, 9 inferred, 0 ambiguous</div>
<div class="fragment fade-up" style="background:#fff; border-radius:12px; padding:12px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><div style="font-size:2em; font-weight:800; color:#f29900">12</div>relations on <code>Ticket</code>, the most connected</div>
<div class="fragment fade-up" style="background:#fff; border-radius:12px; padding:12px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><div style="font-size:2em; font-weight:800; color:#188038">56 + 15</div>symbols described and files with their purpose</div>
</div>

</div>

Note:
The report is for people, or to paste into a conversation. It tells the health of the graph: how many relations are uncertain,
which symbols nobody has described yet, which descriptions are old because the signature has changed. The numbers are
those of the example program after the description with Mark.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## Mark with twenty tools

<div style="display:flex; gap:16px; justify-content:center; margin-top:4px; text-align:left">

<div style="flex:1.25; border-top:8px solid #1a73e8; background:#fff; border-radius:14px; padding:10px 16px; box-shadow:0 8px 24px rgba(15,27,45,.12); font-size:.42em; line-height:1.5">
<div style="font-size:1.1em; color:#1a73e8; font-weight:800; letter-spacing:.08em">THEY READ</div>
<code>code_find_symbol</code> «who computes the share of tickets closed at the first contact?»<br>
<code>code_describe</code> «describe <code>Conferma</code> with its parameters»<br>
<code>code_outline</code> «what is <code>CatalogoFaq.cs</code> for?»<br>
<code>code_neighbors</code> «who implements <code>IMotoreRisposte</code>?»<br>
<code>code_impact</code> «what breaks if I change <code>INotifica.Invia</code>?»<br>
<code>code_path</code> «from <code>Main</code> to <code>TassoPrimoContatto</code>?»<br>
<code>code_overview</code> «give me an overview»<br>
<code>code_inventory</code> «how far along is the description?»<br>
<code>code_roots</code> «where is the code?»
</div>

<div class="fragment fade-up" style="flex:1; border-top:8px solid #9334e6; background:#fff; border-radius:14px; padding:10px 16px; box-shadow:0 8px 24px rgba(15,27,45,.12); font-size:.42em; line-height:1.5">
<div style="font-size:1.1em; color:#9334e6; font-weight:800; letter-spacing:.08em">THEY UNDERSTAND</div>
<code>code_ontology</code> «how is the graph made, what did each parser produce?»<br>
<code>code_schema</code> «what is in this graph, which rules are active?»<br>
<code>code_query</code> «what does the code use that the graph knows only by name?»<br>
<code>code_rules</code> «which rules have you already had approved?»
</div>

<div class="fragment fade-up" style="flex:1.15; border-top:8px solid #f29900; background:#fff; border-radius:14px; padding:10px 16px; box-shadow:0 8px 24px rgba(15,27,45,.12); font-size:.42em; line-height:1.5">
<div style="font-size:1.1em; color:#f29900; font-weight:800; letter-spacing:.08em">THEY IMPROVE</div>
<code>code_set_description</code> «the description of <code>Gestisci</code> is incomplete»<br>
<code>code_rule_try</code> · <code>code_rule_propose</code> · <code>code_rule_remove</code> «link the string to the method that runs»<br>
<code>code_language_try</code> · <code>code_language_propose</code> «read this language too»<br>
<code>code_analysis_propose</code> «these files are needed in the graph»<br><br>
<span style="color:#5f6368">Mark proposes, you approve: nobody touches the facts read by the parser.</span>
</div>

</div>

Note:
Nine tools read the graph, four say how it is made and what it contains, seven improve it. Mark chooses them
by itself: in the trial, to the question «who implements, who calls» it used find and neighbors without anybody naming
them. Those that improve never change the facts read by the parser: they correct a description, or
propose a rule or a language, which enter the graph only with the user's yes. A wrong rule is withdrawn
only after the user agrees.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## Right-click: ask Mark

<div style="display:flex; gap:28px; align-items:center; justify-content:center">

<div style="display:flex; flex-direction:column; gap:14px; align-items:center">
<img src="../trials/assets/schermate/menu-simbolo.png" alt="The right-click menu on Gestisci: Ask MarkAgent, Describe with Mark again, Hide, Follow the calls, Open the source" width="330" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28); border:1px solid #d6deea">
<div class="fragment fade-up" style="width:330px; text-align:left; font-size:.52em; line-height:1.4; background:#fff; border-left:8px solid #f29900; border-radius:10px; padding:10px 14px; box-shadow:0 6px 18px rgba(15,27,45,.12)">
On a <b>file</b> too («explain the file and its relations») and on a <b>relation</b> («what does this relation mean»).
</div>
</div>

<img src="../trials/assets/schermate/mark-spiega.png" alt="Mark's window with the explanation of ServizioAssistente.Gestisci: what it is for, what it receives and returns" width="420" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28)">

<div style="width:300px; text-align:left; font-size:.56em; line-height:1.4">
<div class="fragment fade-up" style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:10px 14px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px"><b>the fact</b><br>who calls it: <code>Program.cs:25</code></div>
<div class="fragment fade-up" style="background:#fff; border-left:8px solid #188038; border-radius:10px; padding:10px 14px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px"><b>the confidence</b><br>«certain; inferred towards the two concrete classes»</div>
<div class="fragment fade-up" style="background:#fff; border-left:8px solid #d93025; border-radius:10px; padding:10px 14px; box-shadow:0 6px 18px rgba(15,27,45,.12)"><b>the limit</b><br>«it depends on <code>INotifica</code>, which I have not opened»</div>
</div>

</div>

Note:
From the graph you ask Mark without writing anything: right-click on a symbol, on a file or on a relation. The answer
arrives in Mark's window, in the same conversation as the tab. A good answer has three ingredients: the fact with
the line, to check; the confidence, because the graph tells what it read apart from what it deduced; and the limit, stated. In this answer
Mark also found a delicate point: the ticket is stored before the proposal.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## «Describe with Mark»

<div style="display:flex; gap:30px; align-items:center; justify-content:center">

<div style="width:500px; text-align:left; font-size:.6em; line-height:1.4">

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #1a73e8; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>From the leaves up</b><br>First what calls nobody, then what calls functions already described. <b>Only</b> what is missing or has changed: the second time it does nothing.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #7b61ff; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>What it writes</b><br>The symbol, the return value, each parameter; and what the file is for.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #188038; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12)">
<b>The program checks the form</b><br>A wrong line is discarded and counted; a failed request stops whatever depends on it. In our run: <b>71 items in 34 requests, 0 discarded</b>.
</div>

</div>

<img src="../trials/assets/schermate/analisi-con-mark.png" alt="The Development environment window at the end: description with Mark completed, 71 symbols in 34 requests, 0 lines discarded" width="340" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28); border:1px solid #d6deea">

</div>

Note:
The graph knows who calls whom, not what things are for. Here the AI comes in, in the right place: it is the second step of the window,
after «Analyse the code». Mark describes from the leaves up, so whoever calls a function finds it already described. The
program takes the descriptions only if they have the right form, and remembers who wrote them, with which model, for which
signature and which body. In the trial: 56 symbols and 15 files, that is 71 items, in 34 requests over 5 levels, no line
discarded. The model for describing is chosen separately: with Claude Code the default is haiku.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## Mark corrects, talking with you

<div style="display:flex; gap:30px; align-items:center; justify-content:center">

<img src="../trials/assets/schermate/mark-corregge.png" alt="Mark confirms it has added the remark to the notes of Gestisci in the graph, without touching the rest" width="420" style="margin:0; border-radius:12px; box-shadow:0 10px 30px rgba(15,27,45,.28)">

<div style="width:520px; text-align:left; font-size:.6em; line-height:1.4">

<div style="background:#f8f9fa; border-left:8px solid #8a99ad; border-radius:10px; padding:12px 16px; margin-bottom:12px; font-style:italic">
«Add to the description of <code>Gestisci</code>, as a remark, the delicate point you found. Do not touch the rest.»
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #f29900; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12); margin-bottom:12px">
<b>Mark writes, MdExplorer checks</b><br>Parameters that do not exist, old signatures: rejected, with the reason.
</div>

<div class="fragment fade-up" style="background:#fff; border-left:8px solid #188038; border-radius:10px; padding:12px 16px; box-shadow:0 6px 18px rgba(15,27,45,.12)">
<b>The <code>.doc.ttl</code> graph file is updated</b><br>and goes to Git like the rest. The next run of «Describe with Mark» does not rewrite it.
</div>

</div>

</div>

Note:
Descriptions are not carved in stone. If one is wrong or incomplete you tell Mark, who reads the code again and corrects it
with the dedicated tool. It does not write the file itself: it asks MdExplorer, which checks the form, updates the graph
file and the graph. An honest limit: the file remembers only one author, the last one who touched it.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## Searching by meaning

<div style="background:#fff; border-radius:12px; padding:12px 22px; box-shadow:0 6px 18px rgba(15,27,45,.12); font-size:.8em; display:inline-block; margin-top:6px">

«Which method computes the share of tickets closed at the first contact?»

</div>

<div class="fragment fade-up" style="text-align:left; background:#fff; border-left:8px solid #188038; border-radius:10px; padding:14px 22px; font-size:.64em; margin-top:22px; box-shadow:0 8px 24px rgba(15,27,45,.12); line-height:1.5">

<code>MetricheRisoluzione.TassoPrimoContatto()</code><br>
**Return value:** a number between 0 and 1, the tickets resolved at the first contact divided by resolved plus escalated; 0 if there is nothing yet.<br>
**Written by:** `mde-code-doc 5 / Claude Code (sonnet)` · description up to date.

</div>

<div class="fragment fade-up" style="margin-top:20px; font-size:.75em">

None of those words is in the name of the method.

</div>

Note:
After the descriptions, the full-text search of the graph indexes them, and Mark finds the right method, reports the
description and says who wrote it. Then it closes the circle with the question about the threshold: now it has the formula.

---

<!-- .slide: data-background-image="assets/grafo-sfondo-chiaro.svg" -->

## On a real program

<div style="display:flex; gap:20px; justify-content:center; margin-top:10px; font-size:.7em">
<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #1a73e8; border-radius:14px; padding:16px; box-shadow:0 8px 24px rgba(15,27,45,.12)"><div style="font-size:1.9em; font-weight:800; color:#1a73e8">3,662</div>Java files of PlantUML</div>
<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #188038; border-radius:14px; padding:16px; box-shadow:0 8px 24px rgba(15,27,45,.12)"><div style="font-size:1.9em; font-weight:800; color:#188038">202 s</div>analysis, loading and compaction</div>
<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #f29900; border-radius:14px; padding:16px; box-shadow:0 8px 24px rgba(15,27,45,.12)"><div style="font-size:1.9em; font-weight:800; color:#f29900">210,791</div>relations among 40,002 symbols</div>
<div class="fragment fade-up" style="flex:1; background:#fff; border-top:8px solid #7b61ff; border-radius:14px; padding:16px; box-shadow:0 8px 24px rgba(15,27,45,.12)"><div style="font-size:1.9em; font-weight:800; color:#7b61ff">20 s</div>an answer from Mark</div>
</div>

<div class="fragment fade-up" style="margin-top:26px; background:#fdecea; border-radius:12px; padding:12px 18px; color:#8c1d18; font-size:.62em; display:inline-block">

One third of the relations is ambiguous: deciding what is knowledge and what is noise is the next step.

</div>

Note:
Not just fifteen files. PlantUML, three thousand six hundred Java files, in a little over three minutes; the queries to the graph answer in
tens of milliseconds and Mark in twenty seconds. And an honest figure: one third of the relations is ambiguous. The next work
is there: understanding which relations count as knowledge and which are noise.

---

<!-- .slide: data-background-color="#0a1322" data-background-image="assets/grafo-sfondo.svg" -->

# Try it with your own hands

<p style="color:#cfd8e3; font-size:.75em">Five trials, half an hour: <b style="color:#ffe08a">mark, look, ask, have it described, commit.</b></p>

<div style="display:flex; gap:12px; justify-content:center; margin-top:18px; font-size:.5em">
<div style="background:rgba(255,255,255,.08); border:1px solid #5f86bf; border-radius:12px; padding:10px 14px; color:#dbe6f5"><b style="color:#8fb3e6">1</b> Mark the folder</div>
<div style="background:rgba(255,255,255,.08); border:1px solid #5f86bf; border-radius:12px; padding:10px 14px; color:#dbe6f5"><b style="color:#8fb3e6">2</b> Look at the graph</div>
<div style="background:rgba(255,255,255,.08); border:1px solid #5f86bf; border-radius:12px; padding:10px 14px; color:#dbe6f5"><b style="color:#8fb3e6">3</b> Ask Mark</div>
<div style="background:rgba(255,255,255,.08); border:1px solid #5f86bf; border-radius:12px; padding:10px 14px; color:#dbe6f5"><b style="color:#8fb3e6">4</b> Have the code described</div>
<div style="background:rgba(255,255,255,.08); border:1px solid #5f86bf; border-radius:12px; padding:10px 14px; color:#dbe6f5"><b style="color:#8fb3e6">5</b> The graph goes to Git</div>
</div>

<p style="margin-top:22px; font-size:.6em"><a href="../README.md" style="color:#ffe08a">The trials, in the demo project →</a></p>

Note:
Half an hour, on the help desk program. You need Java 21, the same as PlantUML, and an AI engine for trials 3 and 4. Everything
else is already in the project.
