// ricefox: receives {theme, sites} from the native host whenever the wallpaper changes,
// applies browser.theme.update(theme) and (re)injects per-site CSS into matching tabs.
let sites = {};          // domain -> css
let registered = [];     // contentScripts registrations
let injected = new Map();// tabId -> [{code}]

function hostMatches(url, domain) {
  try { const h = new URL(url).hostname; return h === domain || h.endsWith("." + domain); }
  catch (e) { return false; }
}
function cssFor(url) {
  const out = [];
  for (const [d, css] of Object.entries(sites)) if (hostMatches(url, d)) out.push(css);
  return out;
}
async function refreshTab(tab) {
  const old = injected.get(tab.id) || [];
  const now = cssFor(tab.url || "");
  for (const code of now) {
    try { await browser.tabs.insertCSS(tab.id, { code, cssOrigin: "user", allFrames: true, runAt: "document_start" }); } catch (e) {}
  }
  for (const code of old) {
    try { await browser.tabs.removeCSS(tab.id, { code, cssOrigin: "user", allFrames: true }); } catch (e) {}
  }
  injected.set(tab.id, now);
}
async function applySites(newSites) {
  sites = newSites || {};
  for (const r of registered) { try { await r.unregister(); } catch (e) {} }
  registered = [];
  for (const [d, css] of Object.entries(sites)) {
    try {
      registered.push(await browser.contentScripts.register({
        matches: [`*://${d}/*`, `*://*.${d}/*`], css: [{ code: css }],
        runAt: "document_start", allFrames: true, cssOrigin: "user" }));
    } catch (e) { console.error("ricefox register", d, e); }
  }
  // newly loaded pages get the registered CSS; open tabs are swapped in place
  for (const tab of await browser.tabs.query({})) await refreshTab(tab);
}
browser.tabs.onRemoved.addListener(id => injected.delete(id));
browser.tabs.onUpdated.addListener((id, info) => {
  if (info.status === "loading") injected.set(id, []);  // page reload drops insertCSS rules
}, { properties: ["status"] });

function connect() {
  let port;
  try { port = browser.runtime.connectNative("ricefox"); }
  catch (e) { console.error("ricefox connect", e); setTimeout(connect, 3000); return; }
  port.onMessage.addListener(async msg => {
    if (msg.theme) { try { await browser.theme.update({ colors: msg.theme }); } catch (e) { console.error("ricefox theme", e); } }
    if (msg.sites) await applySites(msg.sites);
  });
  port.onDisconnect.addListener(p => { console.error("ricefox disconnected", p.error && p.error.message); setTimeout(connect, 3000); });
}
connect();
