# 進度

頁碼是 **PDF 檔的頁碼**，不是書上印的頁碼。順序可以自己調整；每天做第一個未打勾的。

- [x] 死結 `ch08-deadlock`：第 8 章，PDF 415–452

## 同步
- [x] 競爭條件與臨界區、Peterson `ch06-race`：§6.1–6.3，PDF 332–339（2027-01-01）
- [ ] 硬體支援：記憶體屏障、test-and-set、CAS `ch06-atomic`：§6.4，PDF 340–345
- [ ] 自己寫 spinlock：TAS → TTAS → ticket lock，對照核心 qspinlock `ch06-spinlock`：§6.5，PDF 345–347
- [ ] 號誌與監督程式 `ch06-semaphore`：§6.6–6.7，PDF 347–357
- [ ] 活性、優先權反轉、怎麼選鎖 `ch06-liveness`：§6.8–6.9，PDF 358–361
- [ ] 生產者消費者、讀者寫者、哲學家 `ch07-classic`：§7.1，PDF 375–381
- [ ] 核心裡的同步：atomic_t、mutex、irqsave、RCU `ch07-kernel-sync`：§7.2，PDF 381–385
- [ ] POSIX 同步：mutex、semaphore、condition variable `ch07-posix`：§7.3，PDF 385–389

## 行程與系統呼叫
- [ ] 系統呼叫從使用者程式進到核心 `ch02-syscall`：§2.3，PDF 92–104
- [ ] 行程、PCB、context switch，對照 task_struct `ch03-process`：§3.1–3.2，PDF 144–154
- [ ] fork、exec、wait、殭屍行程 `ch03-fork`：§3.3，PDF 154–161
- [ ] 行程間通訊：共享記憶體、訊息、pipe `ch03-ipc`：§3.4–3.7，PDF 161–183
- [ ] 執行緒與 clone `ch04-threads`：§4.1–4.4、4.6–4.7，PDF 217–233、245–253

## 排程
- [ ] FCFS、SJF、RR、優先權、多層佇列 `ch05-algorithms`：§5.1–5.3，PDF 267–284
- [ ] 多核心與即時排程 `ch05-realtime`：§5.4–5.6，PDF 284–301
- [ ] Linux 排程：課本的 CFS 與 6.6 的 EEVDF `ch05-linux`：§5.7、§20.5，PDF 301–311、930–935

## 記憶體
- [ ] 連續配置與分頁、TLB `ch09-paging`：§9.1–9.3，PDF 455–477
- [ ] 多層頁表，x86-64 與 ARMv8 `ch09-page-table`：§9.4–9.7，PDF 477–490
- [ ] 需求分頁與 copy-on-write `ch10-demand-paging`：§10.1–10.3，PDF 501–513
- [ ] 頁面置換演算法 `ch10-replacement`：§10.4，PDF 513–525
- [ ] 頁框分配與 thrashing `ch10-thrashing`：§10.5–10.7，PDF 525–538
- [ ] 核心記憶體：buddy 與 slab `ch10-kernel-memory`：§10.8、§20.6，PDF 538–542、935–943

## I/O 與檔案系統
- [ ] 中斷、輪詢、DMA `ch12-io`：§12.1–12.5，PDF 617–647
- [ ] 磁碟排程與 RAID `ch11-storage`：§11.1–11.3、11.8，PDF 573–586、597–609
- [ ] 檔案、目錄、權限、mmap `ch13-files`：第 13 章，PDF 659–690
- [ ] 檔案系統實作：配置、空間管理、日誌 `ch14-fs`：§14.1–14.7，PDF 695–720
- [ ] VFS：一個 read() 走過哪些層 `ch15-vfs`：§15.1–15.5、§20.7，PDF 730–738、943–950

## 收尾
- [ ] 開機與核心模組 `ch20-modules`：§2.9、§20.3，PDF 122–125、923–926
- [ ] 總複習：跨章混合測驗與弱點整理 `review`：不讀新內容，取材自已完成的頁面
