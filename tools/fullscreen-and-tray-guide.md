# Windows 多屏全屏遮罩、托盘自愈与 OneDrive 统计工程指南

本文档以 **`pomodoro-timer v3.1.5`** 现行源码为基线，按主题沉淀跨项目可复用的 Win32 工程原则与避坑指南。历史版本的阶段性流水、旧部署记录与旧验收日志请查阅 Git 历史；部署边界以 [AGENTS.md](../AGENTS.md) 为最高准则。

> 与其他桌面工具（如 `Blackout`）的边界：当前番茄钟清单为 `asInvoker`、`uiAccess=false`，不含管理员提权或 WMI/DDC/CI 硬件亮度控制能力，不要把其他项目的权限或亮度逻辑误当作本仓库现行实现。

---

## 一、多屏全屏遮罩、任务栏压制与窗口层级

### 1. 屏幕归属与可压制任务栏白名单
- **使用 `HMONITOR` 精确归属，禁止仅凭矩形擦边判断**
  混合 DPI 或多屏紧邻下，矩形相交 / 中心点判断容易把未全屏副屏的 DisplayFusion 任务栏误判到全屏屏幕内，形成 `SW_HIDE ↔ SW_SHOW` 周期闪烁。压制前必须调用 `MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL)` 并与当前已选中全屏显示器的 `HMONITOR` 集合精确比对；显示布局变化后重新枚举。
- **严格白名单，绝不触碰截图工具与宽泛系统类**
  仅压制以下根任务栏类名：
  - `Shell_TrayWnd`（主屏原生任务栏）
  - `Shell_SecondaryTrayWnd`（副屏原生任务栏）
  - `DFTaskbar:` / `DisplayFusionTaskbar:` 根窗口（DisplayFusion 多屏任务栏）
  不要纳入任务栏缩略图、`TXGuiFoundation`（QQ/微信截图画布）或宽泛的 `Windows.UI.Core.CoreWindow`。
- **`EVENT_OBJECT_SHOW` 双重门禁**
  回调内校验 `idObject == OBJID_WINDOW && idChild == CHILDID_SELF`，并同时满足白名单与目标 `HMONITOR` 归属；定时器（250 ms 看门狗 `ID_LAYER_GUARD_TIMER=4008`）作为补充兜底。

### 2. 任务栏异步保护线程（[`taskbar_protection.h`](../taskbar_protection.h)）
- **锁内只换快照，不在主线程或锁内同步等待外部窗口 API**
  隐藏与恢复统一由专用工作线程串行提交 `ShowWindowAsync`。快照包含 `HWND`、PID 与根类名；隐藏失败不得记为“已隐藏”。
- **快速退出重进继承恢复队列**
  未完成的隐藏请求也必须进入恢复路径，避免在外部任务栏无响应时卡死主线程或退出后残留隐藏任务栏。最后一屏普通全屏、预览与强提醒全部退出时，撤除钩子并停止工作线程。

### 3. 强提醒与普通全屏的层级协作（[`strong_reminder.h`](../strong_reminder.h) / [`fullscreen.h`](../fullscreen.h)）
- **防止中间帧黑闪**：每段强提醒只创建一次窗口，缓冲仅随尺寸变化重建，黑白交替只重绘不重排 `Z` 序；所有提醒窗口共享同一次刷新提交的黑白阶段。普通全屏在定时维护、前台事件、首次创建与主动激活时，必须先安排在最下层强提醒及本软件操作窗之后，新建窗口先在隐藏状态排好层级再显示。
- **非抢焦与不注册全局 Esc**：强提醒窗口带 `WS_EX_NOACTIVATE`，`WM_MOUSEACTIVATE` 返回 `MA_NOACTIVATE`，不抢走当前打字焦点；关闭与推进使用鼠标操作（左/中键收起不推进，右键收起并执行主操作），不注册全局 `Esc`。
- **完整降级链路**：强提醒在首个或部分屏幕创建窗口失败时，完整清理已建覆盖窗口并降级为弹窗；该来源弹窗不自动折叠、不被普通全屏或预览遮住，不因无关偏好刷新关闭，切换“关闭”提醒方式才立即收起。

### 4. 辅助窗口临时置顶与显式打开防隐藏
- 颜色、签名、数字输入与统计窗统一通过 `MonitorFromWindow(..., MONITOR_DEFAULTTONULL)` 判断主要归属屏幕：仅主要位于普通全屏选屏时临时置顶，少量跨屏接触不提升整窗。
- 窗口属性记录进入前是否原本置顶，退出全屏、最小化或移出选屏后配对撤销；层级调整统一用 `SWP_NOACTIVATE`，不抢焦点。
- **关闭应用时的预览收尾**：直接销毁全部预览覆盖，不要走“返回原普通全屏”路径，避免残留任务栏保护。
- **防止启动标记隐藏**：当启动器携带 `STARTF_USESHOWWINDOW` + `wShowWindow=SW_HIDE` 时，首次 `ShowWindow(SW_SHOW)` 可能仍不可见；用户显式打开统计窗等辅助窗口后检查 `IsWindowVisible`，必要时补一次显式显示。排查“窗口没出现”时先分清隐藏、遮挡和启动标记。

### 5. `PerMonitorV2` 无边框全屏
- 多屏混合 DPI 下禁用 `Maximized`（易按主屏或 `WorkArea` 裁剪）。使用普通无边框窗体（`Normal + None`）配合 `EnumDisplayMonitors` + `GetMonitorInfo` 获取物理像素 `rcMonitor`，并用 `SetWindowPos` 精确覆盖。

---

## 二、权限、自启、托盘自愈与深色原生菜单

### 1. 权限与自启边界
- 按最小权限原则保持 `asInvoker`、`uiAccess=false`（见[微软执行级别文档](https://learn.microsoft.com/en-us/windows/win32/secbp/running-with-administrator-privileges)），不为显示或任务栏问题擅自改用 `requireAdministrator`。
- 开机自启写入 `HKCU\Software\Microsoft\Windows\CurrentVersion\Run`。临时拉起常驻进程（如部署后 `explorer.exe` 或 `schtasks /IT`）不等同于持久自启验证；若其他项目使用计划任务常驻，需核对电池策略、`ExecutionTimeLimit`、交互令牌与运行级别（见[微软 RunLevel 文档](https://learn.microsoft.com/en-us/windows/win32/taskschd/taskschedulerschema-runlevel-principaltype-element)）。

### 2. 托盘挂载与恢复的四道防线
1. **启动期失败不退出**：首次 `Shell_NotifyIconW(NIM_ADD, ...)` 失败时不得报错退出，启动独立主窗口定时器 `ID_TRAY_RETRY_TIMER`（ID `4007`，`1500ms`）异步补挂；不得与全屏刷新定时器共用 ID。
2. **运行期 `NIM_MODIFY` 失败回退 `NIM_ADD`**：检查返回值，成功取消重试、失败调度重试。
3. **监听 `TaskbarCreated`**：Explorer 重启后自动重挂托盘图标。
4. **单实例唤醒**：命名事件 `PomodoroTimerEvent` 识别已有实例后，向旧主窗口投递 `TaskbarCreated` 并退出；不擅自强杀旧实例，避免双实例并发写盘。

### 3. 托盘图标像素完整性
- 按最终像素尺寸选安全底图：`max(32, ceil(target_size / 16) * 16)`，保证缩到 `16/20/24/32` 时笔画完整。
- `Ⅱ`（等待小前缀/暂停大符号）与 `+`（超时）和数字分开排版；`GdiFlush()` 后直接写入 DIB alpha，避免白色文字生成透明 AND 遮罩。
- 1000 分钟及以上用 `h/d/w/y` 显示近似单位，悬停和全屏保留精确时间。验收必须检查最终缩放后的像素矩阵，不能只看字号计算。

### 4. 原生深色菜单兼容实现（[`dark_mode.h`](../dark_mode.h)）
- `uxtheme.dll` 序号导出属于非公开兼容路径：通过 `RtlGetVersion` 获取 Build，在 17763～18361 调用序号 135 `AllowDarkModeForApp`，≥18362 调用 `SetPreferredAppMode(APP_MODE_ALLOW_DARK)`；窗口创建后调用序号 133 `AllowDarkModeForWindow`。导出缺失或旧系统静默跳过。
- 弹出菜单前临时检测并设置 `SPI_SETMENUDROPALIGNMENT` 避免手写笔左对齐偏移，弹出后还原并检查错误；弹出前设前台窗口，返回后按[微软 TrackPopupMenu 指南](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-trackpopupmenu)投递 `WM_NULL`（`WM_NULL` [不执行操作](https://learn.microsoft.com/en-us/windows/win32/winmsg/wm-null)，不是排空消息队列）。
- 收到 `WM_SETTINGCHANGE` / `WM_THEMECHANGED` 时刷新菜单主题。

### 5. Toast 防漂移与回调寿命
- 右下角无边框 Toast 慎用 `WM_NCLBUTTONDOWN, HTCAPTION` 模拟拖动，以免误拖脱离停靠区；折叠后的窄条点击背景应直接展开。
- 跨原生边界的长期回调（`SetWindowsHookEx`、`SetWinEventHook`）引用寿命必须覆盖注册期；同步枚举回调在调用期内由运行时保护（见[回调封送说明](https://learn.microsoft.com/en-us/dotnet/framework/interop/marshalling-a-delegate-as-a-callback-method)和[原生互操作最佳实践](https://learn.microsoft.com/en-us/dotnet/standard/native-interop/best-practices)）。

---

## 三、计时状态机、单调时钟与交互收口

### 1. 主线程单调时钟与分段步进
- 计时状态仅由主窗口 UI 线程推进，通过 `ID_TIMER_CLOCK`（ID `4005`，名义 `50ms` 心跳）配合 `GetTickCount64()`（见[微软 GetTickCount64 文档](https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-gettickcount64)）计算实际毫秒差。
- 暂停时保存不足一秒的活动余量，恢复时接回且不计暂停耗时；新段或明确输入时间清零余量，未截断的步进保留余量。
- 单次跳变较大（如卡顿或唤醒）时由 `timer_advance_seconds()` 按下一物理微休息刻度切分步进，避免跳过触发点或丢失后续阶段耗时。
- 阶段变更递增 `timer_stage_generation`，所有异步到点通知和模态调时输入框都绑定代际号；执行主操作或提交调时前先同步时钟，过期输入拒绝应用。

### 2. 正交状态模型与动作收敛
- **Mode**（`长番茄钟` / `短番茄钟` / `微休息` / `短休息` / `长休息` / `正计时` / `自定义计时` / `超时正计时`）与 **State**（`未开始` / 运行无后缀 / `已暂停`）正交分离；状态行格式为 `模式名 [ · 状态]`。
- **操作动词收敛**：统一为「开始 / 暂停 / 结束」，暂停菜单为固定勾选项，不再另设「继续」；右键「会话 → 提前完成」仅在长/短番茄运行或暂停且未进入微休息等待/超时时可用，按本轮捕获规则结算一次，左键普通结束仍不计数。
- **完成是瞬态事件，不是驻留状态**：关闭超时时自然到点直接展示下一段待机模式与时长；开启超时时进入 `超时正计时`。暂停优先于结束与超时推进，暂停时点击「开始」只恢复当前计时。

### 3. 「无待机」（`no_idle`）与直接切换
- **启动与手动切换无待机，自然到点绝不自动循环**：开启后，软件启动（含 OneDrive 自动接入完成后的 `timer_apply_startup_state()`）会跳过待机直接开始默认番茄钟，且不生成初始快照；手动结束或提前完成番茄直接开始默认休息，手动结束休息直接开始默认番茄，手动结束微休息直接恢复冻结番茄；独立正计时和自定义计时维持原行为。自然到点仍按超时开关进入超时或停在待机。
- **真正的无中间待机切换**：直接切换目标运行态，不先发布待机画面、不重启主计时器、每块屏幕只刷新一次；由于启停计时不再改写配置，托盘左键和全屏右键在有待机和无待机下均即时响应连续点击，不设点击冷却间隔。

### 4. 自由调时与固定微休息刻度（[`timer_state.h`](../timer_state.h)）
- 取消计时时长、步进和重复提醒间隔的人为上限，仅保留整数秒安全边界 `MAX_TIMER_MINUTES = INT_MAX / 60`（35,791,394 分钟）。
- **微休息刻度模型**：手动修改后的时间视为当前真实剩余时间；微休息以本轮启动时长和间隔为准，向上、向下等间隔排列正数刻度，不重新排刻度，也不记录“已触发历史集合”。
  - 例：初始 45m / 间隔 15m，调至 45m 在 30、15 触发；调至 50m 或 60m 在 45、30、15 触发；调至 70m 在 60、45、30、15 触发。
  - 跳过或直接设到刻度不立即触发；调回刻度上方再次自然经过时重新触发。等待期间主番茄冻结，超时独立累加。
- 启动新会话时捕获 `SessionRules`（微休息、超时、计数开关、长番茄计数），运行中修改供新会话使用；只对当前确实不可执行的操作置灰（由 `timer_setting_locked()` / `timer_can_edit_time()` 与执行端共享）。

### 5. 单步快照、重复提醒与 HUD 布局
- **单步快照（[`timer_snapshot.h`](../timer_snapshot.h)）**：仅存内存、一步撤销、只存值不存句柄；使用动作深度防止内层覆盖外层快照；自然到点（普通完成、进入微休息等待、微休息完成）立即清除快照；恢复前先同步真实时钟，不回退统计与全屏选屏，也不重复结算。
- **重复提醒（[`repeat_reminder.h`](../repeat_reminder.h)）**：仅在用户手动关闭到点弹窗或强提醒后等待 `repeat_reminder_interval_minutes` 分钟（范围 `1..INT_MAX`，默认 5）再次提醒，显示中与折叠/自动折叠不算关闭。程序内部销毁不得启动等待。**超时暂停期间收起提醒并冻结剩余等待时间，恢复后仅等待剩余时间**。撤销/恢复快照会接回已排队提醒的剩余等待（若原提醒仍显示则从恢复时等待完整间隔，若间隔变化则按新间隔重算）；定时器调度失败时显式报错并保留快照重试。
- **模态输入与 HUD 对齐**：数字输入框通过 `DialogBoxParam` + `DWLP_USER` 绑定独立栈上下文，避免嵌套/并发互相覆盖。全屏 HUD 状态行含 `·` 时（`fs_status_layout`）以分隔符中心锚定屏幕横向中心，过宽时等比缩小字号并保持中轴不变。

---

## 四、数据安全、配置恢复与 OneDrive 多设备统计

### 1. 统计状态解耦
- 区分“文件不存在”、“读取失败”和“成功”；任何读取失败或残缺汇总都不得覆盖上次可信快照，也不得作为手动改数/清零的基数。
- 完成记录的落盘提交与显示读回解耦：提交成功后即便读回失败，也严禁自动二次兜底重记。

### 2. 增量缓存与无锁异步扫描（[`statistics_snapshot.h`](../statistics_snapshot.h)）
- **批量元数据枚举**：使用 `GetFileInformationByHandleEx(FileIdBothDirectoryInfo)` 一次性获取目录内 CSV 的 `FileId`、大小、`LastWriteTime` 与 `ChangeTime`（不支持的文件系统回退 `FindFirstFileW`）。
- **O(1) 本地写快路径**：`stats_read_file_entry()` 内直接通过 `GetFileInformationByHandleEx(FileBasicInfo)` 读取 `ChangeTime`（经 `InitOnceExecuteOnce` 线程安全解析），使 `stats_note_local_write()` 零目录枚举即可同步单文件元数据，且紧随其后的扫描 0 读盘命中。
- **三阶段无锁异步扫描**：`ID_MAIN_DAY_SYNC_TIMER`（ID `4001`，每 30 秒）派发工作线程：
  1. 短锁复制轻量元数据快照与 `dir_epoch` / `write_seq`；
  2. **无锁**执行 `flush_cloud_credits_for_dir`、目录枚举与变更文件读取（`ReadFile` + 前后大小/时间复核防读写竞态）；
  3. 短锁复核 `dir_epoch` 与 `write_seq`（切目录直接丢弃旧结果，并发本地写则丢弃并置 `stats_async_rescan` 触发即时跟进扫描），通过 `stats_commit_updates_locked()` 一次性预扩容量后提交。
- **派生汇总与线程安全**：使用 8192 槽哈希表聚合 `YYYYMMDD`；所有工作线程路径使用 `stats_localtime()`（`localtime_s`）；`HeatmapWndProc` 的 `WM_PAINT` **零 CSV 读取、零目录枚举**，仅绘制已发布快照。任意历史日期（含仅昨日变更）变化都会刷新已打开的热力图。
- **双次消失迟滞**：文件在首次完整扫描消失时仅记 `missing_strikes=1` 并保留原贡献、置 `has_missing_grace=1`；连续第二次扫描仍缺失才移出汇总。

### 3. `device.json` 与每台电脑每月独立日志（[`cloud_statistics.h`](../cloud_statistics.h)）
- **本机标识 `device.json`**：位于可执行文件同目录（测试中隔离至 `test_app_dir`），不写入 OneDrive，不加入导出/导入/迁移清单，不写注册表。校验 `machine_hash` 与 `install_dir_hash`；文件丢失、损坏、跨机拷贝或复制到另一安装目录均自动分配新 `device_id`。程序目录只读时回退进程内临时 ID，不阻断 OneDrive 写入。
- **按月独立命名**：完成日志 `pomodoro_log_device_<YYYY-MM>_<device_id>.csv`，修正日志 `pomodoro_log_adjust_<YYYY-MM>_<device_id>.csv`（首次改数才创建）。历史 `pomodoro_log.csv`、旧月归档与 `pomodoro_adjustments.csv` 在 OneDrive 模式下只读，不合并、不重写。
- **校验续写与身份保留**：续写前及原子替换前两次核对卷号、`FileId`、大小与内容哈希；提交前从同卷暂存句柄记录 `BY_HANDLE_FILE_INFORMATION`，即使 `MoveFileExW` 后遇到瞬时读锁也不把标识置零写入 `device.json`。
- **异常另写与缺口保护**：原月度日志缺失、独占锁定、内容被外部改动或替换前发生竞态时，**保留原文件不动**，自动创建带随机后缀的独立日志继续写入，原文件同步回来后自动汇总。若因 `ERROR_FILE_NOT_FOUND` 触发另写，将原文件记入 `gap_month` / `gap_file` 并持久化到 `device.json`；原文件恢复或跨月时自动清除。手动改数/清零检测到未恢复缺口时弹窗二次确认（默认选“否”保留原值；用户明确点“是”后清除缺口标记并继续写入差额），避免永久丢失文件时把当月改数锁死。
- **手动改数顺序**：`timer_correct_today_count()` 先处理缺口确认，再由 `sync_today_count_to_target()` 严格先刷新补写队列，再 `stats_try_today()` 捕获刚消失的文件，最后 `stats_verify_readable_for_edit()` 检查缺失宽限期、活跃月度缺口及所有可见 CSV 可读性。手动改数与清零保持**差额修正逻辑**（另一台电脑晚同步的独立记录到达后正常累加）。
- **离线补写**：OneDrive 目录整体不可写时写入程序旁 `PomodoroPending\*.pending`（含目标目录与原日期），每 30 秒及启动时按唯一名幂等回放并核对内容，跨日补写归入原日期且只计数一次；两处均不可写时明确提示保存失败。

### 4. 配置恢复链与事务导入（[`config_recovery.h`](../config_recovery.h) / [`import_transaction.h`](../import_transaction.h)）
- 配置写入采用“临时文件写全 → 校验 → `MoveFileExW` 重试替换（针对瞬时共享/锁定/拒绝错误指数退避）”。OneDrive 模式下若发现配置已变化或不可读，保留 `*.conflict.json` 副本并提示，禁止用旧内存覆盖云端新配置或用其他设备备份盲目修复暂不可读的主配置。
- 选择 OneDrive 时，若目标已有数据，经用户确认并验证配置与统计完整可读后直接接入，不合并、不改写原文件；本地原数据保留。
- 导入使用真实目录句柄的卷号和文件 ID 拒绝 Junction/Symlink 同源导入，先完整暂存并校验，再提交替换；失败时尽力回滚全部原文件，不因单项清理失败短路。切换目录或导入完成后必须调用 `stats_cache_invalidate()`。

---

## 五、测试沙箱、实机采样与部署规约

### 1. 隔离测试与实机采样
- **API 旁路与离屏桌面**：自动化测试拦截 `SystemParametersInfoW(SPI_SETMENUDROPALIGNMENT)`、`TrackPopupMenuEx` 与低级钩子（直通 `CallNextHookEx`），非 `-Interactive` 模式创建独立 `CreateDesktopW` 离屏桌面；数据、应用目录与机器指纹通过 `test_cloud_root`、`test_app_dir`、`test_machine_fingerprint` 完全隔离，不接触日常数据、注册表与运行实例。
- **实机桌面挂载与像素采样**：`-Interactive` 需要真实交互桌面时，必须在尚未建窗/挂钩的干净线程上核对或挂载 `WinSta0\Default`（见[SetThreadDesktop 文档](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setthreaddesktop)）。Win11 DWM 下直接对屏幕 DC 调用 `GetPixel` 可能返回 `CLR_INVALID`（见[GetPixel 文档](https://learn.microsoft.com/en-us/windows/win32/api/wingdi/nf-wingdi-getpixel)），优先通过兼容内存 DC + `BitBlt` 转发并校验结果有效性。

### 2. 证据分层原则

| 验证层级 | 能支持的结论 | 不能替代的验证 |
| :--- | :--- | :--- |
| 确定性状态/时钟测试 | 微休息刻度、快照、重复提醒、余量、统计汇总 | 物理键鼠、真实时间等待 |
| 隔离 Win32 桌面 | 原生消息、层级顺序、非抢焦样式、异常处理 | DWM 合成视觉、物理显示器热插拔 |
| HICON 最终像素矩阵 | 缩放后笔画完整性、间隙与遮罩 | 第三方托盘缩放与实际多 DPI 混合 |
| 隔离目录基准与双机模拟 | 读盘次数、耗时中位数/p95、差额并发一致性 | 真实两台物理电脑 OneDrive 云端传输延迟 |
| 可见桌面采样（`-Interactive`） | 所测坐标与时段内的真实层级与像素 | 未采样坐标、无限时长无闪烁 |

### 3. 部署与仓库清理规约
- **严禁创建备份**：更新正在使用的程序（如 `D:\pomodoro-timer\pomodoro-timer.exe`）时，严格遵守 [AGENTS.md](../AGENTS.md) —— 仅暂存新版程序并原子替换，禁止备份旧程序、配置或统计；可在内存中对比更新前后 SHA-256。严禁直接运行或照搬 `tools/deploy-v3.0.9.py` 和 `tools/deploy-v3.0.10.py`。
- **平滑停机与脱离终端拉起**：向旧主窗口发送 `WM_CLOSE` 等待退出；新版应通过 `explorer.exe` 或临时交互式计划任务拉起（避免随终端会话回收），并在**独立命令**中复查进程存活、版本与 `WM_NULL` 响应。
- **清理 OneDrive 临时文件**：项目位于 OneDrive 内时，测试结束后清理 `tools/.fullscreen-test/`（使用 `cmd /c rmdir /s /q` 避免跟随目录联接）和 `pomodoro-timer_res.o` 等中间文件，防止同步大量临时测试数据。
