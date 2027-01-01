---
name: daily-topic
description: 製作並發布作業系統複習網站的下一個主題。使用者說「做今天的主題」或執行 /daily-topic 時使用。
---

做一個主題，做完就停，不要接著做下一個。

1. 讀 `CLAUDE.md` 和 `ROADMAP.md`。使用者有指定主題就做那個；沒有就做第一個未打勾的。先執行 `git status` 和 `git pull --ff-only`；若有未提交的修改：屬於還沒打勾的同一個主題，就是上次沒做完，接著做完；其他的不要動，停下來說明。全部主題都打勾了，就回報「全部完成」並結束。
2. 用一句話說今天做什麼，然後讀指定的課本 PDF 頁（每次最多 20 頁，圖要看頁面影像），再讀範本 `docs/ch08-deadlock/index.html`。`android-` 主題還要讀 `ROADMAP.md` 最後列的官方資料；範本還沒有「手機上的實例」，這一段照 `CLAUDE.md` 做。
3. 先定一件事：這個主題最容易誤會的地方是什麼？開場模擬器就是要讓人親手撞到它。
4. 先寫 C 程式並執行，留下真實輸出。接著查證核心 v6.6 的檔案與函式。
5. 寫 `docs/<slug>/index.html`，並在 `docs/topics.js` 把這個主題加上 `done: true`。
6. 依 `CLAUDE.md`「完成的標準」逐項檢查，修到通過。
7. 在 `ROADMAP.md` 打勾並寫上日期，commit（訊息：`新增：<主題>`），推送到 main。標準沒有全部通過就不要提交，也不要推送，直接回報卡在哪裡。
8. 等 GitHub Pages 更新，用 curl 確認新網址回傳 200。

## 這台電腦的指令（Windows，在專案根目錄用 Git Bash 執行）
- 課本轉成圖片和文字：`.venv/Scripts/python tools/pdf_pages.py 332 339`，再讀 `.shots/pdf/` 裡的檔案。
- 檢查頁面：`.venv/Scripts/python tools/check.py docs/<slug>/index.html`。系統的 `python3` 沒有 Playwright。
- 編譯與執行 C：`MSYS_NO_PATHCONV=1 wsl.exe -d Ubuntu --exec bash -c 'cd examples/<slug> && gcc ...'`。一定要加 `--exec`，不然 `$變數` 會被提早展開。執行檔放 `/tmp`，不要放進專案；會卡住的程式用 `timeout` 執行。
- `gh` 找不到時用 `"/c/Program Files/GitHub CLI/gh.exe"`。
- 不使用 sudo，不載入核心模組。需要的話寫進回報，由使用者決定。

最後只回報：
- 今天的網址
- 三個重點，以及最容易搞錯的一個地方
- 哪些東西沒有測到或不確定
- 下一個主題是什麼
