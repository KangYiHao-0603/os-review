"""把課本的指定頁轉成圖片和文字，方便對照內文和圖。輸出在 .shots/pdf/，不會上傳。
用法：python tools/pdf_pages.py 332 339     （PDF 檔的頁碼，含頭尾，一次最多 20 頁）
安裝：pip install pymupdf
"""
import sys
from pathlib import Path
import pymupdf

first, last = int(sys.argv[1]), int(sys.argv[-1])
if not 0 <= last - first < 20:
    sys.exit("一次最多 20 頁，而且起始頁要在前面")
out = Path(".shots/pdf")
out.mkdir(parents=True, exist_ok=True)
with pymupdf.open("textbook/osc10.pdf") as doc:
    for n in range(first, last + 1):
        page = doc[n - 1]
        page.get_pixmap(dpi=110).save(out / f"p{n}.png")
        (out / f"p{n}.txt").write_text(page.get_text(), encoding="utf-8")
print(f"PDF {first}–{last} 頁在", out)
