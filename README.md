# SDE Level Up — daily

My 45-day SDE 2 interview prep log: every DSA problem solved in C++, plus an in-depth note on each day's system design and AI topic.

**Site:** https://hemanthnag012.github.io/sde-level-up-daily/

The repo is the CMS. Every page on the site is generated from the Markdown and C++ files here, and a push to `main` tests the code and publishes the site.

## What's inside

```
content/
  plan.json            the 45-day plan (days, problems, topics)
  dsa/                 one Markdown write-up per DSA problem
  design/              one note per system design topic
  ai/                  one note per AI topic
solutions/             the C++ solutions (one file per problem)
tests/                 a test for every solution; CI compiles and runs them all
templates/             copy these to start a new entry
scripts/build.mjs      turns content into the static site in dist/
src/                   site CSS, JS and icon
.github/workflows/     test → build → deploy to GitHub Pages
```

## Adding a day

You can do all of this in the GitHub web editor (**Add file → Create new file**), no local setup needed.

1. **Solution:** copy `templates/solution.cpp` to `solutions/day-06-daily-temperatures.cpp` and write the code.
2. **Test:** copy `templates/solution.test.cpp` to `tests/day-06-daily-temperatures.test.cpp` and add a few `assert`s.
3. **Write-up:** copy `templates/dsa.md` to `content/dsa/day-06-daily-temperatures.md`. Fill in the front matter (including `tags`, plus 3 trickier `practice` problems with hints) and the sections. The line `@solution` pulls in the C++ file, so the page always shows the exact code that passed the tests.
4. **Notes:** copy `templates/note.md` to `content/design/day-06-<topic>.md` or `content/ai/day-06-<topic>.md`.
5. Commit to `main`. In about a minute the site updates, and that day turns green on the progress grid.

Writing tips:

- Use ```` ```mermaid ```` blocks for diagrams (flowcharts, sequence diagrams) and ```` ```cpp ```` for code.
- Add `draft: true` to the front matter to keep an entry off the site while you work on it.
- If a test fails or a front-matter field is missing, the build fails and the live site stays as it was.

## Run it locally

```bash
npm ci          # install the build tools
npm test        # compile and test every C++ solution (needs g++)
npm run build   # generate dist/
npm run preview # build and serve at http://localhost:3000
```

## One-time setup

In the repo, open **Settings → Pages** and set **Source** to **GitHub Actions**. The workflow handles everything else.

## Security

- **Static site only:** no server, no database, no forms, no secrets, no tracking.
- **Nothing from third-party servers:** syntax highlighting happens at build time, and the diagram library is served from this site. A strict Content Security Policy only allows scripts from the site itself.
- **Raw HTML in Markdown is shown as text, never run,** and links are limited to `http(s)` and relative paths.
- **Locked-down CI:** GitHub Actions are pinned to exact commit SHAs, jobs get read-only permissions, and only the deploy job can publish to Pages. Dependencies install from the lockfile with install scripts disabled.
- **Dependabot** opens weekly PRs for npm and Actions updates. PRs are tested and built but never deployed.
