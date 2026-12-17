(() => {
  "use strict";

  const root = document.documentElement;
  const themeToggle = document.getElementById("theme-toggle");
  const metaTheme = document.querySelector('meta[name="theme-color"]');
  const header = document.getElementById("site-header");
  const navToggle = document.getElementById("nav-toggle");
  const primaryNav = document.getElementById("primary-nav");
  const STORAGE_KEY = "eddora-landing-theme";

  function applyTheme(theme, persist) {
    const next = theme === "light" ? "light" : "dark";
    root.dataset.theme = next;
    if (metaTheme) {
      metaTheme.setAttribute("content", next === "light" ? "#F7F6F1" : "#071B2D");
    }
    if (themeToggle) {
      const label = next === "dark" ? "Switch to light theme" : "Switch to dark theme";
      themeToggle.setAttribute("aria-label", label);
      themeToggle.setAttribute("title", label);
      themeToggle.setAttribute("aria-pressed", next === "light" ? "true" : "false");
    }
    if (persist) {
      try {
        localStorage.setItem(STORAGE_KEY, next);
      } catch (_) {
        /* private browsing or storage disabled */
      }
    }
  }

  applyTheme(root.dataset.theme, false);

  if (themeToggle) {
    themeToggle.addEventListener("click", () => {
      applyTheme(root.dataset.theme === "dark" ? "light" : "dark", true);
    });
  }

  // Responsive navigation: progressive enhancement so the links remain reachable
  // without JavaScript.
  function setNavOpen(open) {
    if (!header || !navToggle) return;
    header.classList.toggle("nav-open", open);
    navToggle.setAttribute("aria-expanded", open ? "true" : "false");
    navToggle.querySelector(".sr-only").textContent = open
      ? "Close navigation menu"
      : "Open navigation menu";
  }

  if (header && navToggle && primaryNav) {
    navToggle.addEventListener("click", () => {
      setNavOpen(!header.classList.contains("nav-open"));
    });

    primaryNav.addEventListener("click", (event) => {
      if (event.target.closest("a")) setNavOpen(false);
    });

    document.addEventListener("keydown", (event) => {
      if (event.key === "Escape" && header.classList.contains("nav-open")) {
        setNavOpen(false);
        navToggle.focus();
      }
    });

    window.addEventListener("resize", () => {
      if (window.matchMedia("(min-width: 901px)").matches) setNavOpen(false);
    });
  }

  // Progressive enhancement: point download buttons at the newest release
  // assets. Without JavaScript (or if the API is rate-limited) every button
  // still opens the latest GitHub release page.
  async function hydrateLatestRelease() {
    const versionEl = document.getElementById("release-version");
    const links = Array.from(document.querySelectorAll("[data-asset-suffix]"));
    if (!links.length) return;

    try {
      const response = await fetch(
        "https://api.github.com/repos/mimora-team/eddora/releases/latest",
        { headers: { Accept: "application/vnd.github+json" } }
      );
      if (!response.ok) return;
      const release = await response.json();
      if (!release || !Array.isArray(release.assets)) return;

      const tag = (release.tag_name || "").replace(/^v/, "");
      if (versionEl && tag) versionEl.textContent = "v" + tag;

      for (const link of links) {
        const suffix = link.dataset.assetSuffix || "";
        const asset = release.assets.find((item) => item.name.endsWith(suffix));
        if (asset && asset.browser_download_url) {
          link.href = asset.browser_download_url;
          link.title = asset.name;
          link.dataset.resolved = "true";
        }
      }
    } catch (_) {
      /* keep the static fallback links */
    }
  }

  hydrateLatestRelease();
})();
