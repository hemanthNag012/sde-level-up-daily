// Builds the static site in ./dist from the files in ./content and ./solutions.
// No server, no database, no secrets: GitHub is the CMS and Pages serves the output.
import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";
import matter from "gray-matter";
import { Marked, Renderer } from "marked";
import hljs from "highlight.js";

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), "..");
const OUT = path.join(ROOT, "dist");
const read = (p) => fs.readFileSync(path.join(ROOT, p), "utf8");

const plan = JSON.parse(read("content/plan.json"));

// ---------- helpers ----------
const esc = (s = "") =>
  String(s).replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));

const pad = (n) => String(n).padStart(2, "0");

function fail(msg) {
  console.error(`\nBuild failed: ${msg}\n`);
  process.exit(1);
}

// Only http(s) links and relative links are allowed in content.
function safeHref(href = "") {
  const h = href.trim();
  if (/^(https?:)?\/\//i.test(h) || /^[#./a-z0-9_-]/i.test(h)) {
    if (/^\s*(javascript|data|vbscript):/i.test(h)) return null;
    return h;
  }
  return null;
}

function highlight(code, lang) {
  const language = hljs.getLanguage(lang) ? lang : "plaintext";
  const html = hljs.highlight(code.replace(/\n$/, ""), { language }).value;
  // One <span class="ln"> per line so CSS can draw line numbers.
  // hljs can leave spans open across lines, so close and reopen them per line.
  const lines = [];
  let open = [];
  for (const raw of html.split("\n")) {
    const prefix = open.join("");
    const tags = raw.match(/<span[^>]*>|<\/span>/g) || [];
    for (const t of tags) t.startsWith("</") ? open.pop() : open.push(t);
    lines.push(`<span class="ln">${prefix}${raw}${"</span>".repeat(open.length)}</span>`);
  }
  return lines.join("");
}

function makeMarked() {
  const marked = new Marked({ gfm: true });
  marked.use({
    renderer: {
      // Raw HTML in Markdown is shown as text, never run. Keeps the site safe
      // even if a note is pasted from somewhere untrusted.
      html({ text }) {
        return esc(text);
      },
      code({ text, lang }) {
        const l = (lang || "").trim().toLowerCase();
        if (l === "mermaid") return `<figure class="diagram"><pre class="mermaid">${esc(text)}</pre></figure>\n`;
        const label = l === "cpp" || l === "c++" ? "C++" : l || "text";
        return `<figure class="code"><figcaption>${esc(label)}</figcaption><pre><code class="hljs">${highlight(text, l === "c++" ? "cpp" : l)}</code></pre></figure>\n`;
      },
      link({ href, title, tokens }) {
        const text = this.parser.parseInline(tokens);
        const h = safeHref(href);
        if (!h) return text;
        const ext = /^https?:/i.test(h);
        const t = title ? ` title="${esc(title)}"` : "";
        return `<a href="${esc(h)}"${t}${ext ? ' rel="noopener noreferrer" target="_blank"' : ""}>${text}</a>`;
      },
      image({ href, text }) {
        const h = safeHref(href);
        return h ? `<img src="${esc(h)}" alt="${esc(text)}" loading="lazy">` : esc(text);
      },
      table(token) {
        // Wrap tables so wide ones scroll on phones.
        return `<div class="table-wrap">${Renderer.prototype.table.call(this, token)}</div>`;
      },
    },
  });
  return marked;
}
const md = makeMarked();

// `@solution` on its own line pulls in the .cpp file named in front matter,
// so the page always shows the exact code that the tests compiled.
function renderBody(body, data, file) {
  const withCode = body.replace(/^@solution\s*$/m, () => {
    if (!data.solution) fail(`${file} uses @solution but has no "solution:" in front matter`);
    const src = read(data.solution).trim();
    return "```cpp\n" + src + "\n```";
  });
  return md.parse(withCode);
}

function loadDir(dir, kind) {
  const abs = path.join(ROOT, dir);
  if (!fs.existsSync(abs)) return [];
  return fs
    .readdirSync(abs)
    .filter((f) => f.endsWith(".md") && !f.startsWith("_"))
    .map((f) => {
      const file = `${dir}/${f}`;
      const { data, content } = matter(read(file));
      if (!data.day || !data.title) fail(`${file} needs "day" and "title" in its front matter`);
      if (data.draft) return null;
      for (const q of data.practice || []) {
        if (!q.title || !safeHref(q.url || "") || !/^https?:/i.test(q.url)) fail(`${file}: every practice item needs a title and an https url`);
      }
      return { ...data, kind, slug: f.replace(/\.md$/, ""), file, html: renderBody(content, data, file) };
    })
    .filter(Boolean)
    .sort((a, b) => a.day - b.day || (a.order || 0) - (b.order || 0) || a.slug.localeCompare(b.slug));
}

const dsa = loadDir("content/dsa", "dsa");
const design = loadDir("content/design", "design");
const ai = loadDir("content/ai", "ai");
const notes = [...design, ...ai].sort((a, b) => a.day - b.day || (a.kind === "design" ? -1 : 1));

const byDay = new Map(plan.days.map((d) => [d.day, { plan: d, dsa: [], design: [], ai: [] }]));
for (const e of [...dsa, ...design, ...ai]) {
  if (!byDay.has(e.day)) fail(`${e.file}: day ${e.day} is not in content/plan.json`);
  byDay.get(e.day)[e.kind].push(e);
}

// ---------- layout ----------
const KIND = { dsa: "DSA", design: "System design", ai: "AI" };

function page({ title, depth = 0, body, nav = "", description = "" }) {
  const up = depth ? "../".repeat(depth) : "./";
  const navLink = (href, label, key) =>
    `<a href="${up}${href}"${nav === key ? ' aria-current="page"' : ""}>${label}</a>`;
  return `<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; script-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; font-src 'self'; connect-src 'self'; base-uri 'none'; form-action 'none'; object-src 'none'">
<meta name="referrer" content="strict-origin-when-cross-origin">
<meta name="color-scheme" content="light dark">
<title>${esc(title)} · SDE Level Up</title>
${description ? `<meta name="description" content="${esc(description)}">` : ""}
<link rel="icon" href="${up}assets/favicon.svg" type="image/svg+xml">
<link rel="stylesheet" href="${up}assets/site.css">
<link rel="stylesheet" href="${up}assets/hljs.css">
<script src="${up}assets/app.js" defer></script>
</head>
<body data-root="${up}" data-start="${esc(plan.start)}">
<header class="top">
  <a class="brand" href="${up}index.html"><span class="logo" aria-hidden="true">⌁</span> SDE Level Up</a>
  <nav>${navLink("index.html", "Progress", "home")}${navLink("dsa/index.html", "DSA", "dsa")}${navLink("notes/index.html", "Design &amp; AI", "notes")}</nav>
</header>
<main>
${body}
</main>
<footer>Built from <a href="https://github.com/hemanthNag012/sde-level-up-daily" rel="noopener noreferrer">hemanthNag012/sde-level-up-daily</a>. Every page is generated from Markdown and C++ in the repo.</footer>
</body>
</html>
`;
}

const diffBadge = (d) => (d ? `<span class="badge diff-${esc(String(d).toLowerCase())}">${esc(d)}</span>` : "");
const tagBadges = (tags = [], skip = "") =>
  tags.filter((t) => t !== skip).map((t) => `<span class="badge tag">${esc(t)}</span>`).join(" ");
const allPractice = () =>
  dsa.flatMap((e) => (e.practice || []).map((q) => ({ ...q, day: e.day, parent: e })));
const kindBadge = (k) => `<span class="badge kind-${k}">${KIND[k]}</span>`;
const fmtDate = (iso) =>
  new Date(iso + "T00:00:00Z").toLocaleDateString("en-GB", { weekday: "short", day: "numeric", month: "short", timeZone: "UTC" });

// ---------- pages ----------
function write(rel, html) {
  const p = path.join(OUT, rel);
  fs.mkdirSync(path.dirname(p), { recursive: true });
  fs.writeFileSync(p, html);
}

function entryHref(e, depth) {
  const up = depth ? "../".repeat(depth) : "";
  return `${up}${e.kind === "dsa" ? "dsa" : "notes"}/${e.slug}.html`;
}

function homePage() {
  const total = plan.days.length;
  const doneDays = [...byDay.values()].filter((d) => d.dsa.length + d.design.length + d.ai.length > 0).length;
  const phases = plan.phases
    .map((ph) => {
      const cells = plan.days
        .filter((d) => d.phase === ph.n)
        .map((d) => {
          const b = byDay.get(d.day);
          const n = b.dsa.length + b.design.length + b.ai.length;
          const cls = ["cell", n ? "has" : "", d.review ? "review" : "", d.checkpoint ? "checkpoint" : ""].filter(Boolean).join(" ");
          const tip = `Day ${d.day} · ${fmtDate(d.date)} · ${d.pattern}${n ? ` · ${n} notes` : ""}`;
          return `<a class="${cls}" href="day/${pad(d.day)}.html" data-day="${d.day}" title="${esc(tip)}"><span>${d.day}</span></a>`;
        })
        .join("");
      return `<section class="phase"><h3>Phase ${ph.n} <small>Days ${esc(ph.days)} · ${esc(ph.name)}</small></h3><div class="grid">${cells}</div></section>`;
    })
    .join("");

  // Pattern coverage: how many solved problems per pattern.
  const patterns = new Map();
  for (const e of dsa) patterns.set(e.pattern, (patterns.get(e.pattern) || 0) + 1);
  const maxP = Math.max(1, ...patterns.values());
  const bars = [...patterns]
    .map(([p, n]) => `<div class="bar"><span class="bar-label">${esc(p)}</span><span class="bar-track"><span class="bar-fill" style="width:${(n / maxP) * 100}%"></span></span><span class="bar-n">${n}</span></div>`)
    .join("");

  const latest = [...dsa, ...notes].sort((a, b) => b.day - a.day).slice(0, 6);
  const stat = (n, l) => `<div class="stat"><b>${n}</b><span>${l}</span></div>`;

  return page({
    title: "Progress",
    nav: "home",
    description: "Daily DSA solutions in C++ and system design and AI notes for a 45-day SDE 2 prep plan.",
    body: `
<section class="hero">
  <p class="eyebrow">${esc(plan.title)}</p>
  <h1 id="today-title">45 days, one pattern at a time</h1>
  <p id="today-line" class="lede">Day 1 is ${fmtDate(plan.start)}. Each day: two DSA problems in C++, one system design topic, one AI topic.</p>
  <div class="stats">${stat(dsa.length, "DSA problems")}${stat(allPractice().length, "practice problems")}${stat(design.length, "design notes")}${stat(ai.length, "AI notes")}${stat(`${doneDays}/${total}`, "days written up")}</div>
</section>
<section>
  <h2>The 45 days</h2>
  <p class="legend"><span class="cell has sm"></span> notes written <span class="cell sm"></span> not yet <span class="cell review sm"></span> Sunday review <span class="cell checkpoint sm"></span> checkpoint <span class="cell today sm"></span> today</p>
  ${phases}
</section>
<div class="two-col">
<section>
  <h2>Pattern coverage</h2>
  ${bars || "<p class=muted>No problems yet.</p>"}
</section>
<section>
  <h2>Latest</h2>
  <ul class="list">${latest.map((e) => `<li><a href="${entryHref(e, 0)}">${esc(e.title)}</a> ${kindBadge(e.kind)} <span class="muted">Day ${e.day}</span></li>`).join("")}</ul>
</section>
</div>`,
  });
}

function dsaIndex() {
  const rows = dsa
    .map(
      (e) => `<tr><td class="num">${e.day}</td><td><a href="${e.slug}.html">${esc(e.title)}</a></td><td>${esc(e.pattern || "")}</td><td class="tags">${tagBadges(e.tags, e.pattern)}</td><td>${diffBadge(e.difficulty)}</td><td class="mono">${esc(e.time || "")}</td><td class="mono">${esc(e.space || "")}</td></tr>`
    )
    .join("");
  return page({
    title: "DSA",
    depth: 1,
    nav: "dsa",
    body: `<h1>DSA solutions</h1><p class="lede">Every problem in C++, with why the approach works, a dry run and the trade-offs. Each solution is compiled and tested on every push.</p>
<div class="table-wrap"><table class="index"><thead><tr><th>Day</th><th>Problem</th><th>Pattern</th><th>Tags</th><th>Level</th><th>Time</th><th>Space</th></tr></thead><tbody>${rows}</tbody></table></div>
<h2>Practice problems</h2><p class="muted">Three trickier problems for every problem above, to prove you own the pattern. The hints are on each problem's page.</p>
<div class="table-wrap"><table class="index"><thead><tr><th>Day</th><th>Problem</th><th>Builds on</th><th>Tags</th><th>Level</th></tr></thead><tbody>${allPractice()
      .map((q) => `<tr><td class="num">${q.day}</td><td><a href="${esc(q.url)}" rel="noopener noreferrer" target="_blank">${esc(q.title)} ↗</a></td><td><a href="${q.parent.slug}.html">${esc(q.parent.title)}</a></td><td class="tags">${tagBadges(q.tags)}</td><td>${diffBadge(q.difficulty)}</td></tr>`)
      .join("")}</tbody></table></div>`,
  });
}

function notesIndex() {
  const section = (list, k, intro) =>
    `<section><h2>${KIND[k]}</h2><p class="muted">${intro}</p><ul class="cards">${list
      .map((e) => `<li><a href="${e.slug}.html"><span class="muted">Day ${e.day}</span><b>${esc(e.title)}</b>${e.summary ? `<span>${esc(e.summary)}</span>` : ""}</a></li>`)
      .join("")}</ul></section>`;
  return page({
    title: "Design & AI",
    depth: 1,
    nav: "notes",
    body: `<h1>System design and AI notes</h1><p class="lede">One topic a day, explained in depth: what problem it solves, how it works, the trade-offs, and how to say it in an interview.</p>
${section(design, "design", "Concepts and case studies, with diagrams.")}${section(ai, "ai", "LLM and AI-systems topics.")}`,
  });
}

function prevNext(list, i, depth) {
  const p = list[i - 1], n = list[i + 1];
  return `<nav class="pager">${p ? `<a href="${entryHref(p, depth)}">← ${esc(p.title)}</a>` : "<span></span>"}${n ? `<a href="${entryHref(n, depth)}">${esc(n.title)} →</a>` : "<span></span>"}</nav>`;
}

function entryPage(e, list, i) {
  const meta = [
    `<a href="../day/${pad(e.day)}.html">Day ${e.day}</a>`,
    kindBadge(e.kind),
    e.pattern ? `<span class="badge pattern">${esc(e.pattern)}</span>` : "",
    tagBadges(e.tags, e.pattern),
    diffBadge(e.difficulty),
    e.time ? `<span class="badge mono">Time ${esc(e.time)}</span>` : "",
    e.space ? `<span class="badge mono">Space ${esc(e.space)}</span>` : "",
    e.leetcode && safeHref(e.leetcode) ? `<a class="badge link" href="${esc(e.leetcode)}" rel="noopener noreferrer" target="_blank">Open on LeetCode ↗</a>` : "",
  ].join(" ");
  let html = e.html;
  if (e.practice?.length) {
    const rows = e.practice
      .map(
        (q, j) => `<tr><td class="num">${j + 1}</td><td><a href="${esc(q.url)}" rel="noopener noreferrer" target="_blank">${esc(q.title)} ↗</a></td><td>${diffBadge(q.difficulty)}</td><td class="tags">${tagBadges(q.tags)}</td><td>${
          q.twist ? `<details><summary>Show hint</summary>${esc(q.twist)}</details>` : ""
        }</td></tr>`
      )
      .join("");
    html += `<h2>Practice next: ${e.practice.length} trickier problems</h2><p>Same pattern, with a twist. Try each one cold, timed at 25 minutes, before opening the hint.</p><div class="table-wrap"><table class="practice"><thead><tr><th>#</th><th>Problem</th><th>Level</th><th>Tags</th><th>Hint</th></tr></thead><tbody>${rows}</tbody></table></div>`;
  }
  const toc = [...html.matchAll(/<h2[^>]*>(.*?)<\/h2>/g)].map((m) => m[1]);
  let k = 0;
  html = html.replace(/<h2>/g, () => `<h2 id="s${++k}">`);
  const tocHtml = toc.length > 2 ? `<aside class="toc"><b>On this page</b><ol>${toc.map((t, j) => `<li><a href="#s${j + 1}">${t}</a></li>`).join("")}</ol></aside>` : "";
  return page({
    title: e.title,
    depth: 1,
    nav: e.kind === "dsa" ? "dsa" : "notes",
    description: e.summary || "",
    body: `<article class="entry"><header><p class="meta">${meta}</p><h1>${esc(e.title)}</h1>${e.summary ? `<p class="lede">${esc(e.summary)}</p>` : ""}</header>
<div class="entry-body">${tocHtml}<div class="prose">${html}</div></div>${prevNext(list, i, 1)}</article>`,
  });
}

function dayPage(b) {
  const d = b.plan;
  const items = (list, label, planned) =>
    `<section class="day-block"><h2>${label}</h2><p class="planned">${planned}</p>${
      list.length ? `<ul class="list">${list
            .map(
              (e) =>
                `<li><a href="${entryHref(e, 1)}">${esc(e.title)}</a> ${diffBadge(e.difficulty)}${
                  e.practice?.length
                    ? `<ul class="sub">${e.practice.map((q) => `<li><a href="${esc(q.url)}" rel="noopener noreferrer" target="_blank">${esc(q.title)} ↗</a> ${diffBadge(q.difficulty)}</li>`).join("")}</ul>`
                    : ""
                }</li>`
            )
            .join("")}</ul>` : `<p class="muted">Not written up yet.</p>`
    }</section>`;
  const problems = d.problems.length ? d.problems.map((p) => `<a href="${esc(p.url)}" rel="noopener noreferrer" target="_blank">${esc(p.title)}</a>`).join(", ") : esc(d.dsa);
  const flags = [d.review ? `<span class="badge kind-review">Review day</span>` : "", d.checkpoint ? `<span class="badge kind-checkpoint">Checkpoint</span>` : ""].join(" ");
  const nav = `<nav class="pager">${d.day > 1 ? `<a href="${pad(d.day - 1)}.html">← Day ${d.day - 1}</a>` : "<span></span>"}${d.day < plan.days.length ? `<a href="${pad(d.day + 1)}.html">Day ${d.day + 1} →</a>` : "<span></span>"}</nav>`;
  return page({
    title: `Day ${d.day}`,
    depth: 1,
    nav: "home",
    body: `<p class="meta">${fmtDate(d.date)} · Phase ${d.phase} ${flags}</p><h1>Day ${d.day} of ${plan.days.length}</h1>
${items(b.dsa, "DSA", `${esc(d.pattern)}: ${problems}`)}
${items(b.design, "System design", esc(d.design))}
${items(b.ai, "AI / extra", esc(d.ai))}
${nav}`,
  });
}

// ---------- write ----------
fs.rmSync(OUT, { recursive: true, force: true });
write("index.html", homePage());
write("dsa/index.html", dsaIndex());
write("notes/index.html", notesIndex());
dsa.forEach((e, i) => write(`dsa/${e.slug}.html`, entryPage(e, dsa, i)));
notes.forEach((e, i) => write(`notes/${e.slug}.html`, entryPage(e, notes, i)));
for (const b of byDay.values()) write(`day/${pad(b.plan.day)}.html`, dayPage(b));

// Static assets: our own CSS/JS plus vendored copies of highlight.js themes and
// Mermaid, so the site loads nothing from third-party servers.
fs.mkdirSync(path.join(OUT, "assets"), { recursive: true });
for (const f of fs.readdirSync(path.join(ROOT, "src"))) fs.copyFileSync(path.join(ROOT, "src", f), path.join(OUT, "assets", f));
const hl = (n) => read(`node_modules/highlight.js/styles/${n}.css`);
fs.writeFileSync(path.join(OUT, "assets/hljs.css"), `${hl("github")}\n@media (prefers-color-scheme: dark){\n${hl("github-dark")}\n}\n`);
fs.copyFileSync(path.join(ROOT, "node_modules/mermaid/dist/mermaid.min.js"), path.join(OUT, "assets/mermaid.min.js"));
fs.writeFileSync(path.join(OUT, ".nojekyll"), "");

console.log(`Built ${dsa.length} DSA pages, ${notes.length} notes, ${plan.days.length} day pages → dist/`);
