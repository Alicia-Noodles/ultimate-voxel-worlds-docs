// Optional browser smoke check. Requires Playwright and a Chromium executable.
// Serves only the generated docs on an ephemeral loopback port; never takes over a browser.
const fs = require('node:fs');
const path = require('node:path');
const http = require('node:http');
const { chromium } = require('playwright');
const site = path.resolve(__dirname, '..');
const root = path.join(site, 'docs');
const qa = path.join(site, 'qa');
fs.mkdirSync(qa, { recursive: true });
const mime = {'.html':'text/html', '.css':'text/css', '.js':'text/javascript', '.json':'application/json', '.png':'image/png', '.svg':'image/svg+xml', '.woff2':'font/woff2'};
const server = http.createServer((request, response) => {
  const url = new URL(request.url, 'http://localhost');
  let file = path.resolve(root, '.' + decodeURIComponent(url.pathname));
  if (!(file === root || file.startsWith(root + path.sep))) { response.writeHead(403).end(); return; }
  if (fs.existsSync(file) && fs.statSync(file).isDirectory()) file = path.join(file, 'index.html');
  if (!fs.existsSync(file)) { response.writeHead(404).end(); return; }
  response.setHeader('Content-Type', mime[path.extname(file)] || 'application/octet-stream');
  fs.createReadStream(file).pipe(response);
});
(async () => {
  let browser;
  try {
    await new Promise(resolve => server.listen(0, '127.0.0.1', resolve));
    const base = process.env.DOCS_URL || `http://127.0.0.1:${server.address().port}`;
    const prefix = process.env.DOCS_URL ? 'live-' : '';
    browser = await chromium.launch({ headless: true, executablePath: process.env.DOCS_CHROMIUM });
    const page = await browser.newPage({viewport:{width:1440,height:1000}});
    const errors = [];
    page.on('pageerror', e => errors.push(e.message));
    const response = await page.goto(base + '/', {waitUntil:'networkidle'});
    if (response.status() !== 200) throw Error(`Home HTTP ${response.status()}`);
    await page.screenshot({path:path.join(qa,prefix+'desktop.png')});
    const title = await page.title();
    const home = await page.locator('h1').innerText();
    await page.goto(base + '/reference/runtime/vwvworldactor/#avwvworldactor-setvoxelblockat', {waitUntil:'networkidle'});
    const member = page.locator('#avwvworldactor-setvoxelblockat');
    await member.waitFor({state:'visible'});
    await page.screenshot({path:path.join(qa,prefix+'api.png')});
    // Search uses the site's generated index, not an external search service.
    await page.goto(base + '/', {waitUntil:'networkidle'});
    await page.keyboard.press('Control+k');
    const search = page.getByRole('combobox', {name:'Search'});
    await search.fill('SetVoxelBlockAt');
    await page.waitForTimeout(1000);
    const results = page.getByRole('listbox', {name:'Search results'});
    await results.waitFor({state:'visible'});
    const searchResults = await results.innerText();
    if (!searchResults.includes('SetVoxelBlockAt')) errors.push('Search did not return SetVoxelBlockAt.');
    const exactResult = page.locator('a:visible[href*="#avwvworldactor-setvoxelblockat"]').first();
    await exactResult.click();
    await page.waitForURL(url => url.pathname.endsWith('/reference/runtime/vwvworldactor/')
      && url.hash === '#avwvworldactor-setvoxelblockat', {waitUntil:'domcontentloaded'});
    const searchResultUrl = page.url(); // Search may add its highlight query string.
    await page.setViewportSize({width:390,height:844});
    await page.goto(base + '/', {waitUntil:'networkidle'});
    await page.screenshot({path:path.join(qa,prefix+'mobile.png'),fullPage:true});
    const overflow = await page.evaluate(() => document.documentElement.scrollWidth > innerWidth + 1);
    if (overflow) errors.push('Home page overflows the mobile viewport.');
    const report = {title,home,apiAnchor:true,search:searchResults.includes('SetVoxelBlockAt'),searchResultNavigation:true,searchResultUrl,mobileOverflow:overflow,errors};
    fs.writeFileSync(path.join(qa,prefix+'report.json'), JSON.stringify(report,null,2));
    console.log(JSON.stringify(report,null,2));
    if (errors.length) process.exitCode=1;
  } finally {
    if (browser) await browser.close();
    await new Promise(resolve => server.close(resolve));
  }
})().catch(error => {console.error(error); process.exitCode=1; server.close();});
