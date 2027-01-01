# 進度

頁碼是 **PDF 檔的頁碼**，不是書上印的頁碼。順序可以自己調整；每天做第一個未打勾的。

- [x] 死結 `ch08-deadlock`：第 8 章，PDF 415–452

## 認識手機
- [ ] 手機裡的計算機結構：SoC、大小核、快取、DRAM、UFS `android-hardware`：§1.2–1.3、§5.5.5，PDF 35–49、293
- [ ] 從點一下螢幕到畫面更新：App、系統服務、HAL、Linux 核心 `android-stack`：§2.8，PDF 119–121

## 同步
- [x] 競爭條件與臨界區、Peterson `ch06-race`：§6.1–6.3，PDF 332–339（2027-01-01）
- [ ] 硬體支援：記憶體屏障、test-and-set、CAS `ch06-atomic`：§6.4，PDF 340–345
- [ ] 自己寫 spinlock：TAS → TTAS → ticket lock，對照核心 qspinlock `ch06-spinlock`：§6.5，PDF 345–347
- [ ] 號誌與監督程式 `ch06-semaphore`：§6.6–6.7，PDF 347–357
- [ ] 活性、優先權反轉、怎麼選鎖 `ch06-liveness`：§6.8–6.9，PDF 358–361
- [ ] 生產者消費者、讀者寫者、哲學家 `ch07-classic`：§7.1，PDF 375–381
- [ ] 核心裡的同步：atomic_t、mutex、irqsave、RCU `ch07-kernel-sync`：§7.2，PDF 381–385
- [ ] POSIX 同步：mutex、semaphore、condition variable `ch07-posix`：§7.3，PDF 385–389
- [ ] Android 實例：主執行緒卡住、鎖競爭與 ANR `android-anr`：§6.8，PDF 358–361

## 行程與系統呼叫
- [ ] 系統呼叫從使用者程式進到核心 `ch02-syscall`：§2.3，PDF 92–104
- [ ] 行程、PCB、context switch，對照 task_struct `ch03-process`：§3.1–3.2，PDF 144–154
- [ ] fork、exec、wait、殭屍行程 `ch03-fork`：§3.3，PDF 154–161
- [ ] 行程間通訊：共享記憶體、訊息、pipe、Android Binder `ch03-ipc`：§3.4–3.8，PDF 161–183、189–191
- [ ] 執行緒與 clone `ch04-threads`：§4.1–4.4、4.6–4.7，PDF 217–233、245–253
- [ ] Android 實例：App 怎麼啟動和被關掉，zygote、前景與背景 `android-process`：§3.3，PDF 160–161

## 排程
- [ ] FCFS、SJF、RR、優先權、多層佇列 `ch05-algorithms`：§5.1–5.3，PDF 267–284
- [ ] 多核心與即時排程 `ch05-realtime`：§5.4–5.6，PDF 284–301
- [ ] Linux 排程：課本的 CFS 與 6.6 的 EEVDF `ch05-linux`：§5.7、§20.5，PDF 301–311、930–935
- [ ] Android 實例：滑動為什麼會掉幀，大小核、EAS、uclamp、cpuset `android-sched`：§5.5.5，PDF 293
- [ ] Android 實例：背景工作何時執行，Doze、wakelock、WorkManager `android-background`：§12.4，PDF 643–644

## 記憶體
- [ ] 連續配置與分頁、TLB `ch09-paging`：§9.1–9.3，PDF 455–477
- [ ] 多層頁表，x86-64 與 ARMv8 `ch09-page-table`：§9.4–9.7，PDF 477–490
- [ ] 需求分頁與 copy-on-write `ch10-demand-paging`：§10.1–10.3，PDF 501–513
- [ ] 頁面置換演算法 `ch10-replacement`：§10.4，PDF 513–525
- [ ] 頁框分配與 thrashing `ch10-thrashing`：§10.5–10.7，PDF 525–538
- [ ] 核心記憶體：buddy 與 slab `ch10-kernel-memory`：§10.8、§20.6，PDF 538–542、935–943
- [ ] Android 實例：記憶體不夠時，zram、回收與 lmkd `android-memory`：§9.5，PDF 483–484

## I/O 與檔案系統
- [ ] 中斷、輪詢、DMA `ch12-io`：§12.1–12.5，PDF 617–647
- [ ] 磁碟排程與 RAID `ch11-storage`：§11.1–11.3、11.8，PDF 573–586、597–609
- [ ] 檔案、目錄、權限、mmap `ch13-files`：第 13 章，PDF 659–690
- [ ] 檔案系統實作：配置、空間管理、日誌 `ch14-fs`：§14.1–14.7，PDF 695–720
- [ ] VFS：一個 read() 走過哪些層 `ch15-vfs`：§15.1–15.5、§20.7，PDF 730–738、943–950
- [ ] Android 實例：App 卡在 I/O，page cache、fsync、SQLite WAL、F2FS `android-io`：官方文件與 6.6 原始碼

## 動手改核心
- [ ] 開機與核心模組 `ch20-modules`：§2.9、§20.3，PDF 122–125、923–926

# Android 主題的資料來源

做 `android-` 開頭的主題時，課本只給基本觀念，Android 的做法以這些資料為準：

- `android-hardware`：https://source.android.com/docs/core/storage 、核心 `Documentation/scheduler/sched-energy.rst`。晶片規格要查廠商公開資料，並寫明型號。
- `android-stack`：https://source.android.com/docs/core/architecture 、https://source.android.com/docs/core/interaction/input 、https://source.android.com/docs/core/graphics
- `android-anr`：https://developer.android.com/topic/performance/vitals/anr 、https://developer.android.com/guide/components/processes-and-threads
- `ch03-ipc` 的 Binder：https://source.android.com/docs/core/architecture/ipc/binder-overview 、核心 `drivers/android/binder.c`
- `android-process`：https://source.android.com/docs/core/runtime/zygote 、https://developer.android.com/guide/components/activities/process-lifecycle
- `android-sched`：https://developer.android.com/topic/performance/vitals/render 、https://source.android.com/docs/core/perf/cgroups 、核心 `Documentation/scheduler/sched-energy.rst`、`sched-util-clamp.rst`
- `android-background`：https://developer.android.com/training/monitoring-device-state/doze-standby 、https://developer.android.com/topic/libraries/architecture/workmanager
- `android-memory`：https://source.android.com/docs/core/perf/lmkd 、https://developer.android.com/topic/performance/memory-management 、核心 `Documentation/accounting/psi.rst`、`drivers/block/zram/zram_drv.c`
- `android-io`：https://developer.android.com/topic/performance/sqlite-performance-best-practices 、https://source.android.com/docs/core/storage 、核心 `fs/f2fs/file.c`
- Android 自己的 6.6 核心：https://android.googlesource.com/kernel/common/+/refs/heads/android15-6.6/
