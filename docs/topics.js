// 主題選單的資料。分組、順序、名稱和節號都跟 ROADMAP.md 一致。
// 主題完成後加上 done: true，選單就會變成可以點，進度也會跟著更新。
const TOPICS = [
  { group: '認識手機', topics: [
    { slug: 'android-hardware', title: '手機裡的計算機結構：SoC、大小核、快取、DRAM、UFS', ref: '§1.2–1.3、§5.5.5' },
    { slug: 'android-stack', title: '從點一下螢幕到畫面更新：App、系統服務、HAL、Linux 核心', ref: '§2.8' },
  ] },
  { group: '同步', topics: [
    { slug: 'ch08-deadlock', title: '死結', ref: '第 8 章', done: true },
    { slug: 'ch06-race', title: '競爭條件與臨界區、Peterson', ref: '§6.1–6.3', done: true },
    { slug: 'ch06-atomic', title: '硬體支援：記憶體屏障、test-and-set、CAS', ref: '§6.4' },
    { slug: 'ch06-spinlock', title: '自己寫 spinlock：TAS → TTAS → ticket lock，對照核心 qspinlock', ref: '§6.5' },
    { slug: 'ch06-semaphore', title: '號誌與監督程式', ref: '§6.6–6.7' },
    { slug: 'ch06-liveness', title: '活性、優先權反轉、怎麼選鎖', ref: '§6.8–6.9' },
    { slug: 'ch07-classic', title: '生產者消費者、讀者寫者、哲學家', ref: '§7.1' },
    { slug: 'ch07-kernel-sync', title: '核心裡的同步：atomic_t、mutex、irqsave、RCU', ref: '§7.2' },
    { slug: 'ch07-posix', title: 'POSIX 同步：mutex、semaphore、condition variable', ref: '§7.3' },
    { slug: 'android-anr', title: 'Android 實例：主執行緒卡住、鎖競爭與 ANR', ref: '§6.8' },
  ] },
  { group: '行程與系統呼叫', topics: [
    { slug: 'ch02-syscall', title: '系統呼叫從使用者程式進到核心', ref: '§2.3' },
    { slug: 'ch03-process', title: '行程、PCB、context switch，對照 task_struct', ref: '§3.1–3.2' },
    { slug: 'ch03-fork', title: 'fork、exec、wait、殭屍行程', ref: '§3.3' },
    { slug: 'ch03-ipc', title: '行程間通訊：共享記憶體、訊息、pipe、Android Binder', ref: '§3.4–3.8' },
    { slug: 'ch04-threads', title: '執行緒與 clone', ref: '§4.1–4.4、4.6–4.7' },
    { slug: 'android-process', title: 'Android 實例：App 怎麼啟動和被關掉，zygote、前景與背景', ref: '§3.3' },
  ] },
  { group: '排程', topics: [
    { slug: 'ch05-algorithms', title: 'FCFS、SJF、RR、優先權、多層佇列', ref: '§5.1–5.3' },
    { slug: 'ch05-realtime', title: '多核心與即時排程', ref: '§5.4–5.6' },
    { slug: 'ch05-linux', title: 'Linux 排程：課本的 CFS 與 6.6 的 EEVDF', ref: '§5.7、§20.5' },
    { slug: 'android-sched', title: 'Android 實例：滑動為什麼會掉幀，大小核、EAS、uclamp、cpuset', ref: '§5.5.5' },
    { slug: 'android-background', title: 'Android 實例：背景工作何時執行，Doze、wakelock、WorkManager', ref: '§12.4' },
  ] },
  { group: '記憶體', topics: [
    { slug: 'ch09-paging', title: '連續配置與分頁、TLB', ref: '§9.1–9.3' },
    { slug: 'ch09-page-table', title: '多層頁表，x86-64 與 ARMv8', ref: '§9.4–9.7' },
    { slug: 'ch10-demand-paging', title: '需求分頁與 copy-on-write', ref: '§10.1–10.3' },
    { slug: 'ch10-replacement', title: '頁面置換演算法', ref: '§10.4' },
    { slug: 'ch10-thrashing', title: '頁框分配與 thrashing', ref: '§10.5–10.7' },
    { slug: 'ch10-kernel-memory', title: '核心記憶體：buddy 與 slab', ref: '§10.8、§20.6' },
    { slug: 'android-memory', title: 'Android 實例：記憶體不夠時，zram、回收與 lmkd', ref: '§9.5' },
  ] },
  { group: 'I/O 與檔案系統', topics: [
    { slug: 'ch12-io', title: '中斷、輪詢、DMA', ref: '§12.1–12.5' },
    { slug: 'ch11-storage', title: '磁碟排程與 RAID', ref: '§11.1–11.3、11.8' },
    { slug: 'ch13-files', title: '檔案、目錄、權限、mmap', ref: '第 13 章' },
    { slug: 'ch14-fs', title: '檔案系統實作：配置、空間管理、日誌', ref: '§14.1–14.7' },
    { slug: 'ch15-vfs', title: 'VFS：一個 read() 走過哪些層', ref: '§15.1–15.5、§20.7' },
    { slug: 'android-io', title: 'Android 實例：App 卡在 I/O，page cache、fsync、SQLite WAL、F2FS', ref: '官方文件' },
  ] },
  { group: '動手改核心', topics: [
    { slug: 'ch20-modules', title: '開機與核心模組', ref: '§2.9、§20.3' },
  ] },
];
