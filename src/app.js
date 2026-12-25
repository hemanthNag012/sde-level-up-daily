// Small progressive enhancements. The site works without this file.
(function () {
  "use strict";
  var body = document.body;
  var root = body.getAttribute("data-root") || "./";

  // --- Today's day number, in India time ---
  var start = body.getAttribute("data-start");
  if (start) {
    var nowIST = new Date(Date.now() + 5.5 * 3600 * 1000);          // shift to UTC+5:30
    var todayUTC = Date.UTC(nowIST.getUTCFullYear(), nowIST.getUTCMonth(), nowIST.getUTCDate());
    var p = start.split("-");
    var startUTC = Date.UTC(+p[0], +p[1] - 1, +p[2]);
    var day = Math.round((todayUTC - startUTC) / 86400000) + 1;
    var cell = document.querySelector('.grid .cell[data-day="' + day + '"]');
    if (cell) cell.classList.add("today");
    var title = document.getElementById("today-title");
    var line = document.getElementById("today-line");
    if (title && line) {
      if (day >= 1 && day <= 45) {
        title.textContent = "Day " + day + " of 45";
        line.textContent = "Today's plan, notes and solutions are one click away.";
        var a = document.createElement("a");
        a.href = root + "day/" + (day < 10 ? "0" : "") + day + ".html";
        a.className = "button";
        a.textContent = "Open Day " + day + " →";
        line.appendChild(document.createTextNode(" "));
        line.appendChild(a);
      } else if (day > 45) {
        title.textContent = "All 45 days done";
        line.textContent = "The plan is complete. Everything stays here for review.";
      }
    }
  }

  // --- Copy button on code blocks ---
  document.querySelectorAll("figure.code").forEach(function (fig) {
    var btn = document.createElement("button");
    btn.type = "button";
    btn.className = "copy";
    btn.textContent = "Copy";
    btn.addEventListener("click", function () {
      var text = Array.prototype.map.call(fig.querySelectorAll(".ln"), function (l) { return l.textContent; }).join("\n");
      navigator.clipboard.writeText(text).then(function () {
        btn.textContent = "Copied";
        setTimeout(function () { btn.textContent = "Copy"; }, 1500);
      });
    });
    var cap = fig.querySelector("figcaption");
    (cap || fig).appendChild(btn);
  });

  // --- Diagrams: load the vendored Mermaid only on pages that have one ---
  if (document.querySelector("pre.mermaid")) {
    var s = document.createElement("script");
    s.src = root + "assets/mermaid.min.js";
    s.onload = function () {
      var dark = window.matchMedia && window.matchMedia("(prefers-color-scheme: dark)").matches;
      window.mermaid.initialize({ startOnLoad: false, securityLevel: "strict", theme: dark ? "dark" : "neutral", fontFamily: "-apple-system, BlinkMacSystemFont, Segoe UI, Noto Sans, Helvetica, Arial, sans-serif", flowchart: { htmlLabels: true, wrappingWidth: 180 } });
      window.mermaid.run({ querySelector: "pre.mermaid" });
    };
    document.head.appendChild(s);
  }
})();
