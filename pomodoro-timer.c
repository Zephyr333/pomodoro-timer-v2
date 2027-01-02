#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <windows.h>
#include <limits.h>
#include <shellapi.h>
#include <commdlg.h>
#include <stdlib.h>
#include <shlobj.h>
#include <knownfolders.h>
#include <direct.h>
#include <io.h>
#include <errno.h>
#include <wctype.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <time.h>
#include <mmsystem.h>
#include <tchar.h>

#define ID_MENU_LANGUAGE 301
#define ID_MENU_LANG_EN 302
#define ID_MENU_LANG_HU 303
#define ID_MENU_LANG_DE 304
#define ID_MENU_LANG_IT 305
#define ID_MENU_LANG_ES 306
#define ID_MENU_LANG_FR 307
#define ID_MENU_LANG_RU 308
#define ID_MENU_RESET_COUNT 309
#define ID_MENU_SET_TIME 310
#define ID_MENU_SET_COUNT 311
#define ID_MENU_IDLE_POMODORO 312
#define ID_MENU_IDLE_SHORT_BREAK 313
#define ID_MENU_IDLE_CUSTOM 314
#define ID_MENU_START_CUSTOM 315
#define ID_MENU_REPORT 316
#define ID_MENU_PAUSE_RESUME 317
#define ID_MENU_PLUS_5_MIN 318
#define ID_MENU_MINUS_5_MIN 319
#define ID_MENU_STOP 320
#define ID_MENU_SET_POMODORO_DURATION 321
#define ID_MENU_SET_SHORT_BREAK_DURATION 322
#define ID_MENU_SET_LONG_BREAK_DURATION 323
#define ID_MENU_SET_CUSTOM_DURATION 324
#define ID_MENU_START_CURRENT 325
#define ID_MENU_SET_TOAST_COLLAPSE_SECONDS 326
#define ID_MENU_IMPORT_DATA 327
#define ID_MENU_EXPORT_DATA 328
#define ID_MENU_RESET_DEFAULTS 329
#define ID_MENU_DATA_LOC_DEFAULT 330
#define ID_MENU_DATA_LOC_ONEDRIVE 331
#define ID_MENU_DATA_LOC_CUSTOM 332
#define ID_MENU_IDLE_LONG_BREAK 334
#define ID_MENU_COMPLETION_SOUND 335
#define ID_MENU_SET_TIME_BLOCK 336
#define ID_MENU_START_SHORT_POMODORO 337
#define ID_MENU_SET_SHORT_POMODORO_DURATION 338
#define ID_MENU_DEFAULT_LONG_POMODORO 339
#define ID_MENU_DEFAULT_SHORT_POMODORO 340
#define ID_MENU_DEFAULT_LONG_BREAK 341
#define ID_MENU_DEFAULT_SHORT_BREAK 342
#define ID_MENU_IDLE_SHORT_POMODORO 343
#define ID_MENU_SET_LONG_POMODORO_COUNT 344
#define ID_MENU_START_COUNT_UP 345
#define ID_MENU_IDLE_COUNT_UP 346
#define ID_MENU_ENABLE_OVERTIME 347
#define ID_MENU_ENABLE_POMODORO_COUNT 361
#define ID_MENU_ENABLE_MICRO_BREAK 362
#define ID_MENU_MICRO_INTERVAL 363
#define ID_MENU_MICRO_DURATION 364
#define ID_MENU_MICRO_COLOR 365
#define ID_MENU_REMINDER_OFF 366
#define ID_MENU_REMINDER_POPUP 367
#define ID_MENU_REMINDER_STRONG 368
#define ID_MENU_REPEAT_REMINDER 369
#define ID_MENU_REPEAT_INTERVAL 370
#define ID_MENU_RESTORE_SNAPSHOT 371
#define ID_MENU_NO_IDLE 372
#define ID_MENU_COMPLETE_EARLY 373
#define MAX_TIMER_MINUTES (INT_MAX / 60)
#define ID_REPEAT_REMINDER_TIMER 4009
#define ID_STRONG_REMINDER_TIMER 4006
#define ID_TIMER_CLOCK 4005
#define TOAST_WINDOW_CLASS L"PomodoroToastClass"
#define HEATMAP_WINDOW_CLASS L"PomodoroHeatmapClass"
#define WM_TOAST_NOTIFY (WM_APP + 100)
#define WM_SETTINGS_SAVE_FAILED (WM_APP + 101)
#define WM_STATS_SAVE_FAILED (WM_APP + 112)
#define WM_STATS_READ_FAILED (WM_APP + 113)
#define WM_SETTINGS_RECOVERY_FAILED (WM_APP + 114)
#define WM_STATS_SCAN_DONE (WM_APP + 115)
#define ID_TOAST_ACTION 2001
#define ID_TOAST_CLOSE 2002
#define ID_TOAST_COLLAPSE 2003
#define ID_HEATMAP_PREV 3001
#define ID_HEATMAP_NEXT 3002
#define ID_HEATMAP_TODAY 3003
#define ID_MAIN_DAY_SYNC_TIMER 4001
#define ID_TRAY_RETRY_TIMER 4007
#define ID_LAYER_GUARD_TIMER 4008

// Structure for localized strings
typedef struct {
    WCHAR menu_start_pomodoro[64];
    WCHAR menu_start_break[64];
    WCHAR menu_start_long_break[64];
    WCHAR menu_clock_sound[64];
    WCHAR menu_autostart[64];
    WCHAR menu_show_dialog[64];
    WCHAR menu_settings[64];
    WCHAR menu_language[64];
    WCHAR menu_about[64];
    WCHAR menu_exit[64];
    WCHAR menu_reset_count[64];
    WCHAR tooltip_pomodoro[64];
    WCHAR tooltip_break[64];
    WCHAR settings_title[64];
    WCHAR settings_pomodoro[64];
    WCHAR settings_short_break[64];
    WCHAR settings_long_break[64];
    WCHAR settings_enable_sound[64];
    WCHAR settings_autostart[64];
    WCHAR error_invalid_time[128];
    WCHAR notify_pomodoro_complete[128];
    WCHAR notify_break_complete[128];
    WCHAR notify_long_break_complete[128];
} LANG;

// Language definitions
static LANG lang_en = {
    L"开始长番茄钟",
    L"开始休息",
    L"开始长休息",
    L"时钟音效",
    L"开机启动",
    L"显示完成弹窗",
    L"设置",
    L"语言",
    L"关于",
    L"退出",
    L"重置番茄钟计数",
    L"点击开始长番茄钟",
    L"点击开始休息",
    L"番茄钟设置",
    L"长番茄钟时长(分钟):",
    L"短休息时长(分钟):",
    L"长休息时长(分钟):",
    L"启用时钟音效",
    L"开机启动",
    L"时间输入无效! 请输入合理的正数。",
    L"番茄钟完成!",
    L"休息完成!",
    L"长休息完成!"
};

static LANG lang_hu = {
    L"Pomodoro indítása",
    L"Szünet indítása",
    L"Hosszú szünet indítása",
    L"Óra hang",
    L"Indítás rendszerindításkor",
    L"Befejezési ablak megjelenítése",
    L"Beállítások",
    L"Nyelv",
    L"Névjegy",
    L"Kilépés",
    L"Pomodoro körök törlése",
    L"Kattints egy pomodoro indításához",
    L"Kattints egy szünet indításához",
    L"Pomodoro beállítások",
    L"Pomodoro időtartam (perc):",
    L"Rövid szünet időtartama (perc):",
    L"Hosszú szünet időtartama (perc):",
    L"Óra hang engedélyezése",
    L"Indítás rendszerindításkor",
    L"Érvénytelen időértékek! Pozitívnak és ésszerűnek kell lenniük.",
    L"Pomodoro kész!",
    L"Szünet kész!",
    L"Hosszú szünet kész!"
};

static LANG lang_de = {
    L"Pomodoro starten",
    L"Pause starten",
    L"Lange Pause starten",
    L"Uhrenton",
    L"Beim Systemstart starten",
    L"Abschlussdialog anzeigen",
    L"Einstellungen",
    L"Sprache",
    L"Über",
    L"Beenden",
    L"Pomodoro-Sitzungen zurücksetzen",
    L"Klicken Sie, um einen Pomodoro zu starten",
    L"Klicken Sie, um eine Pause zu starten",
    L"Pomodoro-Einstellungen",
    L"Pomodoro-Dauer (Minuten):",
    L"Kurze Pausendauer (Minuten):",
    L"Lange Pausendauer (Minuten):",
    L"Uhrenton aktivieren",
    L"Beim Systemstart starten",
    L"Ungültige Zeitwerte! Müssen positiv und angemessen sein.",
    L"Pomodoro abgeschlossen!",
    L"Pause abgeschlossen!",
    L"Lange Pause abgeschlossen!"
};

static LANG lang_it = {
    L"Avvia Pomodoro",
    L"Avvia Pausa",
    L"Avvia Pausa Lunga",
    L"Suono Orologio",
    L"Avvia all'Avvio del Sistema",
    L"Mostra dialogo completamento",
    L"Impostazioni",
    L"Lingua",
    L"Info",
    L"Esci",
    L"Reimposta sessioni Pomodoro",
    L"Clicca per avviare un pomodoro",
    L"Clicca per avviare una pausa",
    L"Impostazioni Pomodoro",
    L"Durata pomodoro (minuti):",
    L"Durata pausa breve (minuti):",
    L"Durata pausa lunga (minuti):",
    L"Abilita suono orologio",
    L"Avvia all'avvio del sistema",
    L"Valori temporali non validi! Devono essere positivi e ragionevoli.",
    L"Pomodoro Completato!",
    L"Pausa Completata!",
    L"Pausa Lunga Completata!"
};

static LANG lang_es = {
    L"Iniciar Pomodoro",
    L"Iniciar Descanso",
    L"Iniciar Descanso Largo",
    L"Sonido del Reloj",
    L"Iniciar con el Sistema",
    L"Mostrar diálogo finalización",
    L"Configuración",
    L"Idioma",
    L"Acerca de",
    L"Salir",
    L"Reiniciar sesiones Pomodoro",
    L"Clic para iniciar un pomodoro",
    L"Clic para iniciar un descanso",
    L"Configuración de Pomodoro",
    L"Duración del pomodoro (minutos):",
    L"Duración del descanso corto (minutos):",
    L"Duración del descanso largo (minutos):",
    L"Habilitar sonido del reloj",
    L"Iniciar con el sistema",
    L"¡Valores de tiempo inválidos! Deben ser positivos y razonables.",
    L"¡Pomodoro completado!",
    L"¡Descanso completado!",
    L"¡Descanso largo completado!"
};

static LANG lang_fr = {
    L"Démarrer Pomodoro",
    L"Démarrer Pause",
    L"Démarrer Pause Longue",
    L"Son de l'Horloge",
    L"Démarrer avec le Système",
    L"Afficher dialogue de fin",
    L"Paramètres",
    L"Langue",
    L"À propos",
    L"Quitter",
    L"Réinitialiser sessions Pomodoro",
    L"Cliquez pour démarrer un pomodoro",
    L"Cliquez pour démarrer une pause",
    L"Paramètres Pomodoro",
    L"Durée pomodoro (minutes):",
    L"Durée pause courte (minutes):",
    L"Durée pause longue (minutes):",
    L"Activer le son de l'horloge",
    L"Démarrer avec le système",
    L"Valeurs de temps invalides! Doivent être positives et raisonnables.",
    L"Pomodoro Terminé!",
    L"Pause Terminée!",
    L"Pause Longue Terminée!"
};

static LANG lang_ru = {
    L"Запустить Помодоро",
    L"Запустить Перерыв",
    L"Запустить Длинный Перерыв",
    L"Звук Часов",
    L"Запускать при Старте Системы",
    L"Показывать диалог завершения",
    L"Настройки",
    L"Язык",
    L"О программе",
    L"Выход",
    L"Сбросить сессии Помодоро",
    L"Нажмите для запуска помодоро",
    L"Нажмите для запуска перерыва",
    L"Настройки Помодоро",
    L"Длительность помодоро (минуты):",
    L"Длительность короткого перерыва (минуты):",
    L"Длительность длинного перерыва (минуты):",
    L"Включить звук часов",
    L"Запускать при старте системы",
    L"Недопустимые значения времени! Должны быть положительными и разумными.",
    L"Помодоро завершено!",
    L"Перерыв завершен!",
    L"Длинный перерыв завершен!"
};

static LANG *g_lang = &lang_en;
static HMENU g_hLangMenu = NULL;
static HMENU g_hMenu = NULL;

#define FS_SIGNATURE_CAPACITY 501
#define FS_COLOR_COUNT 7
// Timer settings structure
typedef struct {
    int long_pomodoro_duration;
    int long_pomodoro_count;
    int short_pomodoro_duration;
    int short_break_duration;
    int long_break_duration;
    int custom_duration;
    int adjust_block_minutes;
    int enable_toast_auto_collapse;
    int enable_clock_sound;
    int enable_completion_sound;
    int reminder_mode;
    int default_pomodoro_is_long;
    int default_break_is_long;
    int enable_overtime_count_up;
    int enable_pomodoro_count;
    int fullscreen_colors[FS_COLOR_COUNT];
    int fullscreen_scales[FS_COLOR_COUNT];
    wchar_t fullscreen_fonts[FS_COLOR_COUNT][32];
    int fullscreen_show_text;
    int fullscreen_show_signature;
    int fullscreen_show_mouse_tips;
    wchar_t fullscreen_signature[FS_SIGNATURE_CAPACITY];
    int enable_micro_break;
    int micro_break_interval_minutes;
    int micro_break_duration_minutes;
    int enable_repeat_reminder;
    int repeat_reminder_interval_minutes;
    int no_idle;
} TimerSettings;

typedef enum {
    DATA_LOC_DEFAULT = 0,
    DATA_LOC_ONEDRIVE = 1,
    DATA_LOC_CUSTOM = 2
} DataLocationMode;

typedef enum {
    TIMER_NONE = 0,
    TIMER_LONG_POMODORO = 1,
    TIMER_SHORT_BREAK = 2,
    TIMER_LONG_BREAK = 3,
    TIMER_CUSTOM = 4,
    TIMER_SHORT_POMODORO = 5,
    TIMER_COUNT_UP = 6,
    TIMER_MICRO_BREAK = 7
} TimerMode;

typedef enum {
    IDLE_POMODORO = 0,
    IDLE_BREAK = 1,
    IDLE_CUSTOM = 2,
    IDLE_COUNT_UP = 3
} IdleMode;

typedef struct {
    char date[11];
    int count;
} DayCount;

// Global variables
TimerSettings settings = {90, 2, 45, 5, 15, 10, 5, 10, 0, 1, 1, 1, 0, 1, 1,
    {0x7F8C98, 0x829889, 0x8C86A3, 0xA39182, 0xC79A52, 0xC4B8A8, 0x829889}};
int pomodoro_count = 0;
int is_running = 0;
int is_paused = 0;
int is_in_pomodoro = 0;
int remaining_seconds = 0;
int is_count_up_timer = 0;
int is_overtime = 0;
int overtime_seconds = 0;
TimerMode overtime_source_mode = TIMER_NONE;
TimerMode current_timer_mode = TIMER_NONE;
IdleMode idle_mode = IDLE_POMODORO;
int idle_pomodoro_is_long = 1;
int idle_break_is_long = 0;
NOTIFYICONDATA nid = {0};
/* All timer state is owned by the main window thread, including modal loops. */
static ULONGLONG timer_last_tick;
static unsigned timer_remainder_ms;
static UINT_PTR timer_clock_id;
static int tray_retry_active;
static unsigned timer_stage_generation;
static unsigned toast_stage_generation;
static int notification_reminder_mode;
static unsigned strong_handled_generation;
static unsigned notification_handled_generation;
static TimerMode completed_pending_mode = TIMER_NONE;
typedef enum { MICRO_NONE, MICRO_WAIT_START, MICRO_ACTIVE, MICRO_WAIT_RESUME } MicroPhase;
typedef struct {
    MicroPhase phase;
    TimerMode source;
    int base_seconds, interval_seconds, duration_seconds;
    int frozen_seconds;
} MicroState;
static MicroState micro;
typedef struct { int valid, overtime, count, long_count, initial_seconds; } SessionRules;
static SessionRules session_rules;
int autostart_enabled = 0;
static HICON last_icon = NULL;
static wchar_t last_text[16] = {0};
static int last_dots = -1;
static MicroPhase last_tray_phase;
static int last_tray_paused;
static int last_tray_size;
static int toast_reminder_origin;
static int screenWidth = 0, screenHeight = 0;
static HWND g_hToastWnd = NULL;
static HWND g_main_hwnd = NULL; // main invisible window handle
static int toast_is_pomodoro = 0;
static int toast_is_long_break = 0;
static int toast_completed_mode = TIMER_NONE;
static HWND g_hToastButton = NULL;
static HWND g_hToastCloseButton = NULL;
static HWND g_hToastCollapseButton = NULL;
static int g_toast_collapsed = 0;
static RECT g_toast_expanded_rect = {0};
static HWND g_hHeatmapWnd = NULL;
static UINT g_taskbar_created_message = 0;
static DayCount g_day_counts[4096];
static int g_day_count = 0;
static int g_heatmap_weekTotal = 0;
static int g_heatmap_monthTotal = 0;
static int g_heatmap_yearTotal = 0;
static int g_heatmap_total = 0;
static int g_heatmap_display_year = 0;
static int g_heatmap_display_month = 0;
static int g_heatmap_selected_day = 0;
static wchar_t g_heatmap_info_text[160] = L"点击日历日期可查看当日完成数。";
static int g_clock_loop_playing = 0;
static RECT g_heatmap_day_rects[32];
static int g_heatmap_day_rect_valid[32];
static DataLocationMode g_data_location_mode = DATA_LOC_DEFAULT;
static char g_last_count_sync_date[11] = {0};
static CRITICAL_SECTION g_settings_file_lock;
static int g_settings_lock_ready = 0;
static wchar_t g_data_dir[MAX_PATH] = L"";
static wchar_t g_custom_data_dir[MAX_PATH] = L"";
static wchar_t g_settings_path[MAX_PATH] = L"";
static wchar_t g_settings_tmp_path[MAX_PATH] = L"";
static wchar_t g_settings_bak_path[MAX_PATH] = L"";
static wchar_t g_log_path[MAX_PATH] = L"";
static wchar_t g_adjustments_path[MAX_PATH] = L"";

static int get_visible_dots(int total_count) {
    int dots;
    if (total_count <= 0) return 0;
    dots = total_count % 4;
    return dots == 0 ? 4 : dots;
}

// Resource IDs
#define IDD_SETTINGS 100
#define IDD_ABOUT 101
#define IDC_POMODORO 101
#define IDC_SHORT_BREAK 102
#define IDC_LONG_BREAK 103
#define IDC_OK 104
#define IDC_CANCEL 105
#define IDC_CLOCK_SOUND 106
#define IDC_AUTOSTART 107
#define IDC_WEBSITE 108
#define IDC_COFFEE 109
#define IDD_INPUT 110
#define IDC_INPUT_LABEL 110
#define IDC_INPUT_EDIT 111
#define IDC_LABEL_CUSTOM 204
#define IDC_CUSTOM_TIMER 205
#define IDC_SHORT_POMODORO 220
#define IDC_LABEL_SHORT_POMODORO 221
#define IDC_DEFAULT_LONG_POMODORO 222
#define IDC_DEFAULT_SHORT_POMODORO 223
#define IDC_DEFAULT_SHORT_BREAK 224
#define IDC_DEFAULT_LONG_BREAK 225

// Function prototypes
void load_settings();
int save_settings(void);
void update_tray_icon(HWND hwnd, const wchar_t* text, int dots, int seconds);
void play_resource_sound(const char* resourceName);
int is_autostart_enabled();
void RefreshMenuText(void);
int set_autostart(int enable);
INT_PTR CALLBACK SettingsDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK AboutDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
void ShowSettingsDialog(HWND hwndParent);
void ShowAboutDialog(HWND hwndParent);
void ShowCompletionNotification(HWND hwnd, int completed_mode);
void start_timer(HWND hwnd, int duration_minutes, TimerMode mode);
int record_completed_pomodoros(int completedCount);
void generate_and_open_report(HWND hwnd);
void RegisterHeatmapWindowClass(void);
void ShowHeatmapWindow(HWND hwnd);
LRESULT CALLBACK HeatmapWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL PromptForInteger(HWND hwndParent, const wchar_t* title, const wchar_t* label, int currentValue, int minValue, int maxValue, int* outValue);
INT_PTR CALLBACK InputDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
static int load_heatmap_data(void);
static int get_day_count_value(int year, int month, int day);
static int sync_today_count_to_target(int targetCount);
static void build_data_file_paths(void);
static void load_data_location_from_registry(void);
static int save_data_location_to_registry(void);
static int switch_data_location(HWND hwnd, DataLocationMode mode, const wchar_t* customPath);
static int choose_folder_dialog(HWND owner, const wchar_t* title, wchar_t* outPath, size_t outChars);
static int export_data_to_folder(HWND hwnd);
static int import_data_from_folder(HWND hwnd);
static void repair_settings_recovery_chain(void);
static void reset_defaults_keep_data(void);
static void refresh_timer_icon_by_state(HWND hwnd);
static int cloud_get_missing_monthly_gap(const wchar_t *directory, wchar_t out_file[160]);
static void cloud_clear_missing_monthly_gap(void);
static int flush_cloud_credits(void);
static int stats_try_today(int *value);
static int stats_directory_readable(const wchar_t *directory);
static void stats_cache_invalidate(void);
static int stats_verify_readable_for_edit(const wchar_t *directory);
static void stats_start_async_refresh(HWND hwnd);
static void stats_shutdown_async(void);
static int stats_fallback_credit(int count);
static int stats_has_read_error(void);
static void stats_suppress_read_warning(void);
static int stats_needs_refresh;
static int get_today_count_from_storage(void);
static void refresh_today_count_if_day_changed(HWND hwnd, int forceRefresh);
static void add_day_count(DayCount* days, int* dayCount, const char* date, int delta);
static int parse_pomodoro_log_entry(const char* line, char date[11], int* completedCount);
static int is_pomodoro_mode(TimerMode mode);
static int timer_time_cap(void);
static void clear_count_up_state(void);
static int get_long_pomodoro_duration(void);
static TimerMode get_default_pomodoro_mode(void);
static TimerMode get_default_break_mode(void);

static void close_toast_notification_if_open(void);
static void clear_micro_state(void);
static int timer_session_active(void);
static int timer_can_edit_time(void);
static int timer_setting_locked(int command);
static void timer_sync_clock(HWND hwnd);
static void timer_advance_seconds(HWND hwnd, int elapsed);
static void timer_primary_action(HWND hwnd);
static void snapshot_begin(HWND hwnd);
static void snapshot_end(void);
static void snapshot_clear(void);
static void snapshot_resume_succeeded(void);
static void timer_stop_action(HWND hwnd);
static void timer_refresh_toast(void);
static int sr_active(void);
static void sr_maintain_layer(void);
static HWND sr_bottom_window(void);
static int sr_monitor_covered(HMONITOR monitor);
static void sr_mouse_hint(wchar_t *out, size_t capacity);
static void sr_validate(void);
static void sr_dismiss(int restore);
static void repeat_reminder_cancel(void);
static void repeat_reminder_freeze(ULONGLONG now);
static void repeat_reminder_thaw(ULONGLONG now);
static void repeat_reminder_event(TimerMode source);
static void repeat_reminder_user_closed(unsigned generation);
static void repeat_reminder_preferences_changed(void);
static TimerMode timer_next_mode(TimerMode source);
static void timer_select_idle(void);
static int timer_effective_count(void);
static int timer_effective_overtime(void);
static void load_settings_preserving_runtime(void);
static void timer_apply_live_preferences(void);
static int timer_correct_today_count(HWND hwnd, int count);
#include "timer_ui.h"

static UINT app_get_monitor_dpi(HMONITOR hMon) {
    typedef HRESULT (WINAPI *GetDpiForMonitorFn)(HMONITOR, int, UINT*, UINT*);
    static GetDpiForMonitorFn pfnGetDpiForMonitor = NULL;
    static BOOL resolved = FALSE;
    if (!resolved) {
        HMODULE hShcore = LoadLibraryW(L"Shcore.dll");
        if (hShcore) {
            pfnGetDpiForMonitor = (GetDpiForMonitorFn)(void*)GetProcAddress(hShcore, "GetDpiForMonitor");
        }
        resolved = TRUE;
    }
    if (pfnGetDpiForMonitor && hMon) {
        UINT dx = 0, dy = 0;
        if (SUCCEEDED(pfnGetDpiForMonitor(hMon, 0 /* MDT_EFFECTIVE_DPI */, &dx, &dy)) && dx > 0) {
            return dx;
        }
    }
    return 96;
}

static UINT app_get_window_dpi(HWND hwnd) {
    typedef UINT (WINAPI *GetDpiForWindowFn)(HWND);
    static GetDpiForWindowFn pfnGetDpiForWindow = NULL;
    static BOOL resolved = FALSE;
    if (!resolved) {
        pfnGetDpiForWindow = (GetDpiForWindowFn)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
        resolved = TRUE;
    }
    if (hwnd && pfnGetDpiForWindow) {
        UINT dpi = pfnGetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    HMONITOR hMon = hwnd ? MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST)
                         : MonitorFromPoint((POINT){0, 0}, MONITOR_DEFAULTTOPRIMARY);
    UINT dpi = app_get_monitor_dpi(hMon);
    if (dpi > 0) return dpi;
    return 96;
}

static inline int app_scale(int val, UINT dpi) {
    return MulDiv(val, (int)(dpi ? dpi : 96), 96);
}

static void center_window_on_work_area(HWND hwnd) {
    RECT rect;
    RECT workArea;
    int width;
    int height;
    int x;
    int y;
    POINT ptCursor = {0, 0};
    HMONITOR hMon = NULL;
    MONITORINFO mi = { sizeof(mi) };

    if (!hwnd) return;
    GetWindowRect(hwnd, &rect);
    width = rect.right - rect.left;
    height = rect.bottom - rect.top;

    if (GetCursorPos(&ptCursor)) {
        hMon = MonitorFromPoint(ptCursor, MONITOR_DEFAULTTONEAREST);
    }
    if (!hMon) {
        HWND hParent = GetParent(hwnd);
        if (hParent) {
            hMon = MonitorFromWindow(hParent, MONITOR_DEFAULTTONEAREST);
        }
    }

    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        workArea = mi.rcWork;
    } else if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
        workArea.left = 0;
        workArea.top = 0;
        workArea.right = GetSystemMetrics(SM_CXSCREEN);
        workArea.bottom = GetSystemMetrics(SM_CYSCREEN);
    }

    x = workArea.left + ((workArea.right - workArea.left) - width) / 2;
    y = workArea.top + ((workArea.bottom - workArea.top) - height) / 2;
    if (x < workArea.left) x = workArea.left;
    if (y < workArea.top) y = workArea.top;

    SetWindowPos(hwnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

#include "focus_context.h"
#include "fullscreen.h"
#include "strong_reminder.h"
#include "tray_drag.h"
#include "dark_mode.h"

static int clamp_int(int value, int minValue, int maxValue) {
    if (value < minValue) return minValue;
    if (value > maxValue) return maxValue;
    return value;
}

static void join_path(wchar_t* out, size_t outChars, const wchar_t* dir, const wchar_t* name) {
    if (!out || outChars == 0) return;
    if (!dir || !name) {
        out[0] = L'\0';
        return;
    }
    swprintf(out, outChars, L"%ls\\%ls", dir, name);
}

static void get_module_directory(wchar_t* out, size_t outChars) {
    wchar_t modulePath[MAX_PATH] = L"";
    wchar_t* slash;
    if (!out || outChars == 0) return;
    GetModuleFileNameW(NULL, modulePath, MAX_PATH);
    slash = wcsrchr(modulePath, L'\\');
    if (slash) *slash = L'\0';
    wcsncpy(out, modulePath, outChars - 1);
    out[outChars - 1] = L'\0';
}

#ifdef POMODORO_TEST_IO
static wchar_t test_cloud_root[MAX_PATH];
#endif
static int get_onedrive_directory(wchar_t* out, size_t outChars) {
#ifdef POMODORO_TEST_IO
    if (!test_cloud_root[0]) return 0;
    wcscpy(out,test_cloud_root);
    return 1;
#endif

    DWORD n;
    if (!out || outChars == 0) return 0;
    n = GetEnvironmentVariableW(L"OneDrive", out, (DWORD)outChars);
    if (n > 0 && n < outChars) return 1;

    {
        PWSTR knownPath = NULL;
        // Older MinGW headers omit the Windows SDK's FOLDERID_OneDrive.
        static const GUID oneDriveFolder={0xa52bba46,0xe9e1,0x435f,{0xb3,0xd9,0x28,0xda,0xa6,0x48,0xc0,0xf6}};
        if (SUCCEEDED(SHGetKnownFolderPath(&oneDriveFolder, 0, NULL, &knownPath)) && knownPath) {
            wcsncpy(out, knownPath, outChars - 1);
            out[outChars - 1] = L'\0';
            CoTaskMemFree(knownPath);
            return 1;
        }
    }

    return 0;
}

static void ensure_directory_exists(const wchar_t* dir) {
    if (!dir || !dir[0]) return;
    SHCreateDirectoryExW(NULL, dir, NULL);
}

static void build_data_file_paths(void) {
    join_path(g_settings_path, MAX_PATH, g_data_dir, L"pomodoro_settings.json");
    join_path(g_settings_tmp_path, MAX_PATH, g_data_dir, L"pomodoro_settings.json.tmp");
    join_path(g_settings_bak_path, MAX_PATH, g_data_dir, L"pomodoro_settings.json.bak");
    join_path(g_log_path, MAX_PATH, g_data_dir, L"pomodoro_log.csv");
    join_path(g_adjustments_path, MAX_PATH, g_data_dir, L"pomodoro_adjustments.csv");
}

static int resolve_data_dir_for_mode(DataLocationMode mode, const wchar_t* customPath, wchar_t* outDir, size_t outChars) {
    if (!outDir || outChars == 0) return 0;
    outDir[0] = L'\0';
    if (mode == DATA_LOC_ONEDRIVE) {
        wchar_t oneDriveDir[MAX_PATH] = L"";
        if (get_onedrive_directory(oneDriveDir, MAX_PATH)) {
            if (wcslen(oneDriveDir)+15+72>=outChars || GetFileAttributesW(oneDriveDir)==INVALID_FILE_ATTRIBUTES) return 0;
            join_path(outDir, outChars, oneDriveDir, L"PomodoroTimer");
            return 1;
        }
        return 0;
    } else if (mode == DATA_LOC_CUSTOM && customPath && customPath[0]) {
        wcsncpy(outDir, customPath, outChars - 1);
        outDir[outChars - 1] = L'\0';
        return 1;
    }
    get_module_directory(outDir, outChars);
    return 1;
}

static int save_data_location_to_registry(void) {
#ifdef POMODORO_TEST_IO
    return 1; /* Integration fixtures never write the user registry. */
#else
    HKEY hKey;
    LONG modeResult;
    LONG pathResult;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\PomodoroTimer", 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        DWORD mode = (DWORD)g_data_location_mode;
        modeResult = RegSetValueExW(hKey, L"DataLocationMode", 0, REG_DWORD, (const BYTE*)&mode, sizeof(DWORD));
        pathResult = RegSetValueExW(hKey, L"CustomDataPath", 0, REG_SZ, (const BYTE*)g_custom_data_dir, (DWORD)((wcslen(g_custom_data_dir) + 1) * sizeof(wchar_t)));
        RegCloseKey(hKey);
        return modeResult == ERROR_SUCCESS && pathResult == ERROR_SUCCESS;
    }
    return 0;
#endif
}

static void load_data_location_from_registry(void) {
    HKEY hKey;
    DWORD dataSize;
    DWORD mode;
    g_data_location_mode = DATA_LOC_DEFAULT;
    g_custom_data_dir[0] = L'\0';

    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\PomodoroTimer", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        dataSize = sizeof(DWORD);
        if (RegQueryValueExW(hKey, L"DataLocationMode", NULL, NULL, (LPBYTE)&mode, &dataSize) == ERROR_SUCCESS) {
            if (mode <= DATA_LOC_CUSTOM) g_data_location_mode = (DataLocationMode)mode;
        }

        dataSize = sizeof(g_custom_data_dir);
        RegQueryValueExW(hKey, L"CustomDataPath", NULL, NULL, (LPBYTE)g_custom_data_dir, &dataSize);
        RegCloseKey(hKey);
    }

    if (!resolve_data_dir_for_mode(g_data_location_mode, g_custom_data_dir, g_data_dir, MAX_PATH)) {
        // Preserve the registry choice and avoid writing cloud records to the wrong location.
        MessageBoxW(NULL,L"无法定位原数据目录。本次仅使用程序目录，下次启动会重试原位置。",L"存储位置暂不可用",MB_OK|MB_ICONWARNING);
        g_data_location_mode = DATA_LOC_DEFAULT;
        get_module_directory(g_data_dir, MAX_PATH);
    }
    ensure_directory_exists(g_data_dir);
    build_data_file_paths();
    if (g_data_location_mode!=DATA_LOC_ONEDRIVE) repair_settings_recovery_chain();
}

static int copy_if_exists(const wchar_t* src, const wchar_t* dst) {
    DWORD attr = GetFileAttributesW(src);
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY)) return 1;
    return CopyFileW(src, dst, FALSE) ? 1 : 0;
}

#include "settings_json.h"
#include "config_recovery.h"
static void repair_settings_recovery_chain(void) {
    char bytes[8192];if(g_settings_lock_ready)EnterCriticalSection(&g_settings_file_lock);
    config_recover_read(bytes,sizeof(bytes));
    if(g_settings_lock_ready)LeaveCriticalSection(&g_settings_file_lock);
}

static int directory_has_data_files(const wchar_t* dir) {
    WIN32_FIND_DATAW ffd;
    HANDLE hFind;
    wchar_t path[MAX_PATH];
    wchar_t pattern[MAX_PATH];
    static const wchar_t* names[] = {L"pomodoro_settings.json", L"pomodoro_settings.json.tmp", L"pomodoro_settings.json.bak", L"pomodoro_log.csv", L"pomodoro_adjustments.csv"};
    int i;

    for (i = 0; i < (int)(sizeof(names) / sizeof(names[0])); ++i) {
        DWORD attr;
        join_path(path, MAX_PATH, dir, names[i]);
        attr = GetFileAttributesW(path);
        if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) return 1;
    }

    swprintf(pattern, MAX_PATH, L"%ls\\pomodoro_log_*.csv", dir);
    hFind = FindFirstFileW(pattern, &ffd);
    if (hFind != INVALID_HANDLE_VALUE) {
        FindClose(hFind);
        return 1;
    }
    return 0;
}

static int choose_folder_dialog(HWND owner, const wchar_t* title, wchar_t* outPath, size_t outChars) {
#ifdef POMODORO_TEST_IO
    if (test_io_active) {
        size_t length = wcslen(test_io_root);
        if (wcsncmp(test_io_folder, test_io_root, length) || test_io_folder[length] != L'\\' || wcsstr(test_io_folder,L"..")) return 0;
        wcsncpy(outPath,test_io_folder,outChars-1);outPath[outChars-1]=0;return 1;
    }
#endif
    BROWSEINFOW bi = {0};
    LPITEMIDLIST pidl;
    int ok;
    if (!outPath || outChars == 0) return 0;
    outPath[0] = L'\0';
    bi.hwndOwner = owner;
    bi.lpszTitle = title;
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    pidl = SHBrowseForFolderW(&bi);
    if (!pidl) return 0;
    ok = SHGetPathFromIDListW(pidl, outPath) ? 1 : 0;
    CoTaskMemFree(pidl);
    return ok;
}

#include "import_transaction.h"

// Remove only verified copies from this operation. A concurrently arriving
// cloud file, even one with a matching name, is never part of the rollback.
static int remove_unchanged_copies(const wchar_t *dir,const wchar_t *other,DataManifest *files,int copied) {
    int ok=1;
    for (int i=0;i<copied;i++) {
        wchar_t a[MAX_PATH],b[MAX_PATH];
        if (swprintf(a,MAX_PATH,L"%ls\\%ls",dir,files->names[i])<0 ||
            swprintf(b,MAX_PATH,L"%ls\\%ls",other,files->names[i])<0 ||
            !data_files_equal(a,b) || !DeleteFileW(a)) ok=0;
    }
    return ok;
}

// Probe without repair. Never rewrite an existing destination during adoption.
static char adoption_config[8192];
static int adopting_directory;
static int probe_existing_data(const wchar_t *dir) {
    const wchar_t *names[]={L"pomodoro_settings.json",L"pomodoro_settings.json.tmp",L"pomodoro_settings.json.bak"};
    wchar_t path[MAX_PATH];
    adoption_config[0]=0;
    if (wcslen(dir)+72>=MAX_PATH || !stats_directory_readable(dir)) return 0;
    for (int i=0;i<3;i++) {
        join_path(path,MAX_PATH,dir,names[i]);
        DWORD attr=GetFileAttributesW(path);
        if (attr==INVALID_FILE_ATTRIBUTES) {
            if (GetLastError()!=ERROR_FILE_NOT_FOUND) return 0;
            continue;
        }
        // A locked or invalid primary must not be silently replaced by a stale backup.
        return !(attr&FILE_ATTRIBUTE_DIRECTORY) && config_read_valid(path,adoption_config,sizeof(adoption_config));
    }
    return 1; // Statistics-only directory. Use defaults without creating settings.
}

static int switch_data_location_impl(HWND hwnd, DataLocationMode mode, const wchar_t* customPath) {
    wchar_t targetDir[MAX_PATH];
    wchar_t prevDir[MAX_PATH];
    wchar_t prevCustomDir[MAX_PATH];
    DataLocationMode prevMode = g_data_location_mode;
    int migrated = 0;
    int expected = 0;
    DataManifest files={0};

    if (is_running) {
        MessageBoxW(hwnd, L"请暂停计时后切换数据位置。", L"提示", MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    if (!resolve_data_dir_for_mode(mode, customPath, targetDir, MAX_PATH)) {
        MessageBoxW(hwnd, mode==DATA_LOC_ONEDRIVE ? L"无法定位 OneDrive，请确认客户端已登录并完成初始化。" : L"目标数据位置不可用。", L"错误", MB_OK | MB_ICONERROR);
        return 0;
    }

    if (mode == g_data_location_mode && _wcsicmp(targetDir, g_data_dir) == 0) return 1;

    wcsncpy(prevDir, g_data_dir, MAX_PATH - 1);
    prevDir[MAX_PATH - 1] = L'\0';
    wcsncpy(prevCustomDir, g_custom_data_dir, MAX_PATH - 1);
    prevCustomDir[MAX_PATH - 1] = L'\0';
    ensure_directory_exists(targetDir);
    {
        DWORD targetAttr = GetFileAttributesW(targetDir);
        if (targetAttr == INVALID_FILE_ATTRIBUTES || !(targetAttr & FILE_ATTRIBUTE_DIRECTORY)) {
            MessageBoxW(hwnd, L"无法创建或访问目标数据目录。", L"错误", MB_OK | MB_ICONERROR);
            return 0;
        }
    }
    int different = _wcsicmp(prevDir,targetDir)!=0;
    DataDirectoryId previous_id,target_id;
    if (different && data_directory_id(prevDir,&previous_id) && data_directory_id(targetDir,&target_id) &&
        data_same_id(previous_id,target_id)) different=0;
    DataManifest target={0};
    if (wcslen(targetDir)+72>=MAX_PATH || !data_manifest_read(targetDir,&target)) {
        free(target.names);
        MessageBoxW(hwnd,L"无法完整检查目标目录，请检查路径长度、权限和同步状态。",L"未切换数据位置",MB_OK|MB_ICONWARNING);
        return 0;
    }
    int use_existing = different && target.count!=0;
    free(target.names);
    if (use_existing) {
        if (mode!=DATA_LOC_ONEDRIVE) {
            MessageBoxW(hwnd,L"目标位置已有数据，未执行迁移。请选择空目录。",L"数据位置冲突",MB_OK|MB_ICONWARNING);
            return 0;
        }
        if (MessageBoxW(hwnd,L"OneDrive 中已有番茄钟数据。要直接使用其中的设置和统计吗？\n\n本机原数据会保留，两份记录不会合并。",L"使用 OneDrive 已有数据",MB_YESNO|MB_ICONQUESTION)!=IDYES)
            return 0;
        if (is_running || !probe_existing_data(targetDir)) {
            MessageBoxW(hwnd,L"计时已继续，或 OneDrive 配置、统计暂时无法完整读取。请暂停计时并检查同步状态。原位置保持不变。",L"未切换数据位置",MB_OK|MB_ICONWARNING);
            return 0;
        }
    } else if (different) {
        if (!save_settings()) return 0;
        if (!data_manifest_read(prevDir,&files) || !files.count || is_running) {
            free(files.names);
            MessageBoxW(hwnd,L"原数据暂不可读或计时已继续，未迁移。",L"未切换数据位置",MB_OK|MB_ICONWARNING);
            return 0;
        }
        expected=(int)files.count;
        for (;migrated<expected;migrated++) {
            wchar_t from[MAX_PATH],to[MAX_PATH];
            if (swprintf(from,MAX_PATH,L"%ls\\%ls",prevDir,files.names[migrated])<0 ||
                swprintf(to,MAX_PATH,L"%ls\\%ls",targetDir,files.names[migrated])<0 ||
                !data_copy_verified(from,to,5,0)) break;
        }
        if (migrated!=expected || !probe_existing_data(targetDir)) {
            remove_unchanged_copies(targetDir,prevDir,&files,migrated);
            free(files.names);
            MessageBoxW(hwnd,L"目标目录内容有变化或复制验证失败。当前数据位置保持不变，请检查目标目录。",L"迁移失败",MB_OK|MB_ICONERROR);
            return 0;
        }
    }

    g_data_location_mode = mode;
    if (mode == DATA_LOC_CUSTOM && customPath) {
        wcsncpy(g_custom_data_dir, customPath, MAX_PATH - 1);
        g_custom_data_dir[MAX_PATH - 1] = L'\0';
    }
    wcsncpy(g_data_dir, targetDir, MAX_PATH - 1);
    g_data_dir[MAX_PATH - 1] = L'\0';
    if (!save_data_location_to_registry()) {
        g_data_location_mode = prevMode;
        wcsncpy(g_custom_data_dir, prevCustomDir, MAX_PATH - 1);
        g_custom_data_dir[MAX_PATH - 1] = L'\0';
        wcsncpy(g_data_dir, prevDir, MAX_PATH - 1);
        g_data_dir[MAX_PATH - 1] = L'\0';
        build_data_file_paths();
        remove_unchanged_copies(targetDir,prevDir,&files,migrated);
        free(files.names);
        MessageBoxW(hwnd, L"无法保存新的数据位置，切换已回滚。", L"切换失败", MB_OK | MB_ICONERROR);
        return 0;
    }
    build_data_file_paths();
    stats_cache_invalidate();
    flush_cloud_credits();
    adopting_directory = use_existing;
    load_settings_preserving_runtime();
    adopting_directory = 0;
    pomodoro_count = get_today_count_from_storage();
    refresh_today_count_if_day_changed(hwnd, 1);
    load_heatmap_data();
    if (g_hHeatmapWnd) InvalidateRect(g_hHeatmapWnd, NULL, TRUE);
    refresh_timer_icon_by_state(hwnd);
    if (different) {
        wchar_t okMsg[384];
        if (use_existing) {
            swprintf(okMsg,384,L"已使用 OneDrive 中的设置和统计。原目录数据已保留。\n%ls",targetDir);
        } else if (expected > 0) {
            swprintf(okMsg, 384, L"数据位置已安全切换到:\n%ls\n共迁移 %d/%d 个文件。", targetDir, migrated, expected);
        } else {
            swprintf(okMsg, 384, L"数据位置已切换到:\n%ls\n旧位置无可迁移文件。", targetDir);
        }
        MessageBoxW(hwnd, okMsg, L"提示", MB_OK | MB_ICONINFORMATION);
    }
    if (migrated && mode!=DATA_LOC_ONEDRIVE && prevMode!=DATA_LOC_ONEDRIVE) {
        if (!remove_unchanged_copies(prevDir,targetDir,&files,migrated)) {
            MessageBoxW(hwnd,
                L"新数据位置已经启用，但部分旧文件无法删除。新位置数据完整，旧文件可稍后手动清理。",
                L"旧文件未完全清理", MB_OK | MB_ICONWARNING);
        } else {
            RemoveDirectoryW(prevDir);
        }
    }
    free(files.names);
    return 1;
}

static int export_data_to_folder_impl(HWND hwnd) {
    wchar_t outDir[MAX_PATH];
    wchar_t dst[MAX_PATH];
    wchar_t msg[384];
    WIN32_FIND_DATAW ffd;
    HANDLE hFind;
    wchar_t pattern[MAX_PATH];
    DWORD attr;
    wchar_t srcArchive[MAX_PATH];
    wchar_t dstArchive[MAX_PATH];
    int expected = 0;
    int copied = 0;
    int failed = 0;

    if (!choose_folder_dialog(hwnd, L"选择导出目录", outDir, MAX_PATH)) return 0;
    timer_sync_clock(hwnd);

    join_path(dst, MAX_PATH, outDir, L"pomodoro_settings.json");
    attr = GetFileAttributesW(g_settings_path);
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        expected++;
        if (copy_if_exists(g_settings_path, dst)) {
            copied++;
        } else {
            failed++;
        }
    }

    join_path(dst, MAX_PATH, outDir, L"pomodoro_settings.json.bak");
    attr = GetFileAttributesW(g_settings_bak_path);
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        expected++;
        if (copy_if_exists(g_settings_bak_path, dst)) {
            copied++;
        } else {
            failed++;
        }
    }

    join_path(dst, MAX_PATH, outDir, L"pomodoro_settings.json.tmp");
    attr = GetFileAttributesW(g_settings_tmp_path);
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        expected++;
        if (copy_if_exists(g_settings_tmp_path, dst)) {
            copied++;
        } else {
            failed++;
        }
    }

    attr = GetFileAttributesW(g_log_path);
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        expected++;
        join_path(dst, MAX_PATH, outDir, L"pomodoro_log.csv");
        if (copy_if_exists(g_log_path, dst)) {
            copied++;
        } else {
            failed++;
        }
    }

    attr = GetFileAttributesW(g_adjustments_path);
    if (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
        expected++;
        join_path(dst, MAX_PATH, outDir, L"pomodoro_adjustments.csv");
        if (copy_if_exists(g_adjustments_path, dst)) {
            copied++;
        } else {
            failed++;
        }
    }

    swprintf(pattern, MAX_PATH, L"%ls\\pomodoro_log_*.csv", g_data_dir);
    hFind = FindFirstFileW(pattern, &ffd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            swprintf(srcArchive, MAX_PATH, L"%ls\\%ls", g_data_dir, ffd.cFileName);
            swprintf(dstArchive, MAX_PATH, L"%ls\\%ls", outDir, ffd.cFileName);
            expected++;
            if (CopyFileW(srcArchive, dstArchive, FALSE)) {
                copied++;
            } else {
                failed++;
            }
        } while (FindNextFileW(hFind, &ffd));
        FindClose(hFind);
    }

    if (expected == 0) {
        MessageBoxW(hwnd, L"导出完成：未发现可导出的数据文件。", L"提示", MB_OK | MB_ICONINFORMATION);
    } else if (failed > 0) {
        swprintf(msg, 384, L"导出完成：成功 %d/%d，失败 %d。", copied, expected, failed);
        MessageBoxW(hwnd, msg, L"提示", MB_OK | MB_ICONWARNING);
    } else {
        swprintf(msg, 384, L"导出完成：成功 %d/%d。", copied, expected);
        MessageBoxW(hwnd, msg, L"提示", MB_OK | MB_ICONINFORMATION);
    }
    return 1;
}

static int data_operation_busy;
static int data_operation_begin(HWND hwnd) {
    if(data_operation_busy){MessageBoxW(hwnd,L"当前数据操作尚未结束，请完成后再进行其他数据操作。",L"提示",MB_OK|MB_ICONINFORMATION);return 0;}
    if (!flush_cloud_credits()) {
        MessageBoxW(hwnd,L"仍有本机完成记录等待同步。请恢复 OneDrive 目录访问后再操作。",L"统计待同步",MB_OK|MB_ICONWARNING);
        return 0;
    }
    data_operation_busy=1;return 1;
}
static int import_data_from_folder(HWND hwnd) {
    if(!data_operation_begin(hwnd))return 0;int ok=data_import_transaction(hwnd);data_operation_busy=0;return ok;
}
static int export_data_to_folder(HWND hwnd) {
    if(!data_operation_begin(hwnd))return 0;int ok=export_data_to_folder_impl(hwnd);data_operation_busy=0;return ok;
}
static int switch_data_location(HWND hwnd,DataLocationMode mode,const wchar_t *path) {
    if(!data_operation_begin(hwnd))return 0;int ok=switch_data_location_impl(hwnd,mode,path);data_operation_busy=0;return ok;
}

static void reset_defaults_keep_data(void) {
    settings.long_pomodoro_duration = 90;
    settings.long_pomodoro_count = 2;
    settings.short_pomodoro_duration = 45;
    settings.short_break_duration = 5;
    settings.long_break_duration = 15;
    settings.custom_duration = 10;
    settings.adjust_block_minutes = 5;
    settings.enable_toast_auto_collapse = 1;
    settings.enable_clock_sound = 0;
    settings.enable_completion_sound = 1;
    settings.reminder_mode = 1;
    settings.default_pomodoro_is_long = 1;
    settings.default_break_is_long = 0;
    settings.enable_overtime_count_up = 1;
    settings.no_idle = 0;
    settings.enable_micro_break = 0;
    settings.micro_break_interval_minutes = 15;
    settings.micro_break_duration_minutes = 1;
    settings.enable_repeat_reminder = 1;
    settings.repeat_reminder_interval_minutes = 5;
    settings.enable_pomodoro_count = 1;
    memcpy(settings.fullscreen_colors, fs_default_colors, sizeof(fs_default_colors));
    memcpy(settings.fullscreen_scales, fs_default_scales, sizeof(fs_default_scales));
    {
        int i;
        for (i = 0; i < FS_COLOR_COUNT; ++i) wcscpy(settings.fullscreen_fonts[i], fs_default_fonts[i]);
    }
    settings.fullscreen_show_text = 1;
    settings.fullscreen_show_signature = 1;
    settings.fullscreen_show_mouse_tips = 1;
    settings.fullscreen_signature[0] = 0;

}

// Initialize system metrics for dialog positioning
void init_system_metrics() {
    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight = GetSystemMetrics(SM_CYSCREEN);
}

typedef struct { const wchar_t *title,*label; int initial,minimum,maximum,result; } IntegerInputContext;

static int parse_input_integer(const wchar_t *text,int minimum,int maximum,int *result) {
    wchar_t *end;const wchar_t *begin=text;
    while(iswspace(*begin))++begin;
    if(!*begin)return 0;
    errno=0;LONGLONG value=wcstoll(begin,&end,10);
    if(end==begin || errno==ERANGE || value<INT_MIN || value>INT_MAX)return 0;
    while(iswspace(*end))++end;
    if(*end || value<minimum || value>maximum)return 0;
    *result=(int)value;return 1;
}

INT_PTR CALLBACK InputDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    IntegerInputContext *input=(IntegerInputContext*)GetWindowLongPtrW(hwndDlg,DWLP_USER);
    switch (uMsg) {
        case WM_WINDOWPOSCHANGED:
            if(lParam && ((((WINDOWPOS*)lParam)->flags&SWP_SHOWWINDOW) || !(((WINDOWPOS*)lParam)->flags&SWP_NOMOVE)) && fs_active)PostMessageW(g_main_hwnd,WM_FS_MAINTAIN_LAYER,1,0);
            return FALSE;
        case WM_INITDIALOG: {
            wchar_t buf[32];
            input=(IntegerInputContext*)lParam;if(!input){EndDialog(hwndDlg,IDCANCEL);return TRUE;}
            SetWindowLongPtrW(hwndDlg,DWLP_USER,(LONG_PTR)input);
            SetWindowTextW(hwndDlg, input->title);
            SetDlgItemTextW(hwndDlg, IDC_INPUT_LABEL, input->label);
            SetDlgItemTextW(hwndDlg, IDOK, L"确定");
            SetDlgItemTextW(hwndDlg, IDCANCEL, L"取消");
            _itow(input->initial, buf, 10);
            SetDlgItemTextW(hwndDlg, IDC_INPUT_EDIT, buf);
            center_window_on_work_area(hwndDlg);
            fs_prepare_aux_window(hwndDlg);
            return TRUE;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                wchar_t buf[64];int value;
                if(GetWindowTextLengthW(GetDlgItem(hwndDlg,IDC_INPUT_EDIT))>=64) {
                    MessageBoxW(hwndDlg,L"输入过长，请输入完整整数。",L"错误",MB_OK|MB_ICONERROR);return TRUE;
                }
                GetDlgItemTextW(hwndDlg,IDC_INPUT_EDIT,buf,64);
                if(!parse_input_integer(buf,input->minimum,input->maximum,&value)) {
                    MessageBoxW(hwndDlg,L"请输入允许范围内的完整整数。",L"错误",MB_OK|MB_ICONERROR);return TRUE;
                }
                input->result = value;
                EndDialog(hwndDlg, IDOK);
                return TRUE;
            }
            if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwndDlg, IDCANCEL);
                return TRUE;
            }
            break;
        case WM_CLOSE:
            EndDialog(hwndDlg, IDCANCEL);
            return TRUE;
    }
    return FALSE;
}

BOOL PromptForInteger(HWND hwndParent, const wchar_t* title, const wchar_t* label, int currentValue, int minValue, int maxValue, int* outValue) {
    IntegerInputContext input={title,label,currentValue,minValue,maxValue,currentValue};
    INT_PTR result=DialogBoxParamW(GetModuleHandle(NULL),MAKEINTRESOURCE(IDD_INPUT),hwndParent,InputDlgProc,(LPARAM)&input);
    if(result==IDOK){*outValue=input.result;return TRUE;}return FALSE;
}

// Sets the application language and refreshes the UI
void SetLanguage(LANG *newLang) {
    g_lang = newLang;
    RefreshMenuText();
}

// Saves the selected language to the registry
void SaveLanguageSelectionToRegistry(void) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\PomodoroTimer", 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        DWORD langId = g_lang == &lang_en ? ID_MENU_LANG_EN :
                      g_lang == &lang_hu ? ID_MENU_LANG_HU :
                      g_lang == &lang_de ? ID_MENU_LANG_DE :
                      g_lang == &lang_it ? ID_MENU_LANG_IT :
                      g_lang == &lang_es ? ID_MENU_LANG_ES :
                      g_lang == &lang_fr ? ID_MENU_LANG_FR : ID_MENU_LANG_RU;
        RegSetValueExW(hKey, L"Language", 0, REG_DWORD, (const BYTE *)&langId, sizeof(DWORD));
        RegCloseKey(hKey);
    }
}

// Loads the selected language from the registry
BOOL LoadLanguageSelectionFromRegistry(void) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\PomodoroTimer", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD langId, dataSize = sizeof(DWORD);
        if (RegQueryValueExW(hKey, L"Language", NULL, NULL, (LPBYTE)&langId, &dataSize) == ERROR_SUCCESS) {
            switch (langId) {
                case ID_MENU_LANG_EN: g_lang = &lang_en; break;
                case ID_MENU_LANG_HU: g_lang = &lang_hu; break;
                case ID_MENU_LANG_DE: g_lang = &lang_de; break;
                case ID_MENU_LANG_IT: g_lang = &lang_it; break;
                case ID_MENU_LANG_ES: g_lang = &lang_es; break;
                case ID_MENU_LANG_FR: g_lang = &lang_fr; break;
                case ID_MENU_LANG_RU: g_lang = &lang_ru; break;
                default: g_lang = &lang_en; break;
            }
            RegCloseKey(hKey);
            return TRUE;
        }
        RegCloseKey(hKey);
    }
    return FALSE;
}

// Refreshes menu text with current language
void RefreshMenuText(void) {
    if (!g_hMenu) return;
    
    ModifyMenu(g_hMenu, 1, MF_BYCOMMAND | MF_STRING, 1, g_lang->menu_start_pomodoro);
    ModifyMenu(g_hMenu, 2, MF_BYCOMMAND | MF_STRING, 2, g_lang->menu_start_break);
    ModifyMenu(g_hMenu, 3, MF_BYCOMMAND | MF_STRING, 3, g_lang->menu_start_long_break);
    ModifyMenu(g_hMenu, 4, MF_BYCOMMAND | MF_STRING | (settings.enable_clock_sound ? MF_CHECKED : 0), 4, g_lang->menu_clock_sound);
    ModifyMenu(g_hMenu, 5, MF_BYCOMMAND | MF_STRING | (autostart_enabled ? MF_CHECKED : 0), 5, g_lang->menu_autostart);
    /* Reminder radio items use fixed Chinese labels in the tray menu. */
    ModifyMenu(g_hMenu, 6, MF_BYCOMMAND | MF_STRING, 6, g_lang->menu_settings);
    ModifyMenu(g_hMenu, 7, MF_BYCOMMAND | MF_STRING, 7, g_lang->menu_about);
    ModifyMenu(g_hMenu, ID_MENU_RESET_COUNT, MF_BYCOMMAND | MF_STRING, ID_MENU_RESET_COUNT, g_lang->menu_reset_count);
    ModifyMenu(g_hMenu, 8, MF_BYCOMMAND | MF_STRING, 8, g_lang->menu_exit);

    if (g_hLangMenu) {
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_EN, MF_BYCOMMAND | (g_lang == &lang_en ? MF_CHECKED : MF_UNCHECKED));
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_HU, MF_BYCOMMAND | (g_lang == &lang_hu ? MF_CHECKED : MF_UNCHECKED));
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_DE, MF_BYCOMMAND | (g_lang == &lang_de ? MF_CHECKED : MF_UNCHECKED));
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_IT, MF_BYCOMMAND | (g_lang == &lang_it ? MF_CHECKED : MF_UNCHECKED));
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_ES, MF_BYCOMMAND | (g_lang == &lang_es ? MF_CHECKED : MF_UNCHECKED));
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_FR, MF_BYCOMMAND | (g_lang == &lang_fr ? MF_CHECKED : MF_UNCHECKED));
        CheckMenuItem(g_hLangMenu, ID_MENU_LANG_RU, MF_BYCOMMAND | (g_lang == &lang_ru ? MF_CHECKED : MF_UNCHECKED));
    }
}

static HFONT tray_font(int height) {
    return CreateFontW(height,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH|FF_SWISS,L"Arial");
}
static int tray_ink_width(HDC dc,const wchar_t *text,SIZE *size,int *left) {
    ABC first,last;int right=0;size_t length=wcslen(text);*left=0;
    GetTextExtentPoint32W(dc,text,(int)length,size);
    if(length && GetCharABCWidthsW(dc,text[0],text[0],&first))*left=max(0,first.abcA);
    if(length && GetCharABCWidthsW(dc,text[length-1],text[length-1],&last))right=max(0,last.abcC);
    return max(1,size->cx-*left-right);
}
#ifdef POMODORO_TEST_IO
static int test_tray_digit_height,test_tray_prefix_height;
#endif
static int tray_icon_size(void) {
    HWND taskbar=FindWindowW(L"Shell_TrayWnd",NULL);
    UINT dpi=app_get_window_dpi(taskbar);
    typedef int (WINAPI *MetricsForDpi)(int,UINT);
    MetricsForDpi metrics=(MetricsForDpi)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),"GetSystemMetricsForDpi");
    int size=metrics?metrics(SM_CXSMICON,dpi):MulDiv(16,(int)dpi,96);
    return max(16,size);
}
#ifdef POMODORO_TEST_IO
static int test_tray_size_override;
static RECT test_tray_prefix_rect;
#endif
static int draw_tray_text(HDC dc,const wchar_t *text,int extent) {
    wchar_t prefix=0;const wchar_t *digits=text;
    if((text[0]==L'Ⅱ'||text[0]==L'+') && text[1]>=L'0' && text[1]<=L'9'){prefix=text[0];digits=text+1;}
    size_t length=wcslen(digits);int height=MulDiv(length>=4?15:length==3?20:27,extent,32);
    /* Pixel-aligned bars: a complete stroke, a complete gap, a complete stroke. */
    int stroke=max(1,extent/16),prefix_width=prefix?3*stroke:0,gap=prefix?stroke:0;
    HFONT body=NULL;HGDIOBJ original=GetCurrentObject(dc,OBJ_FONT);SIZE size={0};int left=0,width=0;
    for(;;) {
        body=tray_font(height);if(!body)break;SelectObject(dc,body);
        width=tray_ink_width(dc,digits,&size,&left);
        if(width+prefix_width+gap<=extent || height<=4) {
            int x=max(0,(extent-width-prefix_width-gap)/2),y=(extent-size.cy)/2-max(1,extent/16);
            int prefix_height=prefix?max(5*stroke,MulDiv(height,40,100)):0;
            SetTextColor(dc,RGB(255,255,255));SetBkMode(dc,TRANSPARENT);
            if(prefix) {
                int top=max(0,y+(size.cy-prefix_height)/2);RECT r;
                if(prefix==L'Ⅱ') {
                    r=(RECT){x,top,x+stroke,top+prefix_height};FillRect(dc,&r,(HBRUSH)GetStockObject(WHITE_BRUSH));
                    r=(RECT){x+2*stroke,top,x+3*stroke,top+prefix_height};FillRect(dc,&r,(HBRUSH)GetStockObject(WHITE_BRUSH));
                } else {
                    r=(RECT){x+stroke,top,x+2*stroke,top+prefix_height};FillRect(dc,&r,(HBRUSH)GetStockObject(WHITE_BRUSH));
                    int cross=top+(prefix_height-stroke)/2;
                    r=(RECT){x,cross,x+3*stroke,cross+stroke};FillRect(dc,&r,(HBRUSH)GetStockObject(WHITE_BRUSH));
                }
#ifdef POMODORO_TEST_IO
                test_tray_prefix_rect=(RECT){x,top,x+prefix_width,top+prefix_height};
#endif
                x+=prefix_width+gap;
            }
            if(!wcscmp(text,L"\u25BA"))x+=max(1,extent/16);
            TextOutW(dc,x-left,y,digits,(int)length);
#ifdef POMODORO_TEST_IO
            test_tray_digit_height=height;test_tray_prefix_height=prefix_height;
#endif
            SelectObject(dc,original);DeleteObject(body);return 1;
        }
        SelectObject(dc,original);DeleteObject(body);body=NULL;--height;
    }
    SelectObject(dc,original);if(body)DeleteObject(body);return 0;
}

// Create dynamic tray icon with text and dots
HICON create_tray_icon(const wchar_t* text, int dots) {
    int visible_dots = timer_effective_count() ? get_visible_dots(dots) : 0;
    int target_size=tray_icon_size();
#ifdef POMODORO_TEST_IO
    if(test_tray_size_override)target_size=test_tray_size_override;
#endif
    /* A 16px grid with at least two source pixels per stroke survives every
       common final tray size. 20/24px intermediate HICONs could lose strokes. */
    int extent=max(32,((target_size+15)/16)*16);
    HDC hdc = NULL;
    HDC hdcMask = NULL;
    HBITMAP hBitmap = NULL;
    HBITMAP hMask = NULL;
    HGDIOBJ oldBitmap = NULL;
    HGDIOBJ oldMaskBitmap = NULL;
    HGDIOBJ oldBrush = NULL;
    HBRUSH bgBrush = NULL;
    HBRUSH dotBrush = NULL;
    HICON hIcon = NULL;
    void* bits = NULL;

    // Return cached icon if nothing has changed
    if (last_icon && wcscmp(text, last_text) == 0 && visible_dots == last_dots && last_tray_phase == micro.phase && last_tray_paused == is_paused && last_tray_size==target_size) {
        return last_icon;
    }

    // Clean up previous icon
    if (last_icon) {
        DestroyIcon(last_icon);
        last_icon = NULL;
    }

    // Create device context and bitmap
    hdc = CreateCompatibleDC(NULL);
    if (!hdc) goto cleanup;

    BITMAPINFO bmi = {0};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = extent;
    bmi.bmiHeader.biHeight = -extent;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    hBitmap = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!hBitmap || !bits) goto cleanup;
    oldBitmap = SelectObject(hdc, hBitmap);
    if (!oldBitmap || oldBitmap == HGDI_ERROR) {
        oldBitmap = NULL;
        goto cleanup;
    }

    // Draw background (dark red)
    bgBrush = CreateSolidBrush(RGB(139, 0, 0));
    if (!bgBrush) goto cleanup;
    RECT rect = {0, 0, extent, extent};
    FillRect(hdc, &rect, bgBrush);
    DeleteObject(bgBrush);
    bgBrush = NULL;

    if(!draw_tray_text(hdc,text,extent))goto cleanup;

    // Draw progress dots (light green)
    dotBrush = CreateSolidBrush(RGB(144, 238, 144));
    if (!dotBrush) goto cleanup;
    oldBrush = SelectObject(hdc, dotBrush);
    if (!oldBrush || oldBrush == HGDI_ERROR) {
        oldBrush = NULL;
        goto cleanup;
    }
    for (int i = 0; i < visible_dots; i++) {
        int dotX = MulDiv(4+i*8,extent,32),dotY=MulDiv(30,extent,32);
        int radius=max(1,MulDiv(3,extent,32));
        Ellipse(hdc,dotX-radius,dotY-radius,min(extent,dotX+radius),min(extent,dotY+radius));
    }
    SelectObject(hdc, oldBrush);
    oldBrush = NULL;
    DeleteObject(dotBrush);
    dotBrush = NULL;

    /* An opaque monochrome AND mask and explicit alpha preserve every white stroke.
       Do not derive the mask from white text (which would mark it transparent). */
    GdiFlush(); /* Finish GDI writes before touching DIB alpha directly. */
    for(int pixel=0;pixel<extent*extent;++pixel)((DWORD*)bits)[pixel]|=0xff000000u;
    hMask=CreateBitmap(extent,extent,1,1,NULL);
    hdcMask=CreateCompatibleDC(hdc);
    if(!hMask || !hdcMask)goto cleanup;
    oldMaskBitmap=SelectObject(hdcMask,hMask);
    if(!oldMaskBitmap || oldMaskBitmap==HGDI_ERROR){oldMaskBitmap=NULL;goto cleanup;}
    PatBlt(hdcMask,0,0,extent,extent,BLACKNESS);

    // Create icon
    ICONINFO iconInfo = {0};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmColor = hBitmap;
    iconInfo.hbmMask = hMask;
    hIcon = CreateIconIndirect(&iconInfo);

cleanup:
    if (oldBrush && hdc) SelectObject(hdc, oldBrush);
    if (oldMaskBitmap && hdcMask) SelectObject(hdcMask, oldMaskBitmap);
    if (oldBitmap && hdc) SelectObject(hdc, oldBitmap);
    if (dotBrush) DeleteObject(dotBrush);
    if (bgBrush) DeleteObject(bgBrush);
    if (hdcMask) DeleteDC(hdcMask);
    if (hdc) DeleteDC(hdc);
    if (hBitmap) DeleteObject(hBitmap);
    if (hMask) DeleteObject(hMask);

    if (!hIcon) {
        hIcon = CopyIcon(LoadIconW(NULL, IDI_APPLICATION));
    }

    // Cache for later
    last_icon = hIcon;
    wcscpy(last_text, text);
    last_dots = visible_dots;
    last_tray_phase = micro.phase; last_tray_paused = is_paused; last_tray_size=target_size;

    return hIcon;
}

static void tray_cancel_retry(HWND hwnd) {
    KillTimer(hwnd,ID_TRAY_RETRY_TIMER);tray_retry_active=0;
}
static void tray_schedule_retry(HWND hwnd) {
    if(!tray_retry_active)tray_retry_active=SetTimer(hwnd,ID_TRAY_RETRY_TIMER,1500,NULL)!=0;
}

// Update system tray icon and tooltip
void update_tray_icon(HWND hwnd, const wchar_t* text, int dots, int seconds) {
    wchar_t tooltip[128];
    (void)hwnd;
    FullscreenView view;
    fs_read_timer_view(&view);
    if ((micro.phase==MICRO_WAIT_START || micro.phase==MICRO_WAIT_RESUME) &&
        (is_overtime || timer_ui_resolve().mode!=micro.source)) {
        wchar_t frozen[32];fs_format_time(frozen,32,micro.frozen_seconds,0);
        swprintf(tooltip,128,L"%ls %ls\n%ls %ls",view.status,view.time,timer_mode_name(micro.source),frozen);
    } else swprintf(tooltip, 128, L"%ls %ls", view.status, view.time);
    (void)seconds;
    wcsncpy(nid.szTip, tooltip, sizeof(nid.szTip)/sizeof(nid.szTip[0]) - 1);
    nid.szTip[sizeof(nid.szTip)/sizeof(nid.szTip[0]) - 1] = L'\0';

    nid.hIcon = create_tray_icon(text, dots);
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    int published=Shell_NotifyIconW(NIM_MODIFY,&nid);
    if(!published)published=Shell_NotifyIconW(NIM_ADD,&nid);
    if(published)tray_cancel_retry(hwnd);else tray_schedule_retry(hwnd);
}

static int play_resource_sound_ex(const char* resourceName, DWORD flags) {
    HRSRC hRes = FindResourceA(NULL, resourceName, "WAV");
    if (!hRes) return 0;

    HGLOBAL hData = LoadResource(NULL, hRes);
    if (!hData) return 0;

    LPVOID pData = LockResource(hData);
    if (!pData) return 0;

    return PlaySoundA((LPCSTR)pData, NULL, flags | SND_MEMORY) ? 1 : 0;
}

static void stop_clock_loop_sound(void) {
    if (g_clock_loop_playing) {
        PlaySoundA(NULL, NULL, 0);
        g_clock_loop_playing = 0;
    }
}

static void start_clock_loop_sound(void) {
    if (g_clock_loop_playing || !settings.enable_clock_sound || !is_running || is_overtime) return;

    if (!play_resource_sound_ex("CLOCK_WAV", SND_ASYNC | SND_LOOP)) {
        if (PlaySoundW(L"clock.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP)) {
            g_clock_loop_playing = 1;
        }
    } else {
        g_clock_loop_playing = 1;
    }
}

static void stop_timer_clock(void) {
    if(is_running && timer_clock_id) timer_remainder_ms=(unsigned)((GetTickCount64()-timer_last_tick)%1000);
    if (timer_clock_id) KillTimer(g_main_hwnd, ID_TIMER_CLOCK);
    timer_clock_id = 0;
    is_running = 0;
    stop_clock_loop_sound();
}

static int launch_timer_clock(HWND hwnd) {
    timer_last_tick = GetTickCount64()-timer_remainder_ms;
    timer_clock_id = SetTimer(hwnd, ID_TIMER_CLOCK, 50, NULL);
    if (timer_clock_id) { start_clock_loop_sound(); return 1; }
    is_running = 0;
    is_paused = 1; /* Retain the real time and frozen context for a retry. */
    stop_clock_loop_sound();
    MessageBoxW(hwnd, L"无法启动计时，时间已保留。", L"启动失败", MB_OK | MB_ICONERROR);
    return 0;
}

// A running segment can hand its periodic wake-up and ticking sound directly
// to the next one. Only the next segment's elapsed-time origin changes.
static void begin_segment_clock(HWND hwnd) {
    timer_remainder_ms = 0;
    is_paused = 0;
    is_running = 1;
    if (!timer_clock_id) {
        launch_timer_clock(hwnd);
        return;
    }
    timer_last_tick = GetTickCount64();
    if (settings.enable_clock_sound) start_clock_loop_sound();
    else stop_clock_loop_sound();
}

static int is_pomodoro_mode(TimerMode mode) {
    return mode == TIMER_LONG_POMODORO || mode == TIMER_SHORT_POMODORO;
}

static int get_long_pomodoro_duration(void) {
    return settings.long_pomodoro_duration;
}

static TimerMode get_default_pomodoro_mode(void) {
    return settings.default_pomodoro_is_long ? TIMER_LONG_POMODORO : TIMER_SHORT_POMODORO;
}

static TimerMode get_default_break_mode(void) {
    return settings.default_break_is_long ? TIMER_LONG_BREAK : TIMER_SHORT_BREAK;
}

static void clear_count_up_state(void) {
    is_count_up_timer = 0;
}

static int toast_auto_collapse_enabled(void) {
    return toast_reminder_origin==1 && settings.reminder_mode==1 && settings.enable_toast_auto_collapse;
}
static void toast_update_auto_collapse(void) {
    if(!g_hToastWnd) return;
    KillTimer(g_hToastWnd,1);
    if(toast_auto_collapse_enabled() && !g_toast_collapsed) SetTimer(g_hToastWnd,1,10000,NULL);
}

static void close_toast_notification_if_open(void) {
    if (g_hToastWnd) {
        DestroyWindow(g_hToastWnd);
        g_hToastWnd = NULL;
    }
}

static void clear_overtime_state(void) {
    if (is_overtime) {
        close_toast_notification_if_open();
    }
    is_overtime = 0;
    overtime_seconds = 0;
    overtime_source_mode = TIMER_NONE;
}

static int timer_time_cap(void) { return INT_MAX; }

static void set_idle_mode_after_manual_stop(void) {
    TimerMode effective_mode = is_overtime ? overtime_source_mode : current_timer_mode;
    if (is_pomodoro_mode(effective_mode)) {
        idle_mode = IDLE_BREAK;
        idle_break_is_long = settings.default_break_is_long;
    } else if (effective_mode == TIMER_SHORT_BREAK || effective_mode == TIMER_LONG_BREAK) {
        idle_mode = IDLE_POMODORO;
        idle_pomodoro_is_long = settings.default_pomodoro_is_long;
        idle_break_is_long = 0;
    } else if (effective_mode == TIMER_CUSTOM) {
        idle_mode = IDLE_CUSTOM;
    } else if (effective_mode == TIMER_COUNT_UP) {
        idle_mode = IDLE_BREAK;
        idle_break_is_long = settings.default_break_is_long;
    }
}

// Use compact units for long timers. The tooltip always has exact minutes and seconds.
static void timer_tray_value(wchar_t out[16],const wchar_t *prefix,int seconds) {
    int minutes=seconds/60;
    if (minutes<1000) swprintf(out,16,L"%ls%d",prefix,seconds<60?seconds:minutes);
    else if (minutes<6000) swprintf(out,16,L"%ls%dh",prefix,minutes/60);
    else if (minutes<144000) swprintf(out,16,L"%ls%dd",prefix,minutes/1440);
    else if (minutes<525600) swprintf(out,16,L"%ls%dw",prefix,minutes/10080);
    else swprintf(out,16,L"%ls%dy",prefix,minutes/525600);
}

static void refresh_timer_icon_by_state(HWND hwnd) {
    sr_validate();
    wchar_t text[16];
    if (is_paused) wcscpy(text,L"Ⅱ");
    else if (micro.phase==MICRO_WAIT_START || micro.phase==MICRO_WAIT_RESUME) {
        timer_tray_value(text,L"Ⅱ",micro.frozen_seconds);
    } else if (!timer_ui_is_ready()) {
        timer_tray_value(text,is_overtime ? L"+" : L"",is_overtime ? overtime_seconds : remaining_seconds);
    } else wcscpy(text,L"\u25BA");
    update_tray_icon(hwnd,text,pomodoro_count,is_overtime ? overtime_seconds : remaining_seconds);
    timer_refresh_toast();
}

static void start_mode_from_menu_core(HWND hwnd, TimerMode mode) {
    if (mode == TIMER_LONG_POMODORO) {
        idle_mode = IDLE_POMODORO;
        idle_pomodoro_is_long = 1;
        start_timer(hwnd, get_long_pomodoro_duration(), TIMER_LONG_POMODORO);
    } else if (mode == TIMER_SHORT_POMODORO) {
        idle_mode = IDLE_POMODORO;
        idle_pomodoro_is_long = 0;
        start_timer(hwnd, settings.short_pomodoro_duration, TIMER_SHORT_POMODORO);
    } else if (mode == TIMER_SHORT_BREAK) {
        idle_mode = IDLE_BREAK;
        idle_break_is_long = 0;
        start_timer(hwnd, settings.short_break_duration, TIMER_SHORT_BREAK);
    } else if (mode == TIMER_LONG_BREAK) {
        idle_mode = IDLE_BREAK;
        idle_break_is_long = 1;
        start_timer(hwnd, settings.long_break_duration, TIMER_LONG_BREAK);
    } else if (mode == TIMER_COUNT_UP) {
        idle_mode = IDLE_COUNT_UP;
        start_timer(hwnd, 0, TIMER_COUNT_UP);
    } else if (mode == TIMER_CUSTOM) {
        idle_mode = IDLE_CUSTOM;
        start_timer(hwnd, settings.custom_duration, TIMER_CUSTOM);
    }

    refresh_timer_icon_by_state(hwnd);
    if (fs_active) fs_refresh();
}

static void start_mode_from_menu(HWND hwnd, TimerMode mode) {
    snapshot_begin(hwnd);
    start_mode_from_menu_core(hwnd, mode);
    snapshot_end();
}

static void start_current_idle_mode(HWND hwnd) {
    if (idle_mode == IDLE_BREAK) {
        if (idle_break_is_long) {
            start_mode_from_menu(hwnd, TIMER_LONG_BREAK);
        } else {
            start_mode_from_menu(hwnd, TIMER_SHORT_BREAK);
        }
    } else if (idle_mode == IDLE_COUNT_UP) {
        start_mode_from_menu(hwnd, TIMER_COUNT_UP);
    } else if (idle_mode == IDLE_CUSTOM) {
        start_mode_from_menu(hwnd, TIMER_CUSTOM);
    } else {
        start_mode_from_menu(hwnd, idle_pomodoro_is_long ? TIMER_LONG_POMODORO : TIMER_SHORT_POMODORO);
    }
}

#include "timer_state.h"
#include "repeat_reminder.h"
#include "timer_snapshot.h"

// Play sound from resource
void play_resource_sound(const char* resourceName) {
    const wchar_t* fallbackPath = strcmp(resourceName, "CLOCK_WAV") == 0 ? L"clock.wav" : L"ding.wav";
    if (!play_resource_sound_ex(resourceName, SND_ASYNC)) {
        PlaySoundW(fallbackPath, NULL, SND_FILENAME | SND_ASYNC);
    }
}

// Start timer with specified duration
void start_timer(HWND hwnd, int duration_minutes, TimerMode mode) {
    fs_completed_mode = TIMER_NONE;
    ++timer_stage_generation; repeat_reminder_cancel();
    sr_validate();
    completed_pending_mode = TIMER_NONE;
    close_toast_notification_if_open();
    clear_micro_state();
    InterlockedIncrement(&fs_session);
    clear_overtime_state();

    is_count_up_timer = mode == TIMER_COUNT_UP;
    remaining_seconds = is_count_up_timer ? 0 : duration_minutes * 60;
    current_timer_mode = mode;
    session_rules.valid = 1;
    session_rules.initial_seconds = remaining_seconds;
    session_rules.overtime = settings.enable_overtime_count_up;
    session_rules.count = settings.enable_pomodoro_count;
    session_rules.long_count = settings.long_pomodoro_count;
    if (is_pomodoro_mode(mode) && settings.enable_micro_break) {
        micro.source = mode;
        micro.base_seconds = remaining_seconds;
        micro.interval_seconds = settings.micro_break_interval_minutes * 60;
        micro.duration_seconds = settings.micro_break_duration_minutes * 60;
    }
    begin_segment_clock(hwnd);
}

// Check if autostart is enabled in registry
int is_autostart_enabled() {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD type;
        if (RegQueryValueExW(hKey, L"PomodoroTimer", NULL, &type, NULL, NULL) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return 1;
        }
        RegCloseKey(hKey);
    }
    return 0;
}

// Enable or disable autostart in registry
int set_autostart(int enable) {
    HKEY hKey;
    LONG result;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, NULL, 0, KEY_SET_VALUE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        if (enable) {
            wchar_t path[MAX_PATH];
            wchar_t command[MAX_PATH + 3];
            if (!GetModuleFileNameW(NULL, path, MAX_PATH)) {
                RegCloseKey(hKey);
                return 0;
            }
            swprintf(command, MAX_PATH + 3, L"\"%ls\"", path);
            result = RegSetValueExW(hKey, L"PomodoroTimer", 0, REG_SZ,
                (const BYTE*)command, (DWORD)((wcslen(command) + 1) * sizeof(wchar_t)));
        } else {
            result = RegDeleteValueW(hKey, L"PomodoroTimer");
            if (result == ERROR_FILE_NOT_FOUND) result = ERROR_SUCCESS;
        }
        RegCloseKey(hKey);
        return result == ERROR_SUCCESS;
    }
    return 0;
}

// Show settings dialog
void ShowSettingsDialog(HWND hwndParent) {
    INT_PTR result = DialogBox(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_SETTINGS), hwndParent, SettingsDlgProc);
    if (result == -1) {
        MessageBoxW(hwndParent, L"设置窗口加载失败，请检查程序资源是否正确打包。", L"错误", MB_OK | MB_ICONERROR);
    }
}

// Settings dialog procedure
INT_PTR CALLBACK SettingsDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    (void)lParam;
    switch (uMsg) {
        case WM_INITDIALOG: {
            // Set dialog title localized
            SetWindowTextW(hwndDlg, g_lang->settings_title);
            // Set label texts (assume label IDs: 201, 202, 203)
            SetDlgItemTextW(hwndDlg, 201, L"长番茄钟时长(分钟):");
            SetDlgItemTextW(hwndDlg, IDC_LABEL_SHORT_POMODORO, L"短番茄钟时长(分钟):");
            SetDlgItemTextW(hwndDlg, 202, g_lang->settings_short_break);
            SetDlgItemTextW(hwndDlg, 203, g_lang->settings_long_break);
            SetDlgItemTextW(hwndDlg, IDC_LABEL_CUSTOM, L"自定义计时时长(分钟):");
            SetDlgItemTextW(hwndDlg, IDC_CLOCK_SOUND, g_lang->settings_enable_sound);
            SetDlgItemTextW(hwndDlg, IDC_AUTOSTART, g_lang->settings_autostart);
            SetDlgItemTextW(hwndDlg, IDC_OK, L"确定");
            SetDlgItemTextW(hwndDlg, IDC_CANCEL, L"取消");

            // Set edit values
            char buf[16];
            snprintf(buf, sizeof(buf), "%d", settings.long_pomodoro_duration);
            SetDlgItemTextA(hwndDlg, IDC_POMODORO, buf);
            snprintf(buf, sizeof(buf), "%d", settings.short_pomodoro_duration);
            SetDlgItemTextA(hwndDlg, IDC_SHORT_POMODORO, buf);
            snprintf(buf, sizeof(buf), "%d", settings.short_break_duration);
            SetDlgItemTextA(hwndDlg, IDC_SHORT_BREAK, buf);
            snprintf(buf, sizeof(buf), "%d", settings.long_break_duration);
            SetDlgItemTextA(hwndDlg, IDC_LONG_BREAK, buf);
            snprintf(buf, sizeof(buf), "%d", settings.custom_duration);
            SetDlgItemTextA(hwndDlg, IDC_CUSTOM_TIMER, buf);
            SendDlgItemMessageA(hwndDlg, IDC_CLOCK_SOUND, BM_SETCHECK, settings.enable_clock_sound ? BST_CHECKED : BST_UNCHECKED, 0);
            SendDlgItemMessageA(hwndDlg, IDC_AUTOSTART, BM_SETCHECK, autostart_enabled ? BST_CHECKED : BST_UNCHECKED, 0);
            CheckRadioButton(hwndDlg, IDC_DEFAULT_LONG_POMODORO, IDC_DEFAULT_SHORT_POMODORO,
                settings.default_pomodoro_is_long ? IDC_DEFAULT_LONG_POMODORO : IDC_DEFAULT_SHORT_POMODORO);
            CheckRadioButton(hwndDlg, IDC_DEFAULT_SHORT_BREAK, IDC_DEFAULT_LONG_BREAK,
                settings.default_break_is_long ? IDC_DEFAULT_LONG_BREAK : IDC_DEFAULT_SHORT_BREAK);

            center_window_on_work_area(hwndDlg);
            return TRUE;
        }
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDC_OK: {
                    // Save settings from dialog
                    char buf[16];
                    int long_pomodoro, short_pomodoro, short_break, long_break, custom_timer;
                    GetDlgItemTextA(hwndDlg, IDC_POMODORO, buf, sizeof(buf));
                    long_pomodoro = atoi(buf);
                    GetDlgItemTextA(hwndDlg, IDC_SHORT_POMODORO, buf, sizeof(buf));
                    short_pomodoro = atoi(buf);
                    GetDlgItemTextA(hwndDlg, IDC_SHORT_BREAK, buf, sizeof(buf));
                    short_break = atoi(buf);
                    GetDlgItemTextA(hwndDlg, IDC_LONG_BREAK, buf, sizeof(buf));
                    long_break = atoi(buf);
                    GetDlgItemTextA(hwndDlg, IDC_CUSTOM_TIMER, buf, sizeof(buf));
                    custom_timer = atoi(buf);
                    
                    // Validate values
                    if (long_pomodoro > 0 && long_pomodoro <= MAX_TIMER_MINUTES &&
                        short_pomodoro > 0 && short_pomodoro <= MAX_TIMER_MINUTES &&
                        short_break > 0 && short_break <= MAX_TIMER_MINUTES &&
                        long_break > 0 && long_break <= MAX_TIMER_MINUTES &&
                        custom_timer > 0 && custom_timer <= MAX_TIMER_MINUTES) {
                        
                        settings.long_pomodoro_duration = long_pomodoro;
                        settings.short_pomodoro_duration = short_pomodoro;
                        settings.short_break_duration = short_break;
                        settings.long_break_duration = long_break;
                        settings.custom_duration = custom_timer;
                        settings.enable_clock_sound = SendDlgItemMessageA(hwndDlg, IDC_CLOCK_SOUND, BM_GETCHECK, 0, 0) == BST_CHECKED;
                        settings.default_pomodoro_is_long = IsDlgButtonChecked(hwndDlg, IDC_DEFAULT_LONG_POMODORO) == BST_CHECKED;
                        settings.default_break_is_long = IsDlgButtonChecked(hwndDlg, IDC_DEFAULT_LONG_BREAK) == BST_CHECKED;
                        if (!is_running && !is_paused) {
                            if (idle_mode == IDLE_POMODORO) {
                                idle_pomodoro_is_long = settings.default_pomodoro_is_long;
                            } else if (idle_mode == IDLE_BREAK) {
                                idle_break_is_long = settings.default_break_is_long;
                            }
                        }
                        {
                            int requestedAutostart = SendDlgItemMessageA(hwndDlg, IDC_AUTOSTART, BM_GETCHECK, 0, 0) == BST_CHECKED;
                            if (set_autostart(requestedAutostart)) {
                                autostart_enabled = requestedAutostart;
                            } else {
                                MessageBoxW(hwndDlg, L"开机启动设置失败。", L"错误", MB_OK | MB_ICONERROR);
                            }
                        }
                        save_settings();
                        EndDialog(hwndDlg, IDOK);
                    } else {
                        MessageBoxW(hwndDlg, g_lang->error_invalid_time, L"错误", MB_ICONERROR);
                    }
                    return TRUE;
                }
                case IDC_CANCEL:
                    EndDialog(hwndDlg, IDCANCEL);
                    return TRUE;
            }
            break;
        case WM_CLOSE:
            EndDialog(hwndDlg, IDCANCEL);
            return TRUE;
    }
    return FALSE;
}

// Show about dialog
void ShowAboutDialog(HWND hwndParent) {
    INT_PTR result = DialogBox(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_ABOUT), hwndParent, AboutDlgProc);
    if (result == -1) {
        MessageBoxW(hwndParent, L"关于窗口加载失败，请检查程序资源是否正确打包。", L"错误", MB_OK | MB_ICONERROR);
    }
}

static void about_update_link_fonts(HWND hwndDlg, HFONT *phLinkFont) {
    HFONT hFont = (HFONT)SendDlgItemMessageW(hwndDlg, IDC_WEBSITE, WM_GETFONT, 0, 0);
    LOGFONTW lf;
    if (hFont && GetObjectW(hFont, sizeof(LOGFONTW), &lf)) {
        lf.lfUnderline = TRUE;
        if (*phLinkFont) DeleteObject(*phLinkFont);
        *phLinkFont = CreateFontIndirectW(&lf);
        SendDlgItemMessageW(hwndDlg, IDC_WEBSITE, WM_SETFONT, (WPARAM)*phLinkFont, TRUE);
        SendDlgItemMessageW(hwndDlg, IDC_COFFEE, WM_SETFONT, (WPARAM)*phLinkFont, TRUE);
    }
}

// About dialog procedure
INT_PTR CALLBACK AboutDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static HFONT hLinkFont = NULL;
    static HBRUSH hBrush = NULL;

    switch (uMsg) {
        case WM_INITDIALOG: {
            SetWindowTextW(hwndDlg, L"关于番茄钟");
            SetDlgItemTextW(hwndDlg, 210, L"番茄钟计时器 v3.1.5");
            SetDlgItemTextW(hwndDlg, 211, L"一个简洁的效率工具");
            SetDlgItemTextW(hwndDlg, 212, L"作者: Ferenc Lutischan");
            SetDlgItemTextW(hwndDlg, IDC_WEBSITE, L"访问项目主页");
            SetDlgItemTextW(hwndDlg, IDC_COFFEE, L"支持作者（请喝咖啡）");

            center_window_on_work_area(hwndDlg);

            // Create underlined font for link after positioning to target monitor
            about_update_link_fonts(hwndDlg, &hLinkFont);

            // Create brush for WM_CTLCOLORSTATIC
            if (hBrush) DeleteObject(hBrush);
            hBrush = CreateSolidBrush(GetSysColor(COLOR_WINDOW));

            return TRUE;
        }
        case 0x02E0: /* WM_DPICHANGED */ {
            RECT *prc = (RECT *)lParam;
            if (prc) {
                SetWindowPos(hwndDlg, NULL, prc->left, prc->top,
                    prc->right - prc->left, prc->bottom - prc->top,
                    SWP_NOZORDER | SWP_NOACTIVATE);
            }
            about_update_link_fonts(hwndDlg, &hLinkFont);
            return TRUE;
        }
        case WM_CTLCOLORSTATIC: {
            HWND hwndStatic = (HWND)lParam;
            if (GetDlgCtrlID(hwndStatic) == IDC_WEBSITE || GetDlgCtrlID(hwndStatic) == IDC_COFFEE) {
                HDC hdc = (HDC)wParam;
                SetTextColor(hdc, RGB(0, 0, 255));
                SetBkMode(hdc, TRANSPARENT);
                return (LRESULT)hBrush;
            }
            break;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == IDC_WEBSITE && HIWORD(wParam) == STN_CLICKED) {
                ShellExecuteW(NULL, L"open", L"https://github.com/lutischan-ferenc/pomodoro-timer-v2", NULL, NULL, SW_SHOWNORMAL);
                return TRUE;
            }
            if (LOWORD(wParam) == IDC_COFFEE && HIWORD(wParam) == STN_CLICKED) {
                ShellExecuteW(NULL, L"open", L"https://coff.ee/lutischanf", NULL, NULL, SW_SHOWNORMAL);
                return TRUE;
            }
            if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
                // Clean up resources and close dialog
                if (hLinkFont) {
                    DeleteObject(hLinkFont);
                    hLinkFont = NULL;
                }
                if (hBrush) {
                    DeleteObject(hBrush);
                    hBrush = NULL;
                }
                EndDialog(hwndDlg, LOWORD(wParam));
                return TRUE;
            }
            break;
        case WM_DESTROY:
        case WM_CLOSE:
            // Clean up resources
            if (hLinkFont) {
                DeleteObject(hLinkFont);
                hLinkFont = NULL;
            }
            if (hBrush) {
                DeleteObject(hBrush);
                hBrush = NULL;
            }
            if (uMsg == WM_CLOSE)
                EndDialog(hwndDlg, IDCANCEL);
            return TRUE;
    }
    return FALSE;
}

// Toast DPI and layout helpers
static HFONT g_hToastBtnFont = NULL;
static HFONT g_hToastSmallBtnFont = NULL;

#define toast_get_monitor_dpi app_get_monitor_dpi
#define toast_get_dpi app_get_window_dpi
#define toast_scale app_scale

static void toast_layout_children(HWND hwnd, UINT dpi) {
    RECT rect;
    GetClientRect(hwnd, &rect);
    int w = rect.right - rect.left;
    int h = rect.bottom - rect.top;

    int closeSize = toast_scale(22, dpi);
    int margin = toast_scale(8, dpi);
    int gap = toast_scale(4, dpi);
    int smallFontSize = -MulDiv(11, (int)dpi, 72);
    int btnFontSize = toast_scale(17, dpi);

    if (g_hToastSmallBtnFont) {
        DeleteObject(g_hToastSmallBtnFont);
        g_hToastSmallBtnFont = NULL;
    }
    g_hToastSmallBtnFont = CreateFontW(smallFontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

    if (g_hToastBtnFont) {
        DeleteObject(g_hToastBtnFont);
        g_hToastBtnFont = NULL;
    }
    g_hToastBtnFont = CreateFontW(btnFontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

    if (g_toast_collapsed) {
        if (g_hToastButton) ShowWindow(g_hToastButton, SW_HIDE);
        if (g_hToastCloseButton) ShowWindow(g_hToastCloseButton, SW_HIDE);
        if (g_hToastCollapseButton) {
            int btnX = (w - closeSize) / 2;
            SetWindowPos(g_hToastCollapseButton, NULL, btnX, margin, closeSize, closeSize, SWP_NOZORDER | SWP_SHOWWINDOW);
            SetWindowTextW(g_hToastCollapseButton, L">");
            SendMessageW(g_hToastCollapseButton, WM_SETFONT, (WPARAM)g_hToastSmallBtnFont, TRUE);
        }
    } else {
        if (g_hToastCloseButton) {
            int closeX = w - closeSize - margin;
            SetWindowPos(g_hToastCloseButton, NULL, closeX, margin, closeSize, closeSize, SWP_NOZORDER | SWP_SHOWWINDOW);
            SendMessageW(g_hToastCloseButton, WM_SETFONT, (WPARAM)g_hToastSmallBtnFont, TRUE);
        }
        if (g_hToastCollapseButton) {
            int closeX = w - closeSize - margin;
            int collapseX = closeX - closeSize - gap;
            SetWindowPos(g_hToastCollapseButton, NULL, collapseX, margin, closeSize, closeSize, SWP_NOZORDER | SWP_SHOWWINDOW);
            SetWindowTextW(g_hToastCollapseButton, L"_");
            SendMessageW(g_hToastCollapseButton, WM_SETFONT, (WPARAM)g_hToastSmallBtnFont, TRUE);
        }
        if (g_hToastButton) {
            int btnW = toast_scale(200, dpi);
            int btnH = toast_scale(40, dpi);
            int btnBottomMargin = toast_scale(15, dpi);
            int btnX = (w - btnW) / 2;
            int btnY = h - btnH - btnBottomMargin;
            SetWindowPos(g_hToastButton, NULL, btnX, btnY, btnW, btnH, SWP_NOZORDER | SWP_SHOWWINDOW);
            SendMessageW(g_hToastButton, WM_SETFONT, (WPARAM)g_hToastBtnFont, TRUE);
        }
    }
}

// Toast window procedure
LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            // Keep toast visible until explicit action (buttons) or collapse behavior.
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_TOAST_ACTION && HIWORD(wParam) == BN_CLICKED) {
                if (toast_stage_generation == timer_stage_generation) {
                    timer_sync_clock(g_main_hwnd);
                    if (toast_stage_generation == timer_stage_generation) timer_primary_action(g_main_hwnd);
                }
                if (IsWindow(hwnd)) DestroyWindow(hwnd);
             } else if (LOWORD(wParam) == ID_TOAST_CLOSE && HIWORD(wParam) == BN_CLICKED) {
                 // Close button clicked
                 unsigned generation = toast_stage_generation;
                 DestroyWindow(hwnd);
                 repeat_reminder_user_closed(generation);
             } else if (LOWORD(wParam) == ID_TOAST_COLLAPSE && HIWORD(wParam) == BN_CLICKED) {
                 UINT dpi = toast_get_dpi(hwnd);
                 if (g_toast_collapsed) {
                     int expandedWidth = g_toast_expanded_rect.right - g_toast_expanded_rect.left;
                     int expandedHeight = g_toast_expanded_rect.bottom - g_toast_expanded_rect.top;
                     if (expandedWidth <= 0) expandedWidth = toast_scale(300, dpi);
                     if (expandedHeight <= 0) expandedHeight = toast_scale(150, dpi);
                     g_toast_collapsed = 0;
                     SetWindowPos(hwnd, HWND_TOPMOST,
                         g_toast_expanded_rect.left,
                         g_toast_expanded_rect.top,
                         expandedWidth,
                         expandedHeight,
                         SWP_SHOWWINDOW);
                     toast_layout_children(hwnd, dpi);
                     if (toast_auto_collapse_enabled()) SetTimer(hwnd, 1, 10000, NULL);
                 } else {
                     GetWindowRect(hwnd, &g_toast_expanded_rect);
                     g_toast_collapsed = 1;
                     KillTimer(hwnd, 1);
                     int collapsedWidth = toast_scale(40, dpi);
                     int expandedHeight = g_toast_expanded_rect.bottom - g_toast_expanded_rect.top;
                     if (expandedHeight <= 0) expandedHeight = toast_scale(150, dpi);
                     SetWindowPos(hwnd, HWND_TOPMOST,
                         g_toast_expanded_rect.right - collapsedWidth,
                         g_toast_expanded_rect.top,
                         collapsedWidth,
                         expandedHeight,
                         SWP_SHOWWINDOW);
                     toast_layout_children(hwnd, dpi);
                 }
                 InvalidateRect(hwnd, NULL, TRUE);
             }
             return 0;
        case WM_TIMER:
            if (wParam == 1 && toast_auto_collapse_enabled() && !g_toast_collapsed) {
                if (g_hToastCollapseButton) {
                    SendMessageW(hwnd, WM_COMMAND, MAKEWPARAM(ID_TOAST_COLLAPSE, BN_CLICKED), (LPARAM)g_hToastCollapseButton);
                }
                KillTimer(hwnd, 1);
            }
            return 0;
        case WM_CLOSE: {
            unsigned generation = toast_stage_generation;
            DestroyWindow(hwnd);
            repeat_reminder_user_closed(generation);
            return 0;
        }
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            if (g_hToastBtnFont) {
                DeleteObject(g_hToastBtnFont);
                g_hToastBtnFont = NULL;
            }
            if (g_hToastSmallBtnFont) {
                DeleteObject(g_hToastSmallBtnFont);
                g_hToastSmallBtnFont = NULL;
            }
            g_hToastWnd = NULL;
            g_hToastButton = NULL;
            g_hToastCloseButton = NULL;
            g_hToastCollapseButton = NULL;
            g_toast_collapsed = 0;
            return 0;
        case WM_LBUTTONDOWN:
            {
                POINT pt;
                HWND child;
                pt.x = (short)LOWORD(lParam);
                pt.y = (short)HIWORD(lParam);
                child = ChildWindowFromPointEx(hwnd, pt, CWP_SKIPINVISIBLE | CWP_SKIPDISABLED);
                if (!child || child == hwnd) {
                    if (g_toast_collapsed && g_hToastCollapseButton) {
                        SendMessageW(hwnd, WM_COMMAND, MAKEWPARAM(ID_TOAST_COLLAPSE, BN_CLICKED), (LPARAM)g_hToastCollapseButton);
                    }
                }
            }
            return 0;
        case WM_MOVE:
            {
                RECT rc;
                GetWindowRect(hwnd, &rc);
                if (!g_toast_collapsed) {
                    g_toast_expanded_rect = rc;
                }
            }
            return 0;
        case 0x02E0: /* WM_DPICHANGED */
            {
                UINT newDpi = LOWORD(wParam);
                RECT* prc = (RECT*)lParam;
                if (prc) {
                    if (!g_toast_collapsed) {
                        g_toast_expanded_rect = *prc;
                        SetWindowPos(hwnd, NULL, prc->left, prc->top,
                            prc->right - prc->left, prc->bottom - prc->top,
                            SWP_NOZORDER | SWP_NOACTIVATE);
                    } else {
                        int collapsedWidth = toast_scale(40, newDpi);
                        g_toast_expanded_rect = *prc;
                        SetWindowPos(hwnd, NULL,
                            prc->right - collapsedWidth, prc->top,
                            collapsedWidth, prc->bottom - prc->top,
                            SWP_NOZORDER | SWP_NOACTIVATE);
                    }
                }
                toast_layout_children(hwnd, newDpi);
                InvalidateRect(hwnd, NULL, TRUE);
            }
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            UINT dpi = toast_get_dpi(hwnd);

            // Draw reddish background (use same red as the tray icon)
            RECT rect;
            GetClientRect(hwnd, &rect);
            HBRUSH hBrush = CreateSolidBrush(RGB(139, 0, 0));
            FillRect(hdc, &rect, hBrush);
            DeleteObject(hBrush);

            // Draw subtle border (darker)
            int borderWidth = toast_scale(2, dpi);
            if (borderWidth < 1) borderWidth = 1;
            HPEN hPen = CreatePen(PS_SOLID, borderWidth, RGB(100, 0, 0));
            HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
            Rectangle(hdc, 0, 0, rect.right, rect.bottom);
            SelectObject(hdc, hOldBrush);
            SelectObject(hdc, hOldPen);
            DeleteObject(hPen);

            if (g_toast_collapsed) {
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(255, 255, 255));
                int collapsedFontSize = -MulDiv(10, (int)dpi, 72);
                HFONT hFont = CreateFontW(collapsedFontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                         CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Microsoft YaHei UI");
                HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
                DrawTextW(hdc, L"提醒", -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                SelectObject(hdc, hOldFont);
                DeleteObject(hFont);
            } else {
                if (timer_effective_count()) {
                    // Draw progress dots (4) above the action button
                    int totalDots = 4;
                    int dotR = toast_scale(6, dpi); // radius
                    int spacing = toast_scale(12, dpi);
                    int dotDiameter = dotR * 2;
                    int totalWidth = totalDots * dotDiameter + (totalDots - 1) * spacing;
                    int startX = (rect.right - totalWidth) / 2;
                    int btnH = toast_scale(40, dpi);
                    int btnMarginBottom = toast_scale(15, dpi);
                    int dotsMarginAboveBtn = toast_scale(16, dpi);
                    int dotsY = rect.bottom - btnH - btnMarginBottom - dotsMarginAboveBtn;

                    // Determine how many dots should be green: show up to 4 completed pomodoros
                    int greenCount = get_visible_dots(pomodoro_count);

                    for (int i = 0; i < totalDots; i++) {
                        int cx = startX + i * (dotDiameter + spacing);
                        int left = cx;
                        int top = dotsY - dotR;
                        int right = cx + dotDiameter;
                        int bottom = dotsY + dotR;

                        HBRUSH fill = CreateSolidBrush((i < greenCount) ? RGB(144, 238, 144) : RGB(0, 0, 0));
                        HBRUSH old = (HBRUSH)SelectObject(hdc, fill);
                        Ellipse(hdc, left, top, right, bottom);
                        SelectObject(hdc, old);
                        DeleteObject(fill);
                    }
                }

                // Draw message text in white
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(255, 255, 255));
                int titleFontSize = toast_scale(20, dpi);
                HFONT hFont = CreateFontW(titleFontSize, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                         CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
                HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

                int pad = toast_scale(15, dpi);
                int bottomReserve = toast_scale(80, dpi);
                RECT textRect = {pad, pad, rect.right - pad, rect.bottom - bottomReserve};
                const wchar_t* message = (const wchar_t*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
                if (message) {
                    DrawTextW(hdc, message, -1, &textRect, DT_LEFT | DT_WORDBREAK);
                }

                SelectObject(hdc, hOldFont);
                DeleteObject(hFont);
            }

            EndPaint(hwnd, &ps);
            return 0;
        }
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

// Register toast window class
void RegisterToastWindowClass(void) {
    static BOOL registered = FALSE;
    if (registered) return;

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = ToastWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = TOAST_WINDOW_CLASS;
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassW(&wc);

    registered = TRUE;
}

// Show completion notification as toast
void ShowCompletionNotification(HWND hwnd, int completed_mode) {
    wchar_t message[96];
    (void)hwnd;
    timer_ui_notification(message, 96, (TimerMode)completed_mode);

    // Close previous toast if exists
    if (g_hToastWnd) {
        DestroyWindow(g_hToastWnd);
        g_hToastWnd = NULL;
    }

    toast_reminder_origin=settings.reminder_mode;

    // Register toast window class if not already done
    RegisterToastWindowClass();

    // Get taskbar position & monitor
    RECT taskbarRect = {0};
    HWND taskbarWnd = FindWindowW(L"Shell_TrayWnd", NULL);
    if (taskbarWnd) {
        GetWindowRect(taskbarWnd, &taskbarRect);
    }

    HMONITOR hMon = MonitorFromWindow(taskbarWnd ? taskbarWnd : NULL, MONITOR_DEFAULTTOPRIMARY);
    UINT dpi = toast_get_monitor_dpi(hMon);
    if (dpi == 0) dpi = 96;

    int toastWidth = toast_scale(300, dpi);
    int toastHeight = toast_scale(150, dpi);

    MONITORINFO mi = { sizeof(mi) };
    int xPos = 0;
    int yPos = 0;
    if (GetMonitorInfoW(hMon, &mi)) {
        xPos = mi.rcWork.right - toastWidth;
        yPos = mi.rcWork.bottom - toastHeight;
        if (xPos < mi.rcWork.left) xPos = mi.rcWork.left;
        if (yPos < mi.rcWork.top) yPos = mi.rcWork.top;
    } else {
        int toastScreenWidth = GetSystemMetrics(SM_CXSCREEN);
        int toastScreenHeight = GetSystemMetrics(SM_CYSCREEN);
        xPos = toastScreenWidth - toastWidth;
        yPos = (taskbarRect.top > 0) ? (taskbarRect.top - toastHeight) : (toastScreenHeight - toastHeight);
        if (xPos < 0) xPos = 0;
        if (yPos < 0) yPos = 0;
        if (xPos + toastWidth > toastScreenWidth) xPos = toastScreenWidth - toastWidth;
        if (yPos + toastHeight > toastScreenHeight) yPos = toastScreenHeight - toastHeight;
        if (xPos < 0) xPos = 0;
        if (yPos < 0) yPos = 0;
    }

    // Create toast window with message in window title (for debugging)
    // Store message pointer for use in WM_PAINT
    static wchar_t toastMessage[256] = {0};
    if (timer_effective_count()) {
        swprintf(toastMessage, 256, L"%ls\n今日累计: %d", message, pomodoro_count);
    } else {
        swprintf(toastMessage, 256, L"%ls", message);
    }

    g_hToastWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        TOAST_WINDOW_CLASS,
        L"番茄钟",
        WS_POPUP,
        xPos, yPos, toastWidth, toastHeight,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    if (g_hToastWnd) {
        g_toast_collapsed = 0;
        // store toast state
        toast_is_pomodoro = is_pomodoro_mode((TimerMode)completed_mode);
        toast_is_long_break = (completed_mode == TIMER_LONG_BREAK);
        toast_completed_mode = completed_mode;
        toast_stage_generation = timer_stage_generation;

        // Store message in window user data for access in WM_PAINT
        SetWindowLongPtrW(g_hToastWnd, GWLP_USERDATA, (LONG_PTR)toastMessage);

        const wchar_t* btnText = timer_ui_primary_label();

        g_hToastButton = CreateWindowW(L"BUTTON", btnText,
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            0, 0, 0, 0,
            g_hToastWnd, (HMENU)ID_TOAST_ACTION, GetModuleHandle(NULL), NULL);

        g_hToastCloseButton = CreateWindowW(L"BUTTON", L"✕",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | BS_CENTER,
            0, 0, 0, 0,
            g_hToastWnd, (HMENU)ID_TOAST_CLOSE, GetModuleHandle(NULL), NULL);

        g_hToastCollapseButton = CreateWindowW(L"BUTTON", L"_",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | BS_CENTER,
            0, 0, 0, 0,
            g_hToastWnd, (HMENU)ID_TOAST_COLLAPSE, GetModuleHandle(NULL), NULL);

        // Layout all children and apply DPI scaled font
        toast_layout_children(g_hToastWnd, dpi);
        SetWindowTextW(g_hToastButton, btnText);
        timer_refresh_toast();

        // Force repaint to update dots and button
        InvalidateRect(g_hToastWnd, NULL, TRUE);
        UpdateWindow(g_hToastWnd);

        // A strong reminder fallback must obey the same no-activation contract.
        int passive = toast_reminder_origin == 2;
        ShowWindow(g_hToastWnd, passive ? SW_SHOWNOACTIVATE : SW_SHOW);
        UpdateWindow(g_hToastWnd);
        SetWindowPos(g_hToastWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW | (passive ? SWP_NOACTIVATE : 0));
        GetWindowRect(g_hToastWnd, &g_toast_expanded_rect);
        if (toast_auto_collapse_enabled()) {
            SetTimer(g_hToastWnd, 1, (UINT)10000, NULL);
        }

        if (!passive) {
            AllowSetForegroundWindow(GetCurrentProcessId());
            SetForegroundWindow(g_hToastWnd);
        }
    } else {
        OutputDebugStringW(L"ShowCompletionNotification: failed to create toast window\n");
    }
}

static int find_day_count(DayCount* days, int dayCount, const char* date) {
    int i;
    for (i = 0; i < dayCount; ++i) {
        if (strcmp(days[i].date, date) == 0) return i;
    }
    return -1;
}

static void add_day_count(DayCount* days, int* dayCount, const char* date, int delta) {
    int idx;
    if (!days || !dayCount || !date || delta == 0) return;

    idx = find_day_count(days, *dayCount, date);
    if (idx >= 0) {
        days[idx].count += delta;
        return;
    }

    if (*dayCount < 4096) {
        strncpy(days[*dayCount].date, date, 10);
        days[*dayCount].date[10] = '\0';
        days[*dayCount].count = delta;
        (*dayCount)++;
    }
}

static int stats_append_line(const wchar_t *path,const char *line) {
    wchar_t temporary[MAX_PATH];char buffer[4096];size_t length;
    FILE *source=NULL,*output=NULL;int ok=1;
    if(!GetTempFileNameW(g_data_dir,L"pms",0,temporary)) return 0;
    output=_wfopen(temporary,L"wb");
    if(!output) { DeleteFileW(temporary);return 0; }
    if(GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES) {
        source=_wfopen(path,L"rb");
        if(!source) ok=0;
        else {
            while((length=fread(buffer,1,sizeof(buffer),source))>0)
                if(fwrite(buffer,1,length,output)!=length) { ok=0;break; }
            if(ferror(source)) ok=0;
            if(fclose(source)!=0) ok=0;
        }
    } else if(GetLastError()!=ERROR_FILE_NOT_FOUND) ok=0;
    length=strlen(line);
    if(ok && fwrite(line,1,length,output)!=length) ok=0;
    if(ok && fflush(output)!=0) ok=0;
    if(ok && _commit(_fileno(output))!=0) ok=0;
    if(fclose(output)!=0) ok=0;
#ifdef POMODORO_TEST_IO
    if(test_fail_stats_commit) ok=0;
#endif
    if(ok) ok=replace_with_retry(temporary,path);
    if(!ok) DeleteFileW(temporary);
    return ok;
}

#include "cloud_statistics.h"
#include "statistics_snapshot.h"

static int sync_today_count_to_target(int targetCount) {
    if (!flush_cloud_credits()) return 0;
    int value;if(!stats_try_today(&value))return 0;
    if (!stats_verify_readable_for_edit(g_data_dir)) { stats_read_failed(); return 0; }
    time_t now=stats_current_time();struct tm date;if(!stats_localtime(now,&date))return 0;
    char today[11];sprintf(today,"%04d-%02d-%02d",date.tm_year+1900,date.tm_mon+1,date.tm_mday);
    if(strcmp(today,stats_snapshot_date)||_wcsicmp(g_data_dir,stats_snapshot_dir))return 0;
    int raw=get_day_count_value(date.tm_year+1900,date.tm_mon+1,date.tm_mday);
    LONGLONG delta=(LONGLONG)targetCount-raw;if(delta<INT_MIN||delta>INT_MAX)return 0;
    if(!delta)return 1;char line[96];sprintf(line,"%s,%d\n",today,(int)delta);return stats_append_record(1,line);
}

static int get_day_count_value(int year, int month, int day) {
    char key[11];
    int idx;
    sprintf(key, "%04d-%02d-%02d", year, month, day);
    idx = find_day_count(g_day_counts, g_day_count, key);
    return idx >= 0 ? g_day_counts[idx].count : 0;
}

static int get_days_in_month(int year, int month) {
    static const int monthDays[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int days = monthDays[month - 1];
    if (month == 2) {
        int leap = ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
        if (leap) days = 29;
    }
    return days;
}

static int get_weekday_monday0(int year, int month, int day) {
    struct tm t = {0};
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    mktime(&t);
    return (t.tm_wday + 6) % 7;
}

static int get_month_total(int year, int month) {
    int day;
    int total = 0;
    int days = get_days_in_month(year, month);
    for (day = 1; day <= days; ++day) {
        total += get_day_count_value(year, month, day);
    }
    return total;
}

static int get_year_total(int year) {
    int i;
    int total = 0;
    for (i = 0; i < g_day_count; ++i) {
        int y = 0, m = 0, d = 0;
        if (sscanf(g_day_counts[i].date, "%d-%d-%d", &y, &m, &d) == 3 && y == year) {
            total += g_day_counts[i].count;
        }
    }
    return total;
}

static int parse_pomodoro_log_entry(const char* line, char date[11], int* completedCount) {
    int count = 1;

    if (!line || !date || !completedCount) return 0;
    date[0] = '\0';
    if (sscanf(line, "%10[^,],%*[^,],%d", date, &count) == 2) {
        *completedCount = clamp_int(count, 1, 9999);
        return 1;
    }
    if (sscanf(line, "%10[^,]", date) == 1) {
        *completedCount = 1;
        return 1;
    }
    return 0;
}

int record_completed_pomodoros(int completedCount) {
    time_t now=stats_current_time();struct tm tmNow;char line[128];
    if(!stats_localtime(now,&tmNow)) return 0;
    completedCount=clamp_int(completedCount,1,9999);
    sprintf(line,"%04d-%02d-%02d,%02d:%02d:%02d,%d\n",tmNow.tm_year+1900,
        tmNow.tm_mon+1,tmNow.tm_mday,tmNow.tm_hour,tmNow.tm_min,tmNow.tm_sec,completedCount);
    int saved=stats_append_record(0,line);
    if (!saved && g_data_location_mode==DATA_LOC_ONEDRIVE && queue_cloud_credit(line)) {
        if (g_main_hwnd) PostMessageW(g_main_hwnd,WM_STATS_SAVE_FAILED,1,0);
        saved=1;
    }
    if(saved && g_hHeatmapWnd) InvalidateRect(g_hHeatmapWnd,NULL,TRUE);
    return saved;
}

static int get_today_count_from_storage(void) { int value;return stats_try_today(&value)?value:pomodoro_count; }

static void refresh_today_count_if_day_changed(HWND hwnd, int forceRefresh) {
    time_t now = stats_current_time();
    struct tm tmNow;
    char today[11];
    int newCount;
    int anyChanged = 0;
    int dateChanged = 0;

    if (!stats_localtime(now, &tmNow)) return;
    sprintf(today, "%04d-%02d-%02d", tmNow.tm_year + 1900, tmNow.tm_mon + 1, tmNow.tm_mday);

    if (!forceRefresh && !stats_needs_refresh && strcmp(g_last_count_sync_date, today) == 0) return;

    if(!stats_try_today_ex(&newCount, &anyChanged, &dateChanged))return;
    stats_needs_refresh=0;
    strncpy(g_last_count_sync_date, today, 10);
    g_last_count_sync_date[10] = '\0';
    if ((anyChanged || dateChanged) && g_hHeatmapWnd) {
        if (g_heatmap_selected_day > 0) {
            int c = get_day_count_value(g_heatmap_display_year, g_heatmap_display_month, g_heatmap_selected_day);
            swprintf(g_heatmap_info_text, 160, L"%04d-%02d-%02d 完成番茄钟: %d",
                g_heatmap_display_year, g_heatmap_display_month, g_heatmap_selected_day, c);
        }
        InvalidateRect(g_hHeatmapWnd, NULL, TRUE);
    }
    if (newCount != pomodoro_count) {
        pomodoro_count = newCount;
        if (hwnd && nid.hWnd) {
            refresh_timer_icon_by_state(hwnd);
        }
    }
}

static int load_heatmap_data(void) { int value;return stats_try_today(&value); }

static HWND g_hHeatmapPrevBtn = NULL;
static HWND g_hHeatmapTodayBtn = NULL;
static HWND g_hHeatmapNextBtn = NULL;
static HFONT g_hHeatmapBtnFont = NULL;

static void heatmap_layout_children(HWND hwnd, UINT dpi) {
    RECT rc;
    GetClientRect(hwnd, &rc);
    int clientW = rc.right - rc.left;
    if (clientW <= 0) clientW = app_scale(374, dpi);

    int btnH = app_scale(24, dpi);
    int navBtnW = app_scale(30, dpi);
    int todayBtnW = app_scale(60, dpi);
    int topY = app_scale(10, dpi);
    int sideMargin = app_scale(18, dpi);

    int btnFontSize = app_scale(14, dpi);
    if (g_hHeatmapBtnFont) {
        DeleteObject(g_hHeatmapBtnFont);
        g_hHeatmapBtnFont = NULL;
    }
    g_hHeatmapBtnFont = CreateFontW(btnFontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Microsoft YaHei UI");

    if (g_hHeatmapPrevBtn) {
        SetWindowPos(g_hHeatmapPrevBtn, NULL, sideMargin, topY, navBtnW, btnH, SWP_NOZORDER | SWP_SHOWWINDOW);
        SendMessageW(g_hHeatmapPrevBtn, WM_SETFONT, (WPARAM)g_hHeatmapBtnFont, TRUE);
    }
    if (g_hHeatmapTodayBtn) {
        int todayX = (clientW - todayBtnW) / 2;
        SetWindowPos(g_hHeatmapTodayBtn, NULL, todayX, topY, todayBtnW, btnH, SWP_NOZORDER | SWP_SHOWWINDOW);
        SendMessageW(g_hHeatmapTodayBtn, WM_SETFONT, (WPARAM)g_hHeatmapBtnFont, TRUE);
    }
    if (g_hHeatmapNextBtn) {
        int nextX = clientW - sideMargin - navBtnW;
        SetWindowPos(g_hHeatmapNextBtn, NULL, nextX, topY, navBtnW, btnH, SWP_NOZORDER | SWP_SHOWWINDOW);
        SendMessageW(g_hHeatmapNextBtn, WM_SETFONT, (WPARAM)g_hHeatmapBtnFont, TRUE);
    }
}

LRESULT CALLBACK HeatmapWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_WINDOWPOSCHANGED:
            if(lParam && ((((WINDOWPOS*)lParam)->flags&SWP_SHOWWINDOW) || !(((WINDOWPOS*)lParam)->flags&SWP_NOMOVE)) && fs_active)PostMessageW(g_main_hwnd,WM_FS_MAINTAIN_LAYER,1,0);
            break;
        case WM_CREATE: {
            UINT dpi = app_get_window_dpi(hwnd);
            g_hHeatmapPrevBtn = CreateWindowW(L"BUTTON", L"<", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, (HMENU)ID_HEATMAP_PREV, GetModuleHandle(NULL), NULL);
            g_hHeatmapTodayBtn = CreateWindowW(L"BUTTON", L"本月", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, (HMENU)ID_HEATMAP_TODAY, GetModuleHandle(NULL), NULL);
            g_hHeatmapNextBtn = CreateWindowW(L"BUTTON", L">", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, (HMENU)ID_HEATMAP_NEXT, GetModuleHandle(NULL), NULL);
            heatmap_layout_children(hwnd, dpi);
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_HEATMAP_PREV) {
                g_heatmap_display_month--;
                if (g_heatmap_display_month < 1) {
                    g_heatmap_display_month = 12;
                    g_heatmap_display_year--;
                }
                g_heatmap_selected_day = 0;
                wcscpy(g_heatmap_info_text, L"点击日历日期可查看当日完成数。");
                InvalidateRect(hwnd, NULL, TRUE);
                return 0;
            }
            if (LOWORD(wParam) == ID_HEATMAP_NEXT) {
                g_heatmap_display_month++;
                if (g_heatmap_display_month > 12) {
                    g_heatmap_display_month = 1;
                    g_heatmap_display_year++;
                }
                g_heatmap_selected_day = 0;
                wcscpy(g_heatmap_info_text, L"点击日历日期可查看当日完成数。");
                InvalidateRect(hwnd, NULL, TRUE);
                return 0;
            }
            if (LOWORD(wParam) == ID_HEATMAP_TODAY) {
                time_t now = time(NULL);
                struct tm* tmNow = localtime(&now);
                if (tmNow) {
                    g_heatmap_display_year = tmNow->tm_year + 1900;
                    g_heatmap_display_month = tmNow->tm_mon + 1;
                }
                g_heatmap_selected_day = 0;
                wcscpy(g_heatmap_info_text, L"已切换到当前月份。");
                InvalidateRect(hwnd, NULL, TRUE);
                return 0;
            }
            break;
        case WM_LBUTTONDOWN: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            POINT pt;
            int day;
            pt.x = x;
            pt.y = y;

            for (day = 1; day <= 31; ++day) {
                if (g_heatmap_day_rect_valid[day] && PtInRect(&g_heatmap_day_rects[day], pt)) {
                    int c = get_day_count_value(g_heatmap_display_year, g_heatmap_display_month, day);
                    g_heatmap_selected_day = day;
                    swprintf(g_heatmap_info_text, 160, L"%04d-%02d-%02d 完成番茄钟: %d", g_heatmap_display_year, g_heatmap_display_month, day, c);
                    InvalidateRect(hwnd, NULL, TRUE);
                    return 0;
                }
            }
            break;
        }
        case 0x02E0: /* WM_DPICHANGED */ {
            UINT newDpi = LOWORD(wParam);
            RECT* prc = (RECT*)lParam;
            if (prc) {
                SetWindowPos(hwnd, NULL, prc->left, prc->top,
                    prc->right - prc->left, prc->bottom - prc->top,
                    SWP_NOZORDER | SWP_NOACTIVATE);
            }
            heatmap_layout_children(hwnd, newDpi);
            InvalidateRect(hwnd, NULL, TRUE);
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rect;
            int i;
            int day;
            int firstWeekday;
            int days;
            int monthTotal;
            int selectedYearTotal;
            time_t now = time(NULL);
            struct tm* tmNow = localtime(&now);
            const wchar_t* weekNames[7] = {L"一", L"二", L"三", L"四", L"五", L"六", L"日"};
            UINT dpi = app_get_window_dpi(hwnd);
            int originX = app_scale(20, dpi);
            int originY = app_scale(126, dpi);
            int cellW = app_scale(48, dpi);
            int cellH = app_scale(34, dpi);

            // Paint uses the cached snapshot updated asynchronously and on local writes.

            int titleSize = app_scale(20, dpi);
            int bodySize = app_scale(15, dpi);

            HFONT hTitle = CreateFontW(titleSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH, L"Microsoft YaHei UI");
            HFONT hBody = CreateFontW(bodySize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH, L"Microsoft YaHei UI");
            HFONT hOld = (HFONT)SelectObject(hdc, hBody);

            GetClientRect(hwnd, &rect);
            FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));
            SetBkMode(hdc, TRANSPARENT);

            SelectObject(hdc, hTitle);
            RECT titleRc = {0, app_scale(42, dpi), rect.right, app_scale(42 + 28, dpi)};
            DrawTextW(hdc, L"番茄钟月历热力图", -1, &titleRc, DT_CENTER | DT_SINGLELINE);

            SelectObject(hdc, hBody);
            {
                wchar_t summary[256];
                monthTotal = get_month_total(g_heatmap_display_year, g_heatmap_display_month);
                selectedYearTotal = get_year_total(g_heatmap_display_year);
                swprintf(summary, 256, L"%04d年%02d月   当月: %d   该年: %d   总计: %d",
                    g_heatmap_display_year, g_heatmap_display_month, monthTotal, selectedYearTotal, g_heatmap_total);
                TextOutW(hdc, originX, app_scale(76, dpi), summary, lstrlenW(summary));
            }

            int weekTextOffsetX = (cellW - app_scale(14, dpi)) / 2;
            int weekTextY = originY - app_scale(24, dpi);
            for (i = 0; i < 7; ++i) {
                TextOutW(hdc, originX + i * cellW + weekTextOffsetX, weekTextY, weekNames[i], 1);
            }

            firstWeekday = get_weekday_monday0(g_heatmap_display_year, g_heatmap_display_month, 1);
            days = get_days_in_month(g_heatmap_display_year, g_heatmap_display_month);

            if (g_heatmap_selected_day > days) {
                g_heatmap_selected_day = 0;
            }

            for (i = 0; i < 32; ++i) {
                g_heatmap_day_rect_valid[i] = 0;
            }

            int cellGap = app_scale(4, dpi);
            if (cellGap < 2) cellGap = 2;

            for (day = 1; day <= days; ++day) {
                int slot = firstWeekday + day - 1;
                int row = slot / 7;
                int col = slot % 7;
                int x = originX + col * cellW;
                int y = originY + row * cellH;
                int c = get_day_count_value(g_heatmap_display_year, g_heatmap_display_month, day);
                COLORREF color = RGB(235, 237, 240);
                HBRUSH brush;
                RECT r = {x, y, x + cellW - cellGap, y + cellH - cellGap};
                wchar_t dayText[16];
                BOOL isToday = FALSE;

                if (c >= 13) color = RGB(25, 97, 39);
                else if (c >= 9) color = RGB(35, 154, 59);
                else if (c >= 5) color = RGB(123, 201, 111);
                else if (c >= 1) color = RGB(198, 228, 139);

                if (tmNow && g_heatmap_display_year == (tmNow->tm_year + 1900)
                    && g_heatmap_display_month == (tmNow->tm_mon + 1)
                    && day == tmNow->tm_mday) {
                    isToday = TRUE;
                }

                brush = CreateSolidBrush(color);
                FillRect(hdc, &r, brush);
                DeleteObject(brush);
                FrameRect(hdc, &r, (HBRUSH)GetStockObject(LTGRAY_BRUSH));
                g_heatmap_day_rects[day] = r;
                g_heatmap_day_rect_valid[day] = 1;

                if (isToday || day == g_heatmap_selected_day) {
                    int penWidth = app_scale(2, dpi);
                    if (penWidth < 1) penWidth = 1;
                    HPEN pen = CreatePen(PS_SOLID, penWidth, day == g_heatmap_selected_day ? RGB(220, 20, 60) : RGB(30, 144, 255));
                    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
                    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
                    Rectangle(hdc, r.left, r.top, r.right, r.bottom);
                    SelectObject(hdc, oldBrush);
                    SelectObject(hdc, oldPen);
                    DeleteObject(pen);
                }

                swprintf(dayText, 16, L"%d", day);
                TextOutW(hdc, x + app_scale(4, dpi), y + app_scale(2, dpi), dayText, lstrlenW(dayText));
                if (c > 0) {
                    swprintf(dayText, 16, L"%d", c);
                    TextOutW(hdc, x + cellW - app_scale(20, dpi), y + cellH - app_scale(18, dpi), dayText, lstrlenW(dayText));
                }
            }

            TextOutW(hdc, originX, app_scale(350, dpi), L"颜色越深，完成数量越多（16次及以上按最深色）。", 24);
            TextOutW(hdc, originX, app_scale(372, dpi), g_heatmap_info_text, lstrlenW(g_heatmap_info_text));

            SelectObject(hdc, hOld);
            DeleteObject(hTitle);
            DeleteObject(hBody);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            if (g_hHeatmapBtnFont) {
                DeleteObject(g_hHeatmapBtnFont);
                g_hHeatmapBtnFont = NULL;
            }
            g_hHeatmapPrevBtn = NULL;
            g_hHeatmapTodayBtn = NULL;
            g_hHeatmapNextBtn = NULL;
            g_hHeatmapWnd = NULL;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void RegisterHeatmapWindowClass(void) {
    static BOOL registered = FALSE;
    if (registered) return;

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = HeatmapWndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = HEATMAP_WINDOW_CLASS;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);
    registered = TRUE;
}

void ShowHeatmapWindow(HWND hwnd) {
    (void)hwnd;
    RECT workArea = {0};
    POINT ptCursor = {0, 0};
    HMONITOR hMon = NULL;
    MONITORINFO mi = { sizeof(mi) };
    UINT dpi = 96;
    int heatmapWidth;
    int heatmapHeight;
    int xPos;
    int yPos;

    load_heatmap_data();
    RegisterHeatmapWindowClass();

    if (g_hHeatmapWnd) {
        ShowWindow(g_hHeatmapWnd, SW_RESTORE);
        if(fs_active)fs_enforce_topmost();
        SetForegroundWindow(g_hHeatmapWnd);
        InvalidateRect(g_hHeatmapWnd, NULL, TRUE);
        return;
    }

    if (GetCursorPos(&ptCursor)) {
        hMon = MonitorFromPoint(ptCursor, MONITOR_DEFAULTTONEAREST);
    }
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        workArea = mi.rcWork;
        dpi = app_get_monitor_dpi(hMon);
    } else if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
        workArea.left = 0;
        workArea.top = 0;
        workArea.right = GetSystemMetrics(SM_CXSCREEN);
        workArea.bottom = GetSystemMetrics(SM_CYSCREEN);
        dpi = 96;
    }

    heatmapWidth = app_scale(390, dpi);
    heatmapHeight = app_scale(430, dpi);

    xPos = workArea.left + ((workArea.right - workArea.left) - heatmapWidth) / 2;
    yPos = workArea.top + ((workArea.bottom - workArea.top) - heatmapHeight) / 2;
    if (xPos < workArea.left) xPos = workArea.left;
    if (yPos < workArea.top) yPos = workArea.top;

    g_hHeatmapWnd = CreateWindowW(
        HEATMAP_WINDOW_CLASS,
        L"番茄钟热力图",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        xPos, yPos, heatmapWidth, heatmapHeight,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    if (!g_hHeatmapWnd) {
        MessageBoxW(NULL, L"热力图窗口创建失败。", L"错误", MB_OK | MB_ICONERROR);
        return;
    }

    fs_prepare_aux_window(g_hHeatmapWnd);
    ShowWindow(g_hHeatmapWnd, SW_SHOW);
    /* An explicit open must not inherit a launcher's initial SW_HIDE command. */
    if(!IsWindowVisible(g_hHeatmapWnd))ShowWindow(g_hHeatmapWnd,SW_SHOW);
    UpdateWindow(g_hHeatmapWnd);
}

void generate_and_open_report(HWND hwnd) {
    ShowHeatmapWindow(hwnd);
}

// Main window procedure
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_USER + 1) timer_sync_clock(hwnd);
    if (g_taskbar_created_message && msg == g_taskbar_created_message) {
        td_cancel();refresh_timer_icon_by_state(hwnd);return 0;
    }

    switch (msg) {
        case WM_CREATE:
            SetTimer(hwnd, ID_MAIN_DAY_SYNC_TIMER, 30000, NULL);
            return 0;
        case WM_USER + 1: // Tray icon message
            if (wParam == nid.uID && wParam != 0 && td_tray_message(LOWORD(lParam))) return 0;
            if (LOWORD(lParam) == WM_LBUTTONUP) {
                timer_primary_action(hwnd);
            } else if (LOWORD(lParam) == WM_MBUTTONUP) {
                fs_show_all();
            } else if (LOWORD(lParam) == WM_RBUTTONUP) {
                ui_menu_begin();sr_track_focus(ui_foreground());
                if(!ui_menu_return.foreground && sr_active()) {ui_menu_return.foreground=sr.foreground;ui_menu_return.focus=sr.focus;}
                // Right click: show context menu
                HMENU hMenu = CreatePopupMenu();
                HMENU hStartMenu = CreatePopupMenu();
                HMENU hControlMenu = CreatePopupMenu();
                HMENU hFullscreenMenu = fs_create_menu();
                HMENU hAdjustMenu = CreatePopupMenu();
                HMENU hDurationMenu = CreatePopupMenu();
                HMENU hOptionMenu = CreatePopupMenu();
                HMENU hReminderMenu = CreatePopupMenu();
                HMENU hDataOpsMenu = CreatePopupMenu();
                HMENU hColorMenu = fs_create_color_menu();
                HMENU hDataStoreMenu = CreatePopupMenu();
                HMENU hIdleMenu = CreatePopupMenu();
                UINT idleAvailability = MF_ENABLED;
                g_hMenu = hMenu; // Store menu handle for language updates

                AppendMenu(hControlMenu, MF_STRING, ID_MENU_START_CURRENT, timer_ui_primary_label());
                unsigned menu_stage = timer_stage_generation;
                if (timer_can_complete_early())
                    AppendMenu(hControlMenu, MF_STRING, ID_MENU_COMPLETE_EARLY, L"提前完成");
                AppendMenu(hControlMenu, MF_STRING | (is_paused ? MF_CHECKED : 0) | (timer_ui_can_pause() ? MF_ENABLED : MF_GRAYED), ID_MENU_PAUSE_RESUME, timer_ui_pause_label());

                AppendMenu(hControlMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hControlMenu, MF_STRING | (snapshot_valid ? MF_ENABLED : MF_GRAYED), ID_MENU_RESTORE_SNAPSHOT, L"恢复快照");

                AppendMenu(hStartMenu, MF_STRING, 1, L"开始长番茄钟");
                AppendMenu(hStartMenu, MF_STRING, ID_MENU_START_SHORT_POMODORO, L"开始短番茄钟");
                AppendMenu(hStartMenu, MF_STRING, 2, L"开始短休息");
                AppendMenu(hStartMenu, MF_STRING, 3, L"开始长休息");
                AppendMenu(hStartMenu, MF_STRING, ID_MENU_START_COUNT_UP, L"开始正计时");
                AppendMenu(hStartMenu, MF_STRING, ID_MENU_START_CUSTOM, L"开始自定义计时");

                AppendMenu(hAdjustMenu, MF_STRING | (timer_can_edit_time() ? MF_ENABLED : MF_GRAYED), ID_MENU_SET_TIME,
                    ((is_running || is_paused) && is_overtime) ? L"修改已超时时间(分钟)" :
                    (((is_running || is_paused) && is_count_up_timer) ? L"修改已计时时间(分钟)" : L"修改当前剩余时间(分钟)"));
                AppendMenu(hAdjustMenu, MF_STRING | (timer_can_edit_time() ? MF_ENABLED : MF_GRAYED), ID_MENU_PLUS_5_MIN, L"增加步进时间");
                AppendMenu(hAdjustMenu, MF_STRING | (timer_can_edit_time() ? MF_ENABLED : MF_GRAYED), ID_MENU_MINUS_5_MIN, L"减少步进时间");
                AppendMenu(hAdjustMenu, MF_SEPARATOR, 0, NULL);
                UINT countAdjustAvailability = MF_ENABLED;
                AppendMenu(hAdjustMenu, MF_STRING | countAdjustAvailability, ID_MENU_SET_COUNT, L"修改今日番茄数");
                AppendMenu(hAdjustMenu, MF_STRING | countAdjustAvailability, ID_MENU_RESET_COUNT, L"番茄计数清零");
                AppendMenu(hAdjustMenu, MF_STRING, ID_MENU_SET_LONG_POMODORO_COUNT, L"长番茄钟番茄钟数");

                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_SET_POMODORO_DURATION, L"长番茄钟时长(分钟)");
                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_SET_SHORT_POMODORO_DURATION, L"短番茄钟时长(分钟)");
                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_SET_SHORT_BREAK_DURATION, L"短休息时长(分钟)");
                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_SET_LONG_BREAK_DURATION, L"长休息时长(分钟)");
                AppendMenu(hDurationMenu, MF_STRING | (timer_setting_locked(ID_MENU_MICRO_INTERVAL) ? MF_GRAYED : 0), ID_MENU_MICRO_INTERVAL, L"微休息间隔(分钟)");
                AppendMenu(hDurationMenu, MF_STRING | (timer_setting_locked(ID_MENU_MICRO_DURATION) ? MF_GRAYED : 0), ID_MENU_MICRO_DURATION, L"微休息时长(分钟)");
                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_SET_CUSTOM_DURATION, L"自定义时长(分钟)");
                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_REPEAT_INTERVAL, L"重复提醒间隔(分钟)");
                AppendMenu(hDurationMenu, MF_STRING, ID_MENU_SET_TIME_BLOCK, L"步进时间(分钟)");

                AppendMenu(hReminderMenu, MF_STRING | (settings.reminder_mode == 0 ? MF_CHECKED : 0), ID_MENU_REMINDER_OFF, L"到点提醒：关闭");
                AppendMenu(hReminderMenu, MF_STRING | (settings.reminder_mode == 1 ? MF_CHECKED : 0), ID_MENU_REMINDER_POPUP, L"到点提醒：弹窗");
                AppendMenu(hReminderMenu, MF_STRING | (settings.reminder_mode == 2 ? MF_CHECKED : 0), ID_MENU_REMINDER_STRONG, L"到点提醒：强提醒");
                AppendMenu(hReminderMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hReminderMenu, MF_STRING | (settings.enable_repeat_reminder ? MF_CHECKED : 0), ID_MENU_REPEAT_REMINDER, L"重复提醒");
                AppendMenu(hReminderMenu, MF_STRING | (settings.enable_completion_sound ? MF_CHECKED : 0), ID_MENU_COMPLETION_SOUND, L"完成声音");
                AppendMenu(hReminderMenu, MF_STRING | (settings.enable_toast_auto_collapse ? MF_CHECKED : 0) | (settings.reminder_mode == 1 ? 0 : MF_GRAYED), ID_MENU_SET_TOAST_COLLAPSE_SECONDS, L"弹窗自动折叠");

                AppendMenu(hOptionMenu, MF_STRING | (settings.enable_clock_sound ? MF_CHECKED : 0), 4, L"时钟音效");
                AppendMenu(hOptionMenu, MF_STRING | (timer_setting_locked(ID_MENU_ENABLE_MICRO_BREAK) ? MF_GRAYED : 0) | (settings.enable_micro_break ? MF_CHECKED : 0), ID_MENU_ENABLE_MICRO_BREAK, L"微休息");
                AppendMenu(hOptionMenu, MF_STRING | (timer_setting_locked(ID_MENU_ENABLE_POMODORO_COUNT) ? MF_GRAYED : 0) | (settings.enable_pomodoro_count ? MF_CHECKED : 0), ID_MENU_ENABLE_POMODORO_COUNT, L"番茄钟计数");
                AppendMenu(hOptionMenu, MF_STRING | (settings.no_idle ? MF_CHECKED : 0), ID_MENU_NO_IDLE, L"无待机");
                AppendMenu(hOptionMenu, MF_STRING | (timer_setting_locked(ID_MENU_ENABLE_OVERTIME) ? MF_GRAYED : 0) | (settings.enable_overtime_count_up ? MF_CHECKED : 0), ID_MENU_ENABLE_OVERTIME, L"超时正计时");
                AppendMenu(hOptionMenu, MF_STRING | (autostart_enabled ? MF_CHECKED : 0), 5, L"开机启动");
                AppendMenu(hOptionMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hOptionMenu, MF_STRING | (settings.default_pomodoro_is_long ? MF_CHECKED : 0), ID_MENU_DEFAULT_LONG_POMODORO, L"默认：长番茄钟");
                AppendMenu(hOptionMenu, MF_STRING | (!settings.default_pomodoro_is_long ? MF_CHECKED : 0), ID_MENU_DEFAULT_SHORT_POMODORO, L"默认：短番茄钟");
                AppendMenu(hOptionMenu, MF_STRING | (!settings.default_break_is_long ? MF_CHECKED : 0), ID_MENU_DEFAULT_SHORT_BREAK, L"默认：短休息");
                AppendMenu(hOptionMenu, MF_STRING | (settings.default_break_is_long ? MF_CHECKED : 0), ID_MENU_DEFAULT_LONG_BREAK, L"默认：长休息");

                AppendMenu(hDataOpsMenu, MF_STRING | (timer_setting_locked(ID_MENU_IMPORT_DATA) ? MF_GRAYED : 0), ID_MENU_IMPORT_DATA, L"导入数据");
                AppendMenu(hDataOpsMenu, MF_STRING, ID_MENU_EXPORT_DATA, L"导出数据");
                AppendMenu(hDataOpsMenu, MF_STRING, ID_MENU_RESET_DEFAULTS, L"恢复默认");

                AppendMenu(hDataStoreMenu, MF_STRING | (g_data_location_mode == DATA_LOC_DEFAULT ? MF_CHECKED : 0) | (timer_setting_locked(ID_MENU_DATA_LOC_DEFAULT) ? MF_GRAYED : 0), ID_MENU_DATA_LOC_DEFAULT, L"便携模式");
                AppendMenu(hDataStoreMenu, MF_STRING | (g_data_location_mode == DATA_LOC_ONEDRIVE ? MF_CHECKED : 0) | (timer_setting_locked(ID_MENU_DATA_LOC_ONEDRIVE) ? MF_GRAYED : 0), ID_MENU_DATA_LOC_ONEDRIVE, L"OneDrive");
                AppendMenu(hDataStoreMenu, MF_STRING | (g_data_location_mode == DATA_LOC_CUSTOM ? MF_CHECKED : 0) | (timer_setting_locked(ID_MENU_DATA_LOC_CUSTOM) ? MF_GRAYED : 0), ID_MENU_DATA_LOC_CUSTOM, L"自定义位置");

                    AppendMenu(hIdleMenu, MF_STRING | idleAvailability | ((timer_ui_is_ready() && timer_ui_resolve().mode == TIMER_LONG_POMODORO) ? MF_CHECKED : 0), ID_MENU_IDLE_POMODORO, L"长番茄钟");
                    AppendMenu(hIdleMenu, MF_STRING | idleAvailability | ((timer_ui_is_ready() && timer_ui_resolve().mode == TIMER_SHORT_POMODORO) ? MF_CHECKED : 0), ID_MENU_IDLE_SHORT_POMODORO, L"短番茄钟");
                    AppendMenu(hIdleMenu, MF_STRING | idleAvailability | ((timer_ui_is_ready() && timer_ui_resolve().mode == TIMER_SHORT_BREAK) ? MF_CHECKED : 0), ID_MENU_IDLE_SHORT_BREAK, L"短休息");
                    AppendMenu(hIdleMenu, MF_STRING | idleAvailability | ((timer_ui_is_ready() && timer_ui_resolve().mode == TIMER_LONG_BREAK) ? MF_CHECKED : 0), ID_MENU_IDLE_LONG_BREAK, L"长休息");
                    AppendMenu(hIdleMenu, MF_STRING | idleAvailability | ((timer_ui_is_ready() && timer_ui_resolve().mode == TIMER_COUNT_UP) ? MF_CHECKED : 0), ID_MENU_IDLE_COUNT_UP, L"正计时");
                    AppendMenu(hIdleMenu, MF_STRING | idleAvailability | ((timer_ui_is_ready() && timer_ui_resolve().mode == TIMER_CUSTOM) ? MF_CHECKED : 0), ID_MENU_IDLE_CUSTOM, L"自定义计时");

                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hControlMenu, L"会话");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hStartMenu, L"切换");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hIdleMenu, L"待机");
                AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hFullscreenMenu, L"全屏");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hColorMenu, L"预览");
                AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hAdjustMenu, L"调整");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hDurationMenu, L"时长");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hReminderMenu, L"提醒");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hOptionMenu, L"偏好");
                AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hDataStoreMenu, L"存储");
                AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hDataOpsMenu, L"备份");
                AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hMenu, MF_STRING, ID_MENU_REPORT, L"统计");
                AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
                AppendMenu(hMenu, MF_STRING, 8, L"退出");

                POINT pt;
                GetCursorPos(&pt);
                SetCursor(LoadCursor(NULL, IDC_ARROW));
                int cmd = track_popup_menu_dark(hMenu, hwnd, pt.x, pt.y);

                timer_sync_clock(hwnd);
                if (timer_ui_selection_locked(cmd) || timer_setting_locked(cmd)) cmd = 0;
                // Handle menu commands
                if (cmd >= ID_MENU_SCREEN_FIRST && cmd < ID_MENU_SCREEN_FIRST + FS_MAX_MONITORS)
                    fs_toggle_screen((size_t)(cmd - ID_MENU_SCREEN_FIRST));
                switch (cmd) {
                    case ID_MENU_FULLSCREEN:
                        fs_show_all();
                        break;
                    case ID_MENU_FULLSCREEN_EXIT:
                        fs_exit();
                        break;
                    case ID_MENU_MICRO_COLOR:
                        fs_show_color(hwnd, 6);
                        break;
                    case ID_MENU_FULLSCREEN_SIGNATURE:
                        fs_show_signature(hwnd);
                        break;
                    case ID_MENU_COLOR_FIRST:
                    case ID_MENU_COLOR_FIRST + 1:
                    case ID_MENU_COLOR_FIRST + 2:
                    case ID_MENU_COLOR_FIRST + 3:
                    case ID_MENU_COLOR_FIRST + 4:
                        fs_show_color(hwnd, cmd - ID_MENU_COLOR_FIRST);
                        break;
                    case ID_MENU_SIGNATURE_COLOR:
                        fs_show_color(hwnd, 5);
                        break;
                    case ID_MENU_FULLSCREEN_SHOW_SIGNATURE:
                        settings.fullscreen_show_signature = !settings.fullscreen_show_signature;
                        if (!save_settings()) settings.fullscreen_show_signature = !settings.fullscreen_show_signature;
                        fs_refresh();
                        break;
                    case ID_MENU_FULLSCREEN_SHOW_MOUSE_TIPS:
                        settings.fullscreen_show_mouse_tips = !settings.fullscreen_show_mouse_tips;
                        if (!save_settings()) settings.fullscreen_show_mouse_tips = !settings.fullscreen_show_mouse_tips;
                        if (fs_active) {
                            if (!settings.fullscreen_show_mouse_tips) {
                                fs_hud_visible = 0;
                                if (fs_count > 0) KillTimer(fs_windows[0], ID_FS_HUD_TIMER);
                            }
                            fs_refresh();
                        }
                        break;
                    case ID_MENU_COLOR_RESET:
                        fs_save_palette(fs_default_colors);
                        break;
                    case ID_MENU_FULLSCREEN_SHOW_TEXT:
                        settings.fullscreen_show_text = !settings.fullscreen_show_text;
                        if (!save_settings()) settings.fullscreen_show_text = !settings.fullscreen_show_text;
                        if (fs_active) fs_refresh();
                        break;
                    case ID_MENU_NO_IDLE:
                        settings.no_idle = !settings.no_idle;
                        if (!save_settings()) settings.no_idle = !settings.no_idle;
                        break;
                    case ID_MENU_COMPLETE_EARLY:
                        timer_complete_early(hwnd, menu_stage);
                        break;
                    case ID_MENU_START_CURRENT:
                        if (timer_ui_can_start()) timer_primary_action(hwnd);
                        break;
                    case ID_MENU_RESTORE_SNAPSHOT:
                        snapshot_restore(hwnd);
                        break;
                    case ID_MENU_PAUSE_RESUME:
                        timer_pause_toggle(hwnd);
                        break;
                    case ID_MENU_STOP: /* Legacy command is routed through the same primary action. */
                        timer_primary_action(hwnd);
                        break;
                    case 1: // Start long Pomodoro
                        start_mode_from_menu(hwnd, TIMER_LONG_POMODORO);
                        break;
                    case ID_MENU_START_SHORT_POMODORO:
                        start_mode_from_menu(hwnd, TIMER_SHORT_POMODORO);
                        break;
                    case 2: // Start Break
                        start_mode_from_menu(hwnd, TIMER_SHORT_BREAK);
                        break;
                    case 3: // Start Long Break
                        start_mode_from_menu(hwnd, TIMER_LONG_BREAK);
                        break;
                    case ID_MENU_START_COUNT_UP:
                        start_mode_from_menu(hwnd, TIMER_COUNT_UP);
                        break;
                    case ID_MENU_START_CUSTOM:
                        start_mode_from_menu(hwnd, TIMER_CUSTOM);
                        break;
                    case 4: // Toggle Clock Sound
                        settings.enable_clock_sound = !settings.enable_clock_sound;
                        if (!settings.enable_clock_sound) {
                            stop_clock_loop_sound();
                        } else if (is_running) {
                            start_clock_loop_sound();
                        }
                        save_settings();
                        break;
                    case ID_MENU_COMPLETION_SOUND:
                        settings.enable_completion_sound = !settings.enable_completion_sound;
                        save_settings();
                        break;
                    case 5: // Toggle Autostart
                        if (set_autostart(!autostart_enabled)) {
                            autostart_enabled = !autostart_enabled;
                        } else {
                            MessageBoxW(hwnd, L"开机启动设置失败。", L"错误", MB_OK | MB_ICONERROR);
                        }
                        break;
                    case ID_MENU_REMINDER_OFF:
                    case ID_MENU_REMINDER_POPUP:
                    case ID_MENU_REMINDER_STRONG: {
                        int selected = cmd - ID_MENU_REMINDER_OFF, previous = settings.reminder_mode;
                        if (selected == previous) break;
                        settings.reminder_mode = selected;
                        if (!save_settings()) { settings.reminder_mode = previous; break; }
                        sr_dismiss(1);
                        timer_apply_live_preferences();
                        break;
                    }
                    case ID_MENU_REPEAT_REMINDER: {
                        int previous = settings.enable_repeat_reminder;
                        settings.enable_repeat_reminder = !previous;
                        if (!save_settings()) settings.enable_repeat_reminder = previous;
                        else repeat_reminder_preferences_changed();
                        break;
                    }
                    case ID_MENU_REPEAT_INTERVAL: {
                        int previous = settings.repeat_reminder_interval_minutes, value = previous;
                        if (PromptForInteger(hwnd, L"重复提醒间隔", L"请输入分钟数:", value, 1, INT_MAX, &value) && value != settings.repeat_reminder_interval_minutes) {
                            previous = settings.repeat_reminder_interval_minutes;
                            settings.repeat_reminder_interval_minutes = value;
                            if (!save_settings()) settings.repeat_reminder_interval_minutes = previous;
                            else repeat_reminder_preferences_changed();
                        }
                        break;
                    }
                    case ID_MENU_ENABLE_MICRO_BREAK:
                        settings.enable_micro_break = !settings.enable_micro_break;
                        save_settings();
                        break;
                    case ID_MENU_MICRO_INTERVAL:
                    case ID_MENU_MICRO_DURATION: {
                        int value = cmd == ID_MENU_MICRO_INTERVAL ? settings.micro_break_interval_minutes : settings.micro_break_duration_minutes;
                        int maximum = MAX_TIMER_MINUTES;
                        if (PromptForInteger(hwnd, cmd == ID_MENU_MICRO_INTERVAL ? L"微休息间隔" : L"微休息时长", L"请输入分钟数:", value, 1, maximum, &value) &&
                            !timer_setting_locked(cmd)) {
                            if (cmd == ID_MENU_MICRO_INTERVAL) settings.micro_break_interval_minutes = value;
                            else settings.micro_break_duration_minutes = value;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_ENABLE_POMODORO_COUNT:
                        settings.enable_pomodoro_count = !settings.enable_pomodoro_count;
                        save_settings();
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_ENABLE_OVERTIME:
                        settings.enable_overtime_count_up = !settings.enable_overtime_count_up;
                        save_settings();
                        break;
                    case ID_MENU_DEFAULT_LONG_POMODORO:
                    case ID_MENU_DEFAULT_SHORT_POMODORO:
                        settings.default_pomodoro_is_long = (cmd == ID_MENU_DEFAULT_LONG_POMODORO);
                        timer_refresh_toast();
                        refresh_timer_icon_by_state(hwnd);
                        save_settings();
                        break;
                    case ID_MENU_DEFAULT_LONG_BREAK:
                    case ID_MENU_DEFAULT_SHORT_BREAK:
                        settings.default_break_is_long = (cmd == ID_MENU_DEFAULT_LONG_BREAK);
                        timer_refresh_toast();
                        refresh_timer_icon_by_state(hwnd);
                        save_settings();
                        break;
                    case ID_MENU_SET_POMODORO_DURATION: {
                        int minutes = settings.long_pomodoro_duration;
                        if (PromptForInteger(hwnd, L"长番茄钟时长", L"请输入长番茄钟时长:", minutes, 1, MAX_TIMER_MINUTES, &minutes)) {
                            settings.long_pomodoro_duration = minutes;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_SET_SHORT_POMODORO_DURATION: {
                        int minutes = settings.short_pomodoro_duration;
                        if (PromptForInteger(hwnd, L"短番茄钟时长", L"请输入短番茄钟时长:", minutes, 1, MAX_TIMER_MINUTES, &minutes)) {
                            settings.short_pomodoro_duration = minutes;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_SET_LONG_POMODORO_COUNT: {
                        int count = settings.long_pomodoro_count;
                        if (PromptForInteger(hwnd, L"长番茄钟番茄钟数", L"请输入长番茄钟完成后计入的番茄钟数(1-12):", count, 1, 12, &count) && !timer_setting_locked(ID_MENU_SET_LONG_POMODORO_COUNT)) {
                            settings.long_pomodoro_count = count;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_SET_SHORT_BREAK_DURATION: {
                        int minutes = settings.short_break_duration;
                        if (PromptForInteger(hwnd, L"短休息时长", L"请输入短休息时长:", minutes, 1, MAX_TIMER_MINUTES, &minutes)) {
                            settings.short_break_duration = minutes;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_SET_LONG_BREAK_DURATION: {
                        int minutes = settings.long_break_duration;
                        if (PromptForInteger(hwnd, L"长休息时长", L"请输入长休息时长:", minutes, 1, MAX_TIMER_MINUTES, &minutes)) {
                            settings.long_break_duration = minutes;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_SET_CUSTOM_DURATION: {
                        int minutes = settings.custom_duration;
                        if (PromptForInteger(hwnd, L"自定义时长", L"请输入自定义时长:", minutes, 1, MAX_TIMER_MINUTES, &minutes)) {
                            settings.custom_duration = minutes;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_SET_TOAST_COLLAPSE_SECONDS: {
                        int previous = settings.enable_toast_auto_collapse;
                        settings.enable_toast_auto_collapse = !previous;
                        if (!save_settings()) { settings.enable_toast_auto_collapse = previous; break; }
                        toast_update_auto_collapse();
                        break;
                    }
                    case ID_MENU_SET_TIME_BLOCK: {
                        int minutes = settings.adjust_block_minutes;
                        if (PromptForInteger(hwnd, L"步进分钟", L"请输入步进分钟数:", minutes, 1, MAX_TIMER_MINUTES, &minutes)) {
                            settings.adjust_block_minutes = minutes;
                            save_settings();
                        }
                        break;
                    }
                    case ID_MENU_IMPORT_DATA:
                        import_data_from_folder(hwnd);
                        break;
                    case ID_MENU_EXPORT_DATA:
                        export_data_to_folder(hwnd);
                        break;
                    case ID_MENU_RESET_DEFAULTS:
                        reset_defaults_keep_data();
                        timer_apply_live_preferences();
                        if (save_settings()) {
                            refresh_timer_icon_by_state(hwnd);
                            MessageBoxW(hwnd, L"已恢复默认配置。", L"提示", MB_OK | MB_ICONINFORMATION);
                        }
                        break;
                    case ID_MENU_DATA_LOC_DEFAULT:
                        switch_data_location(hwnd, DATA_LOC_DEFAULT, NULL);
                        break;
                    case ID_MENU_DATA_LOC_ONEDRIVE:
                        switch_data_location(hwnd, DATA_LOC_ONEDRIVE, NULL);
                        break;
                    case ID_MENU_DATA_LOC_CUSTOM: {
                        wchar_t picked[MAX_PATH] = L"";
                        if (choose_folder_dialog(hwnd, L"选择自定义位置", picked, MAX_PATH)) {
                            switch_data_location(hwnd, DATA_LOC_CUSTOM, picked);
                        }
                        break;
                    }
                    case ID_MENU_RESET_COUNT:
                        timer_correct_today_count(hwnd, 0);
                        break;
                    case ID_MENU_SET_TIME: {
                        if (!timer_can_edit_time()) break;
                        int minutes = is_count_up_timer ? remaining_seconds / 60 :
                            (remaining_seconds > 0 ? min(MAX_TIMER_MINUTES,1 + (remaining_seconds - 1) / 60) :
                            (settings.default_pomodoro_is_long ? get_long_pomodoro_duration() : settings.short_pomodoro_duration));
                        int minMinutes = is_count_up_timer ? 0 : 1;
                        int maxMinutes = MAX_TIMER_MINUTES;
                        const wchar_t* title = is_count_up_timer ? L"修改已计时时间" : L"修改剩余时间";
                        const wchar_t* label = is_count_up_timer ? L"请输入已计时分钟数（可为 0）" : L"请输入剩余分钟数";
                        unsigned generation = timer_stage_generation;
                        if (PromptForInteger(hwnd, title, label, minutes, minMinutes, maxMinutes, &minutes)) {
                            timer_sync_clock(hwnd);
                            if (generation == timer_stage_generation && timer_can_edit_time()) {
                                LONGLONG value = (LONGLONG)minutes * 60;
                                remaining_seconds = value > timer_time_cap() ? timer_time_cap() : (int)value;
                                timer_remainder_ms=0;timer_last_tick = GetTickCount64();
                                refresh_timer_icon_by_state(hwnd);
                            } else {
                                MessageBoxW(hwnd,L"计时阶段已变化，输入未应用。",L"提示",MB_OK|MB_ICONINFORMATION);
                            }
                        }
                        break;
                    }
                    case ID_MENU_PLUS_5_MIN:
                        if (timer_can_edit_time()) {
                            int maxSeconds = timer_time_cap();
                            int proposed=timer_saturating_add(remaining_seconds,settings.adjust_block_minutes*60);
                            remaining_seconds=clamp_int(proposed,is_count_up_timer ? 0 : 1,maxSeconds);
                            if(proposed==INT_MAX){timer_remainder_ms=0;timer_last_tick=GetTickCount64();}
                            refresh_timer_icon_by_state(hwnd);
                        } else {
                            MessageBoxW(hwnd, L"当前没有活动计时。", L"提示", MB_OK | MB_ICONINFORMATION);
                        }
                        break;
                    case ID_MENU_MINUS_5_MIN:
                        if (timer_can_edit_time()) {
                            int minSeconds = is_count_up_timer ? 0 : 1;
                            int maxSeconds = timer_time_cap();
                            int proposed=remaining_seconds-settings.adjust_block_minutes*60;
                            remaining_seconds=clamp_int(proposed,minSeconds,maxSeconds);
                            if(remaining_seconds!=proposed){timer_remainder_ms=0;timer_last_tick=GetTickCount64();}
                            refresh_timer_icon_by_state(hwnd);
                        } else {
                            MessageBoxW(hwnd, L"当前没有活动计时。", L"提示", MB_OK | MB_ICONINFORMATION);
                        }
                        break;
                    case ID_MENU_SET_COUNT: {
                        int count = get_today_count_from_storage();
                        if (PromptForInteger(hwnd, L"修改今日番茄数", L"请输入今日已完成番茄钟数量(0-9999):", count, 0, 9999, &count))
                            timer_correct_today_count(hwnd, count);
                        break;
                    }
                    case ID_MENU_IDLE_POMODORO:
                        timer_select_idle();
                        completed_pending_mode = TIMER_NONE;
                        close_toast_notification_if_open();
                        ++timer_stage_generation; repeat_reminder_cancel();
                        sr_validate();
                        if (is_running || is_paused) {
                            stop_timer_clock();
                            is_paused = 0;
                            current_timer_mode = TIMER_NONE;
                            remaining_seconds = 0;
                            clear_count_up_state();
                            clear_overtime_state();
                        }
                        idle_mode = IDLE_POMODORO;
                        idle_pomodoro_is_long = 1;
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_IDLE_SHORT_POMODORO:
                        timer_select_idle();
                        completed_pending_mode = TIMER_NONE;
                        close_toast_notification_if_open();
                        ++timer_stage_generation; repeat_reminder_cancel();
                        sr_validate();
                        if (is_running || is_paused) {
                            stop_timer_clock();
                            is_paused = 0;
                            current_timer_mode = TIMER_NONE;
                            remaining_seconds = 0;
                            clear_count_up_state();
                            clear_overtime_state();
                        }
                        idle_mode = IDLE_POMODORO;
                        idle_pomodoro_is_long = 0;
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_IDLE_SHORT_BREAK:
                        timer_select_idle();
                        completed_pending_mode = TIMER_NONE;
                        close_toast_notification_if_open();
                        ++timer_stage_generation; repeat_reminder_cancel();
                        sr_validate();
                        if (is_running || is_paused) {
                            stop_timer_clock();
                            is_paused = 0;
                            current_timer_mode = TIMER_NONE;
                            remaining_seconds = 0;
                            clear_count_up_state();
                            clear_overtime_state();
                        }
                        idle_mode = IDLE_BREAK;
                        idle_break_is_long = 0;
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_IDLE_LONG_BREAK:
                        timer_select_idle();
                        completed_pending_mode = TIMER_NONE;
                        close_toast_notification_if_open();
                        ++timer_stage_generation; repeat_reminder_cancel();
                        sr_validate();
                        if (is_running || is_paused) {
                            stop_timer_clock();
                            is_paused = 0;
                            current_timer_mode = TIMER_NONE;
                            remaining_seconds = 0;
                            clear_count_up_state();
                            clear_overtime_state();
                        }
                        idle_mode = IDLE_BREAK;
                        idle_break_is_long = 1;
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_IDLE_COUNT_UP:
                        timer_select_idle();
                        completed_pending_mode = TIMER_NONE;
                        close_toast_notification_if_open();
                        ++timer_stage_generation; repeat_reminder_cancel();
                        sr_validate();
                        if (is_running || is_paused) {
                            stop_timer_clock();
                            is_paused = 0;
                            current_timer_mode = TIMER_NONE;
                            remaining_seconds = 0;
                            clear_count_up_state();
                            clear_overtime_state();
                        }
                        idle_mode = IDLE_COUNT_UP;
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_IDLE_CUSTOM:
                        timer_select_idle();
                        completed_pending_mode = TIMER_NONE;
                        close_toast_notification_if_open();
                        ++timer_stage_generation; repeat_reminder_cancel();
                        sr_validate();
                        if (is_running || is_paused) {
                            stop_timer_clock();
                            is_paused = 0;
                            current_timer_mode = TIMER_NONE;
                            remaining_seconds = 0;
                            clear_count_up_state();
                            clear_overtime_state();
                        }
                        idle_mode = IDLE_CUSTOM;
                        refresh_timer_icon_by_state(hwnd);
                        break;
                    case ID_MENU_REPORT:
                        generate_and_open_report(hwnd);
                        break;
                    case 8: // Exit
                        DestroyWindow(hwnd);
                        break;
                }
                DestroyMenu(hMenu);
                g_hMenu = NULL;
                ui_menu_end();
                /* Default durations may change the ready view while no clock is running. */
                if (cmd && cmd!=ID_MENU_START_CURRENT && cmd!=ID_MENU_STOP &&
                    cmd!=ID_MENU_COMPLETE_EARLY && IsWindow(hwnd)) {
                    refresh_timer_icon_by_state(hwnd);
                    if (fs_active) fs_refresh();
                }

            }
            break;
        case WM_FS_COMPLETED:
            if (fs_active && (LONG)lParam == InterlockedCompareExchange(&fs_session, 0, 0) && !is_running && !is_paused) {
                fs_completed_mode = (TimerMode)wParam;
                fs_refresh();
            }
            return 0;
        case WM_FS_MAINTAIN_LAYER:
            InterlockedExchange(&fs_maintain_scheduled, 0);
            fs_maintain_layer((int)wParam);
            return 0;
        case 0x02E0: /* Main/tray DPI changed. */
            refresh_timer_icon_by_state(hwnd);return 0;
        case WM_DISPLAYCHANGE:
            td_cancel();refresh_timer_icon_by_state(hwnd);
            if (sr_active()) sr_reconcile();
            if (fs_active) SetTimer(hwnd, ID_FS_LAYOUT, 200, NULL);
            return 0;
        case WM_FS_LAYOUT:
            if (sr_active()) sr_reconcile();
            if (fs_active) SetTimer(hwnd, ID_FS_LAYOUT, 200, NULL);
            return 0;
        case WM_TRAY_DRAG_INPUT:
            td_input((DWORD)wParam);
            return 0;
        case WM_ENTERMENULOOP:
            fs_in_menu_loop = 1;
            if (fs_count > 0 && fs_windows && fs_windows[0]) {
                KillTimer(fs_windows[0], ID_FS_HUD_TIMER);
            }
            SetCursor(LoadCursor(NULL, IDC_ARROW));
            return 0;
        case WM_EXITMENULOOP:
            fs_in_menu_loop = 0;
            return 0;
        case WM_TIMER:
            if (wParam == ID_LAYER_GUARD_TIMER) { fs_maintain_layer(0);return 0; }
            if (wParam == ID_REPEAT_REMINDER_TIMER) { repeat_reminder_tick(GetTickCount64()); return 0; }
            if (wParam == ID_STRONG_REMINDER_TIMER) { sr_tick(); return 0; }
            if (wParam == ID_TIMER_CLOCK) { timer_sync_clock(hwnd); return 0; }
            if (wParam == ID_FS_REFRESH) { fs_refresh(); return 0; }
            if (wParam == ID_FS_LAYOUT) { KillTimer(hwnd, ID_FS_LAYOUT); fs_build_windows(); return 0; }
            if (wParam == ID_MAIN_DAY_SYNC_TIMER) {
                stats_start_async_refresh(hwnd);
                return 0;
            }
            if (wParam == ID_TRAY_RETRY_TIMER) {
                refresh_timer_icon_by_state(hwnd);return 0;
            }
            break;
        case WM_DESTROY:
            // Clean up before exit
            snapshot_clear();
            repeat_reminder_cancel();
            td_stop();
            sr_dismiss(0);
            fs_shutdown();
            KillTimer(hwnd, ID_MAIN_DAY_SYNC_TIMER);
            stats_shutdown_async();
            tray_cancel_retry(hwnd);
            stop_timer_clock();
            is_paused = 0;
            if (g_settings_lock_ready) {
                DeleteCriticalSection(&g_settings_file_lock);
                g_settings_lock_ready = 0;
            }
            Shell_NotifyIcon(NIM_DELETE, &nid);
            PostQuitMessage(0);
            break;
        case WM_TOAST_NOTIFY:
            if (!is_paused && (unsigned)lParam == timer_stage_generation && settings.reminder_mode == notification_reminder_mode && notification_handled_generation != timer_stage_generation) {
                notification_handled_generation = timer_stage_generation;
                if (settings.reminder_mode == 2) {
                    if (strong_handled_generation != timer_stage_generation) {
                        strong_handled_generation = timer_stage_generation;
                        if (!sr_start()) ShowCompletionNotification(hwnd, (int)wParam);
                    }
                } else if (settings.reminder_mode == 1 && !fs_active)
                    ShowCompletionNotification(hwnd, (int)wParam);
            }
            return 0;
        case WM_STATS_SCAN_DONE:
            stats_handle_scan_done(hwnd, (StatsScanResult *)lParam);
            return 0;
        case WM_STATS_READ_FAILED:
            if(stats_read_warning==1)MessageBoxW(hwnd,L"统计暂时无法完整读取，已保留上次有效显示。请检查数据文件是否被占用。",L"统计读取失败",MB_OK|MB_ICONERROR);
            return 0;
        case WM_SETTINGS_RECOVERY_FAILED:
            MessageBoxW(hwnd,wParam?L"设置已保存，备份更新失败。可用恢复文件已保留。":L"已读取可用配置，但文件恢复未完整完成。可用恢复文件已保留。",L"配置恢复提示",MB_OK|MB_ICONWARNING);
            return 0;
        case WM_STATS_SAVE_FAILED:
            if (wParam) {
                MessageBoxW(hwnd,L"OneDrive 暂不可写。本次完成记录已保存在本机，每 30 秒及下次启动时重试。请勿重复补记。",L"统计待同步",MB_OK|MB_ICONINFORMATION);
                return 0;
            }
            MessageBoxW(hwnd, L"本次番茄统计保存失败，请检查数据目录；可通过修改今日番茄数修正。", L"统计保存失败", MB_OK | MB_ICONERROR);
            return 0;
        case WM_SETTINGS_SAVE_FAILED:
            if (wParam) {
                MessageBoxW(hwnd,L"OneDrive 配置已变化或暂不可读，未覆盖它。本次设置另存为数据目录内的 *.conflict.json。请同步完成后重新打开番茄钟。",L"保留了两份配置",MB_OK|MB_ICONWARNING);
                return 0;
            }
            MessageBoxW(hwnd,
                L"配置保存失败。请检查当前数据目录是否可写、磁盘空间是否充足，或 OneDrive 是否可用。",
                L"保存失败", MB_OK | MB_ICONERROR);
            return 0;
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
            refresh_menu_theme();
            return 0;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Load settings from file
#include "settings_json.h"
static int extract_json_int(const char* buf, const char* key, int defaultValue) {
    const char *pos = settings_json_find(buf, key);
    int value;
    return pos && settings_json_number(&pos, &value) ? value : defaultValue;
}

static int read_settings_json_buffer(char *buf,size_t size) {
    if (!adopting_directory) return config_recover_read(buf,size);
    if (!adoption_config[0] || strlen(adoption_config)>=size) return 0;
    strcpy(buf,adoption_config);
    return 1;
}

void load_settings() {
    if (g_settings_lock_ready) EnterCriticalSection(&g_settings_file_lock);

    settings.long_pomodoro_duration = 90;
    settings.long_pomodoro_count = 2;
    settings.short_pomodoro_duration = 45;
    settings.short_break_duration = 5;
    settings.long_break_duration = 15;
    settings.custom_duration = 10;
    settings.adjust_block_minutes = 5;
    settings.enable_toast_auto_collapse = 1;
    settings.enable_clock_sound = 0;
    settings.enable_completion_sound = 1;
    settings.reminder_mode = 1;
    settings.default_pomodoro_is_long = 1;
    settings.default_break_is_long = 0;
    settings.enable_pomodoro_count = 1;
    settings.enable_overtime_count_up = 1;
    settings.no_idle = 0;
    settings.enable_micro_break = 0;
    settings.micro_break_interval_minutes = 15;
    settings.micro_break_duration_minutes = 1;
    settings.enable_repeat_reminder = 1;
    settings.repeat_reminder_interval_minutes = 5;
    memcpy(settings.fullscreen_colors, fs_default_colors, sizeof(fs_default_colors));
    memcpy(settings.fullscreen_scales, fs_default_scales, sizeof(fs_default_scales));
    {
        int i;
        for (i = 0; i < FS_COLOR_COUNT; ++i) wcscpy(settings.fullscreen_fonts[i], fs_default_fonts[i]);
    }
    settings.fullscreen_show_text = 1;
    settings.fullscreen_show_signature = 1;
    settings.fullscreen_show_mouse_tips = 1;
    settings.fullscreen_signature[0] = 0;
    pomodoro_count = 0;
    idle_mode = IDLE_POMODORO;
    idle_pomodoro_is_long = 1;
    idle_break_is_long = 0;

    {
        char buf[8192] = {0};
        preferences_saved=0;
        config_baseline("");
        if (read_settings_json_buffer(buf, sizeof(buf))) {
            config_baseline(buf);
            settings.long_pomodoro_duration = extract_json_int(buf, "\"long_pomodoro_duration\"",
                extract_json_int(buf, "\"pomodoro_duration\"", settings.long_pomodoro_duration));
            settings.short_pomodoro_duration = extract_json_int(buf, "\"short_pomodoro_duration\"", settings.short_pomodoro_duration);
            settings.long_pomodoro_count = extract_json_int(buf, "\"long_pomodoro_count\"", settings.long_pomodoro_count);
            settings.short_break_duration = extract_json_int(buf, "\"short_break_duration\"", settings.short_break_duration);
            settings.long_break_duration = extract_json_int(buf, "\"long_break_duration\"", settings.long_break_duration);
            settings.custom_duration = extract_json_int(buf, "\"custom_duration\"", settings.custom_duration);
            settings.adjust_block_minutes = extract_json_int(buf, "\"adjust_block_minutes\"", settings.adjust_block_minutes);
            settings.enable_toast_auto_collapse = extract_json_int(buf, "\"enable_toast_auto_collapse\"",
                extract_json_int(buf, "\"toast_auto_collapse_seconds\"", 10) > 0) ? 1 : 0;
            settings.enable_clock_sound = extract_json_int(buf, "\"enable_clock_sound\"", settings.enable_clock_sound);
            settings.enable_completion_sound = extract_json_int(buf, "\"enable_completion_sound\"", settings.enable_completion_sound);
            settings.reminder_mode = extract_json_int(buf, "\"reminder_mode\"",
                extract_json_int(buf, "\"show_completion_dialog\"", 1) ? 1 : 0);
            settings.default_pomodoro_is_long = extract_json_int(buf, "\"default_pomodoro_is_long\"", settings.default_pomodoro_is_long);
            settings.default_break_is_long = extract_json_int(buf, "\"default_break_is_long\"", settings.default_break_is_long);
            settings.enable_pomodoro_count = extract_json_int(buf, "\"enable_pomodoro_count\"", settings.enable_pomodoro_count);
            settings.enable_repeat_reminder = extract_json_int(buf, "\"enable_repeat_reminder\"", 1);
            settings.repeat_reminder_interval_minutes = extract_json_int(buf, "\"repeat_reminder_interval_minutes\"", 5);
            settings.enable_micro_break = extract_json_int(buf, "\"enable_micro_break\"", 0);
            settings.micro_break_interval_minutes = extract_json_int(buf, "\"micro_break_interval_minutes\"", 15);
            settings.micro_break_duration_minutes = extract_json_int(buf, "\"micro_break_duration_minutes\"", 1);
            settings.no_idle = !!extract_json_int(buf, "\"no_idle\"", 0);
            settings.enable_overtime_count_up = extract_json_int(buf, "\"enable_overtime_count_up\"", settings.enable_overtime_count_up);
            {
                int i;
                for (i = 0; i < FS_COLOR_COUNT; ++i) {
                    int rgb = extract_json_int(buf, fs_color_keys[i], fs_default_colors[i]);
                    settings.fullscreen_colors[i] = rgb >= 0 && rgb <= 0xFFFFFF ? rgb : fs_default_colors[i];
                    int scale = extract_json_int(buf, fs_scale_keys[i], fs_default_scales[i]);
                    settings.fullscreen_scales[i] = scale >= 50 && scale <= 200 ? scale : fs_default_scales[i];
                    const char *font_pos = settings_json_find(buf, fs_font_keys[i]);
                    if (!font_pos || !settings_json_string(&font_pos, settings.fullscreen_fonts[i], 32) || !settings.fullscreen_fonts[i][0]) {
                        wcscpy(settings.fullscreen_fonts[i], fs_default_fonts[i]);
                    }
                }
            }
            settings.fullscreen_show_text = extract_json_int(buf, "\"fullscreen_show_text\"", 1) ? 1 : 0;
            settings.fullscreen_show_signature = extract_json_int(buf, "\"fullscreen_show_signature\"", 1) ? 1 : 0;
            settings.fullscreen_show_mouse_tips = extract_json_int(buf, "\"fullscreen_show_mouse_tips\"", 1) ? 1 : 0;
            {
                const char *signature = settings_json_find(buf, "\"fullscreen_signature\"");
                if (!signature || !settings_json_string(&signature, settings.fullscreen_signature, FS_SIGNATURE_CAPACITY) ||
                    !fs_signature_valid(settings.fullscreen_signature)) settings.fullscreen_signature[0] = 0;
            }
            pomodoro_count = extract_json_int(buf, "\"pomodoro_count\"", pomodoro_count);
            idle_mode = (IdleMode)extract_json_int(buf, "\"idle_mode\"", (int)idle_mode);
            idle_pomodoro_is_long = extract_json_int(buf, "\"idle_pomodoro_is_long\"", idle_pomodoro_is_long);
            idle_break_is_long = extract_json_int(buf, "\"idle_break_is_long\"", idle_break_is_long);
        }
    }

    settings.long_pomodoro_duration = clamp_int(settings.long_pomodoro_duration, 1, MAX_TIMER_MINUTES);
    settings.short_pomodoro_duration = clamp_int(settings.short_pomodoro_duration, 1, MAX_TIMER_MINUTES);
    settings.long_pomodoro_count = clamp_int(settings.long_pomodoro_count, 1, 12);
    settings.short_break_duration = clamp_int(settings.short_break_duration, 1, MAX_TIMER_MINUTES);
    settings.long_break_duration = clamp_int(settings.long_break_duration, 1, MAX_TIMER_MINUTES);
    settings.custom_duration = clamp_int(settings.custom_duration, 1, MAX_TIMER_MINUTES);
    settings.adjust_block_minutes = clamp_int(settings.adjust_block_minutes, 1, MAX_TIMER_MINUTES);
    settings.enable_toast_auto_collapse = !!settings.enable_toast_auto_collapse;
    settings.enable_clock_sound = settings.enable_clock_sound ? 1 : 0;
    settings.enable_completion_sound = settings.enable_completion_sound ? 1 : 0;
    if (settings.reminder_mode < 0 || settings.reminder_mode > 2) settings.reminder_mode = 1;
    settings.default_pomodoro_is_long = settings.default_pomodoro_is_long ? 1 : 0;
    settings.default_break_is_long = settings.default_break_is_long ? 1 : 0;
    settings.enable_pomodoro_count = settings.enable_pomodoro_count ? 1 : 0;
    settings.enable_overtime_count_up = settings.enable_overtime_count_up ? 1 : 0;
    settings.enable_repeat_reminder = !!settings.enable_repeat_reminder;
    settings.repeat_reminder_interval_minutes = clamp_int(settings.repeat_reminder_interval_minutes, 1, INT_MAX);
    settings.enable_micro_break = settings.enable_micro_break ? 1 : 0;
    settings.micro_break_interval_minutes = clamp_int(settings.micro_break_interval_minutes, 1, MAX_TIMER_MINUTES);
    settings.micro_break_duration_minutes = clamp_int(settings.micro_break_duration_minutes, 1, MAX_TIMER_MINUTES);
    pomodoro_count = clamp_int(pomodoro_count, 0, 9999);
    if (idle_mode != IDLE_POMODORO && idle_mode != IDLE_BREAK && idle_mode != IDLE_CUSTOM && idle_mode != IDLE_COUNT_UP) {
        idle_mode = IDLE_POMODORO;
    }
    idle_pomodoro_is_long = idle_pomodoro_is_long ? 1 : 0;
    idle_break_is_long = idle_break_is_long ? 1 : 0;

    if (loaded_config[0] && !config_warning) {
        persisted_preferences=settings;
        preferences_saved=1;
    }
    if (g_settings_lock_ready) LeaveCriticalSection(&g_settings_file_lock);
}

// Save settings to file
int save_settings(void) {
    int saved = 0;
    int writeOk = 0;
    int longDuration = settings.long_pomodoro_duration;

    if (g_settings_lock_ready) EnterCriticalSection(&g_settings_file_lock);

    int same_path = !_wcsicmp(loaded_config_path,g_settings_path);
    if (same_path && preferences_saved && !memcmp(&persisted_preferences,&settings,sizeof(settings)) &&
        config_matches(g_settings_path,loaded_config) && config_matches(g_settings_bak_path,loaded_config)) {
        if (g_settings_lock_ready) LeaveCriticalSection(&g_settings_file_lock);
        return 1;
    }
    int conflict=0;
    wchar_t staged[MAX_PATH]={0};
    FILE* fp=GetTempFileNameW(g_data_dir,L"pmc",0,staged)?_wfopen(staged,L"wb"):NULL;
    if (fp) {
        writeOk = fprintf(fp, "{\"pomodoro_duration\":%d,\"long_pomodoro_duration\":%d,\"long_pomodoro_count\":%d,\"short_pomodoro_duration\":%d,\"short_break_duration\":%d,\"long_break_duration\":%d,\"custom_duration\":%d,\"adjust_block_minutes\":%d,\"enable_toast_auto_collapse\":%d,\"enable_clock_sound\":%d,\"enable_completion_sound\":%d,\"reminder_mode\":%d,\"default_pomodoro_is_long\":%d,\"default_break_is_long\":%d,\"enable_pomodoro_count\":%d,\"enable_overtime_count_up\":%d,\"pomodoro_count\":0,\"fullscreen_focus_color\":%d,\"fullscreen_break_color\":%d,\"fullscreen_count_up_color\":%d,\"fullscreen_custom_color\":%d,\"fullscreen_overtime_color\":%d,\"fullscreen_signature_color\":%d,\"fullscreen_focus_scale\":%d,\"fullscreen_break_scale\":%d,\"fullscreen_count_up_scale\":%d,\"fullscreen_custom_scale\":%d,\"fullscreen_overtime_scale\":%d,\"fullscreen_signature_scale\":%d,\"fullscreen_show_text\":%d,\"fullscreen_show_signature\":%d,\"fullscreen_show_mouse_tips\":%d",
            longDuration, longDuration, settings.long_pomodoro_count, settings.short_pomodoro_duration,
            settings.short_break_duration, settings.long_break_duration, settings.custom_duration,
            settings.adjust_block_minutes, settings.enable_toast_auto_collapse, settings.enable_clock_sound,
            settings.enable_completion_sound, settings.reminder_mode, settings.default_pomodoro_is_long,
            settings.default_break_is_long, settings.enable_pomodoro_count, settings.enable_overtime_count_up,
            settings.fullscreen_colors[0], settings.fullscreen_colors[1], settings.fullscreen_colors[2],
            settings.fullscreen_colors[3], settings.fullscreen_colors[4], settings.fullscreen_colors[5],
            settings.fullscreen_scales[0], settings.fullscreen_scales[1], settings.fullscreen_scales[2],
            settings.fullscreen_scales[3], settings.fullscreen_scales[4], settings.fullscreen_scales[5],
            settings.fullscreen_show_text, settings.fullscreen_show_signature, settings.fullscreen_show_mouse_tips) >= 0;
        {
            int i;
            if (writeOk) writeOk = fprintf(fp, ",\"enable_micro_break\":%d,\"micro_break_interval_minutes\":%d,\"micro_break_duration_minutes\":%d,\"fullscreen_micro_break_color\":%d,\"fullscreen_micro_break_scale\":%d",
                settings.enable_micro_break, settings.micro_break_interval_minutes, settings.micro_break_duration_minutes,
                settings.fullscreen_colors[6], settings.fullscreen_scales[6]) >= 0;
            for (i = 0; writeOk && i < FS_COLOR_COUNT; ++i) {
                writeOk = fprintf(fp, ",%s:", fs_font_keys[i]) >= 0 &&
                          settings_json_write_string(fp, settings.fullscreen_fonts[i]);
            }
        }
        if (writeOk) writeOk = fprintf(fp, ",\"no_idle\":%d,\"enable_repeat_reminder\":%d,\"repeat_reminder_interval_minutes\":%d", settings.no_idle, settings.enable_repeat_reminder, settings.repeat_reminder_interval_minutes) >= 0;
        if (writeOk) writeOk = fprintf(fp, ",\"fullscreen_signature\":") >= 0 &&
                               settings_json_write_string(fp, settings.fullscreen_signature) &&
                               fputc('}', fp) != EOF;
        if (writeOk && fflush(fp) != 0) writeOk = 0;
        if (writeOk && _commit(_fileno(fp)) != 0) writeOk = 0;
        if (fclose(fp) != 0) writeOk = 0;

        if(writeOk){char bytes[8192];
            int valid=config_read_valid(staged,bytes,sizeof(bytes));
            if (valid && same_path && g_data_location_mode==DATA_LOC_ONEDRIVE) {
                DWORD attr=GetFileAttributesW(g_settings_path);
                int missing=attr==INVALID_FILE_ATTRIBUTES && GetLastError()==ERROR_FILE_NOT_FOUND;
                if ((missing && loaded_config[0] && !config_matches(g_settings_bak_path,loaded_config) &&
                     !config_matches(g_settings_tmp_path,loaded_config)) ||
                    (!missing && (!loaded_config[0] || !config_matches(g_settings_path,loaded_config)))) {
                    // Keep both versions. Do not publish stale preferences to the shared primary.
                    wchar_t recovery[MAX_PATH];
                    if (swprintf(recovery,MAX_PATH,L"%ls.conflict.json",staged)>0 &&
                        MoveFileExW(staged,recovery,MOVEFILE_WRITE_THROUGH)) {
                        conflict=1;
                        staged[0]=0;
                    }
                    valid=0;
                }
            }
            if(valid && config_write_atomic(g_settings_tmp_path,bytes)){
                saved=config_write_atomic(g_settings_path,bytes);
                if(saved){
                    config_baseline(bytes);
                    persisted_preferences=settings;
                    preferences_saved=1;
                    int backup=config_write_atomic(g_settings_bak_path,bytes);
                    if(backup&&config_matches(g_settings_path,bytes)&&config_matches(g_settings_bak_path,bytes)){
                        if(config_matches(g_settings_tmp_path,bytes))DeleteFileW(g_settings_tmp_path);config_warning=0;
                    }else config_warn(1);
                }
            }
        }
    }
    if(staged[0])DeleteFileW(staged);

    if (g_settings_lock_ready) LeaveCriticalSection(&g_settings_file_lock);

    if (!saved) {
        OutputDebugStringA("Failed to save pomodoro_settings.json\n");
        if (g_main_hwnd) {
            PostMessageW(g_main_hwnd, WM_SETTINGS_SAVE_FAILED, conflict, 0);
        } else {
            MessageBoxW(NULL,
                L"配置保存失败。请检查数据目录写入权限、磁盘空间或 OneDrive 状态。",
                L"保存失败", MB_OK | MB_ICONERROR);
        }
    }
    return saved;
}

// Main entry point
int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    {
        typedef BOOL (WINAPI *SetProcessDpiContextFn)(HANDLE);
        SetProcessDpiContextFn setContext = (SetProcessDpiContextFn)(void*)GetProcAddress(
            GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext");
        if (setContext) {
            setContext((HANDLE)(INT_PTR)-4);
        }
    }

    init_dark_mode();

    HANDLE hEvent = CreateEventW(NULL, TRUE, FALSE, L"PomodoroTimerEvent");
    if (!hEvent) {
        MessageBoxW(NULL, L"无法创建程序单实例标识。", L"启动失败", MB_OK | MB_ICONERROR);
        return 1;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        UINT taskbarMsg = RegisterWindowMessageW(L"TaskbarCreated");
        HWND existingHwnd = FindWindowW(L"Pomodoro", L"Pomodoro");
        if (existingHwnd && taskbarMsg) {
            PostMessageW(existingHwnd, taskbarMsg, 0, 0);
        }
        CloseHandle(hEvent);
        return 0;
    }

    // Initialize
    init_system_metrics();
    InitializeCriticalSection(&g_settings_file_lock);
    g_settings_lock_ready = 1;
    load_data_location_from_registry();
    flush_cloud_credits();
    load_settings_preserving_runtime();
    pomodoro_count = get_today_count_from_storage();
    refresh_today_count_if_day_changed(NULL, 1);
    // Startup begins with the user's selected default Pomodoro mode.
    idle_mode = IDLE_POMODORO;
    idle_pomodoro_is_long = settings.default_pomodoro_is_long;
    idle_break_is_long = settings.default_break_is_long;
    autostart_enabled = is_autostart_enabled();

    // Force Simplified Chinese UI text pack.
    g_lang = &lang_en;

    // Create window class
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"Pomodoro";
    if (!RegisterClassW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        MessageBoxW(NULL, L"程序窗口类注册失败。", L"启动失败", MB_OK | MB_ICONERROR);
        DeleteCriticalSection(&g_settings_file_lock);
        g_settings_lock_ready = 0;
        CloseHandle(hEvent);
        return 1;
    }

    // Create invisible window
    HWND hwnd = CreateWindowW(L"Pomodoro", L"Pomodoro", 0, 0, 0, 0, 0, NULL, NULL, hInstance, NULL);
    if (!hwnd) {
        MessageBoxW(NULL, L"程序主窗口创建失败。", L"启动失败", MB_OK | MB_ICONERROR);
        DeleteCriticalSection(&g_settings_file_lock);
        g_settings_lock_ready = 0;
        CloseHandle(hEvent);
        return 1;
    }
    apply_dark_mode_to_window(hwnd);
    g_main_hwnd = hwnd;
    g_taskbar_created_message = RegisterWindowMessageW(L"TaskbarCreated");

    // Setup tray icon
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = hwnd;
    nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = WM_USER + 1;
    nid.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wcsncpy(nid.szTip, g_lang->tooltip_pomodoro, sizeof(nid.szTip)/sizeof(nid.szTip[0]) - 1);
    nid.szTip[sizeof(nid.szTip)/sizeof(nid.szTip[0]) - 1] = L'\0';
    if (!Shell_NotifyIconW(NIM_ADD, &nid)) {
        tray_schedule_retry(hwnd);
    }

    // Show initial icon (skip idle play icon when no_idle will auto-start immediately).
    if (!settings.no_idle) update_tray_icon(hwnd, L"\u25BA", pomodoro_count, 0);
    if (!strcmp(lpCmdLine, "--tray-drag-log")) td_open_log();
    if (!td_start(hwnd)) {
        MessageBoxW(hwnd, L"无法启用托盘拖动全屏。仍可通过中键或全屏菜单操作。", L"番茄钟", MB_OK | MB_ICONWARNING);
    }

    if (g_data_location_mode==DATA_LOC_DEFAULT && !directory_has_data_files(g_data_dir)) {
        wchar_t cloud[MAX_PATH];
        if (resolve_data_dir_for_mode(DATA_LOC_ONEDRIVE,NULL,cloud,MAX_PATH) &&
            directory_has_data_files(cloud) && probe_existing_data(cloud)) {
            if (switch_data_location(hwnd,DATA_LOC_ONEDRIVE,NULL)) {
                idle_pomodoro_is_long=settings.default_pomodoro_is_long;
                idle_break_is_long=settings.default_break_is_long;
                refresh_timer_icon_by_state(hwnd);
            }
        }
    }
    timer_apply_startup_state(hwnd);

    // Main message loop
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Clean up
    if (last_icon) {
        DestroyIcon(last_icon);
        last_icon = NULL;
    }
    CloseHandle(hEvent);

    return 0;
}

// Some toolchains (including portable LLVM-based ones) look for wWinMain
// when building Unicode Windows apps. Route it to the existing WinMain.
#ifndef _MSC_VER
int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PWSTR lpCmdLine, _In_ int nCmdShow) {
    (void)lpCmdLine;
    return WinMain(hInstance, hPrevInstance, NULL, nCmdShow);
}
#endif
