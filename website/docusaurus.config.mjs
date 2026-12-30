const repository = "https://github.com/psyb0t/blood-pqc";
const baseUrl = "/blood-pqc/";
const docsDir = "../docs";

export default {
  title: "blood-pqc",
  tagline: "OpenSSL-backed ML-KEM and ML-DSA for Blood",
  url: "https://psyb0t.github.io",
  baseUrl,
  trailingSlash: true,
  future: { faster: { rspackBundler: true, swcJsLoader: true, swcHtmlMinimizer: true } },
  organizationName: "psyb0t",
  projectName: "blood-pqc",
  onBrokenLinks: "throw",
  onBrokenAnchors: "throw",
  markdown: { format: "detect", hooks: { onBrokenMarkdownLinks: "throw" } },
  scripts: [{ src: "https://psyb0t.github.io/analytics.js", async: true }],
  presets: [["classic", {
    blog: false,
    sitemap: { ignorePatterns: [baseUrl + "search/"] },
    theme: { customCss: "./src/css/theme.css" },
    docs: {
      path: docsDir,
      routeBasePath: "/",
      sidebarPath: "./sidebars.mjs",
      editUrl: repository + "/edit/main/docs/",
    },
  }]],
  themeConfig: {
    navbar: {
      title: "blood-pqc",
      items: [
        { type: "doc", docId: "getting-started", label: "Get started", position: "left" },
        { type: "doc", docId: "api", label: "API", position: "left" },
        { to: "/search/", label: "Search", position: "right" },
        { href: repository, label: "GitHub", position: "right" },
      ],
    },
    footer: {
      links: [{
        title: "Project",
        items: [
          { label: "Releases", href: repository + "/releases" },
          { label: "Agent index", href: "https://psyb0t.github.io" + baseUrl + "llms.txt" },
          { label: "Full agent docs", href: "https://psyb0t.github.io" + baseUrl + "llms-full.txt" },
          { label: "Buy me a coffee", href: "https://buymeacoffee.com/psyb0t" },
        ],
      }],
    },
    colorMode: { defaultMode: "dark", respectPrefersColorScheme: true },
  },
};
