"""檢查頁面：JS 錯誤、左右溢出、三種尺寸截圖。
用法：python3 tools/check.py docs/<slug>/index.html
安裝：python3 -m venv .venv && . .venv/bin/activate
      pip install playwright && playwright install --with-deps chromium
"""
import sys
from pathlib import Path
from playwright.sync_api import sync_playwright

page_file = Path(sys.argv[1]).resolve()
out = Path(".shots") / page_file.parent.name
out.mkdir(parents=True, exist_ok=True)
bad = []
with sync_playwright() as p:
    browser = p.chromium.launch()
    for name, w, h, scheme in [("desktop", 1200, 900, "light"), ("mobile", 375, 800, "light"), ("dark", 720, 900, "dark")]:
        pg = browser.new_page(viewport={"width": w, "height": h}, color_scheme=scheme)
        pg.on("pageerror", lambda e, n=name: bad.append(f"{n}: JS 錯誤 {e}"))
        pg.goto(page_file.as_uri())
        pg.wait_for_timeout(1000)
        over = pg.evaluate("document.documentElement.scrollWidth - innerWidth")
        if over > 0:
            bad.append(f"{name}: 左右溢出 {over}px")
        pg.screenshot(path=out / f"{name}.png", full_page=True)
    browser.close()
print("截圖在", out)
print("\n".join(bad) if bad else "通過")
sys.exit(bool(bad))
