# Handover — CPP Revision Guide (TD Section, post-TD2)

## Project overview
A single self-contained HTML revision guide for a 2nd-year C++ OOP course.  
File: `CPP_Revision_Guide.html` — delivered to the user as a download each session.

---

## What's already built

### Chapters
11 chapter pages (`page-ch0` → `page-ch9`), each with a résumé, exercises, and QCMs. Sidebar lists them under **Chapitres**.

### TD section
Sidebar has a **Travaux Dirigés** `nav-section` block below Chapitres. TD1 and TD2 are built:
```html
<div class="nav-section">
  <span class="nav-section-label">Travaux Dirigés</span>
  <button class="nav-btn" onclick="showPage('td1',this)">
    <span class="nav-dot"></span> TD 1 — Intro POO &amp; C++
  </button>
  <button class="nav-btn" onclick="showPage('td2',this)">
    <span class="nav-dot"></span> TD 2 — Encapsulation
  </button>
  <!-- add future TDs here, same pattern -->
</div>
```

### TD1 — fully built (`page-td1`)
All 7 exercises implemented.

| Exercise | Type | Answer element ID | Correction div ID |
|---|---|---|---|
| Ex 1 — Réécriture C++ I/O | `textarea` (code) | `td1-ex1-ans` | `td1-ex1-corr` |
| Ex 2 Q1–Q4 — Blue Sky conceptuel | `input[text]` × 4 | `td1-ex2-q1` … `td1-ex2-q4` | `td1-ex2-q1-corr` … `td1-ex2-q4-corr` |
| Ex 2 Q5 — struct → classe Vol | `textarea` (code) | `td1-ex2-q5` | `td1-ex2-q5-corr` |
| Ex 3 — Classe Etudiant | `textarea` (code) | `td1-ex3-ans` | `td1-ex3-corr` |
| Ex 4 — Classe Article + main | `textarea` (code) | `td1-ex4-ans` | `td1-ex4-corr` |
| Ex 5 — Surcharge (output trace) | `textarea` (texte) | `td1-ex5-ans` | `td1-ex5-corr` |
| Ex 6 — Argument par défaut (output trace) | `textarea` (texte) | `td1-ex6-ans` | `td1-ex6-corr` |
| Ex 7a — Les références (output trace) | `textarea` (texte) | `td1-ex7a-ans` | `td1-ex7a-corr` |
| Ex 7b — La Classe String (output trace) | `textarea` (texte) | `td1-ex7b-ans` | `td1-ex7b-corr` |

### TD2 — fully built (`page-td2`)
3 exercises, all restyled to match TD1.

| Exercise | Type | Answer element ID | Correction div ID |
|---|---|---|---|
| Ex 1 Q1 — Sortie du programme | `input[text]` | `td2-ex1-q1` | `td2-ex1-q1-corr` |
| Ex 1 Q2 — Solde changé ? | `input[text]` | `td2-ex1-q2` | `td2-ex1-q2-corr` |
| Ex 1 Q3 — Solution encapsulation | `input[text]` | `td2-ex1-q3` | `td2-ex1-q3-corr` |
| Ex 2 P1 — Classe Compte + main | `textarea` (code) | `td2-ex2-p1` | `td2-ex2-p1-corr` |
| Ex 2 P2 — Classe Banque | `textarea` (code) | `td2-ex2-p2` | `td2-ex2-p2-corr` |
| Ex 3 Q1 — Classe Abonne complète | `textarea` (code) | `td2-ex3-q1` | `td2-ex3-q1-corr` |
| Ex 3 Q2 — main de test Abonne | `textarea` (code) | `td2-ex3-q2` | `td2-ex3-q2-corr` |
| Ex 3 Q3 — Classe Operateur | `textarea` (code) | `td2-ex3-q3` | `td2-ex3-q3-corr` |

---

## Architecture & conventions

### Navigation
```js
showPage('td1', btn)   // reveals #page-td1, hides all other .page divs
```
The page `div` id is always `page-td{N}` (e.g. `page-td3`).  
The `onclick` on the nav button uses the id **without** the `page-` prefix: `showPage('td3', this)`.

### Reveal system
Every "Soumettre" button calls:
```js
revealTD('td2-ex1-q1-corr')   // unhides the correction div with that id
```
`revealTD` is defined in the `<script>` block at the bottom and simply sets `display: block`. Corrections are hidden by default via `.td-correction { display: none; }` in the CSS.

### Page structure — CANONICAL PATTERN (match TD1 exactly)
```html
<div id="page-tdN" class="page">
  <div class="page-header">
    <span class="page-badge">TD N</span>
    <h2 class="page-title">Titre court</h2>
  </div>
  <p class="chapter-intro">
    Texte d'introduction au TD…
  </p>

  <!-- ── Ex M ── -->
  <div class="section-label">Exercice M — Titre de l'exercice</div>
  <div class="ex-card">
    <div class="ex-header">
      <span class="ex-type">Code — Classe complète</span>   <!-- ou : Analyse de code / Questions courtes / Trace de sortie -->
      <span class="ex-num">Ex M · Sous-titre</span>
    </div>
    <div class="ex-question">
      Énoncé en prose...
    </div>
    <!-- then inputs / textareas / short-ans-label blocks (see below) -->
  </div>

</div><!-- /page-tdN -->
```

**Do NOT use** `td-ex-block`, `td-ex-header`, `td-ex-statement`, `page-intro` — those are stale classes from an earlier (wrong) version of TD2 and have been removed.

### Exercise types & HTML patterns

**Code textarea + submit (inside an `ex-card`):**
```html
<textarea class="td-textarea" id="tdN-exM-ans" placeholder="// Votre code C++ ici…"></textarea>
<button class="td-submit" onclick="revealTD('tdN-exM-corr')">Soumettre</button>
<div class="td-correction" id="tdN-exM-corr">
  <span class="corr-label">✓ Correction</span>
  <div class="code-block">
    <span class="c-cmt">// code ici avec spans de couleur</span>
  </div>
  <p style="margin-top:10px;color:var(--text2);font-size:13px;">Explication…</p>
</div>
```

**Short answer (text input) + submit — grouped inside a `div` with `short-ans-label`:**
```html
<div style="margin-top:18px;">
  <div class="short-ans-label">Question K — Intitulé de la question</div>
  <input type="text" class="td-input" id="tdN-exM-qK" placeholder="Votre réponse…">
  <button class="td-submit" onclick="revealTD('tdN-exM-qK-corr')">Soumettre</button>
  <div class="td-correction" id="tdN-exM-qK-corr">
    <span class="corr-label">✓ Correction</span>
    <p>Réponse attendue...</p>
  </div>
</div>
```

**Output trace (textarea) — same as code textarea:**
Placeholder: `Écrivez la sortie console attendue…`  
Correction: exact output in a `.code-block` + brief explanation in a `<p>`.

**Multi-part exercise (e.g. Partie 1 / Partie 2):**  
Use separate `ex-card` divs, each with its own `ex-header` (`Ex N · Partie 1`, `Ex N · Partie 2`).

### Syntax highlighting spans
Use only these inside `.code-block`:
| Class | Colour | Use for |
|---|---|---|
| `.c-kw` | accent (blue) | keywords: `int`, `class`, `return`, `void`, `for`… |
| `.c-type` | purple | types: `string`, `float`, `bool`, `Etudiant`… |
| `.c-str` | green | string/char literals: `"hello"`, `'*'` |
| `.c-cmt` | muted | comments: `// …` |
| `.c-num` | orange/yellow | numeric literals: `0`, `10`, `3.14` |

Plain text inside `.code-block` renders in `var(--text2)` automatically.

### CSS variables (do not add new ones)
`--bg`, `--bg2`, `--bg3`, `--bg4`, `--border`, `--border2`, `--text`, `--text2`, `--text3`, `--accent`, `--purple`, `--green`, `--green-dim`, `--mono`

---

## What to do for each new TD

1. **User supplies the PDF** for TD N.
2. **Read the PDF carefully** — extract every exercise statement word-for-word in French.
3. **Add a nav button** in the sidebar `Travaux Dirigés` block:
   ```html
   <button class="nav-btn" onclick="showPage('tdN',this)">
     <span class="nav-dot"></span> TD N — Titre court
   </button>
   ```
4. **Add the page div** just before `</main>` using the **canonical pattern** above (with `page-header` + `chapter-intro`, not `h1.page-title` + `span.page-badge` floating separately).
5. **Build one exercise at a time** — confirm with the user before moving to the next if anything is ambiguous.
6. **ID convention:** `tdN-exM-ans`, `tdN-exM-corr`, `tdN-exM-qK`, `tdN-exM-qK-corr`.
7. **Only use C++ syntax already covered in Ch.0–Ch.9.** If an exercise introduces new syntax (templates, exceptions, STL containers beyond `string`…), ask the user before proceeding.
8. **Ask the user before starting TD N+1** — they supply each TD one at a time.

---

## Known issues resolved
- `revealTD` was undefined → fixed (added to `<script>` block).
- Ch.9 was outside `<main>` due to a stray `</div>` → fixed in a prior session.
- Horizontal scrollbars on `.code-block` and `.td-textarea` → hidden via `scrollbar-width: none` + `::-webkit-scrollbar { display: none }`.
- TD2 was built with wrong classes (`td-ex-block`, `td-ex-header`, `td-ex-statement`, `h1.page-title`) → restyled in session 3 to match TD1 exactly.

---

## Style notes
- Interface is entirely in **French**.
- Dark theme throughout — no light-mode styles needed.
- Keep all corrections clean and readable: full code in `.code-block`, prose explanations in `<p>` tags inside `.td-correction`.
- No diff views, no side-by-side — correction always reveals below the submit button.
- `corr-label` uses `✓` (not `✔`) — match TD1.
