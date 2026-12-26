#ifndef POMODORO_REPEAT_REMINDER_H
#define POMODORO_REPEAT_REMINDER_H

/* Main-thread only. A notification owns a stage, not a second completion. */
static struct {
    int valid, armed, interval_minutes;
    unsigned generation;
    TimerMode source;
    ULONGLONG due, remaining_ms;
    int frozen;
} repeat_reminder;

typedef struct {
    int valid, armed, interval_minutes;
    TimerMode source;
    ULONGLONG remaining_ms;
} RepeatReminderSnapshot;

static void repeat_reminder_cancel(void) {
    KillTimer(g_main_hwnd, ID_REPEAT_REMINDER_TIMER);
    memset(&repeat_reminder, 0, sizeof(repeat_reminder));
}

static int repeat_reminder_valid(void) {
    return repeat_reminder.valid && repeat_reminder.generation == timer_stage_generation;
}

static void repeat_reminder_event(TimerMode source) {
    repeat_reminder_cancel();
    repeat_reminder.valid = 1;
    repeat_reminder.generation = timer_stage_generation;
    repeat_reminder.source = source;
}

static int repeat_reminder_schedule(ULONGLONG now, ULONGLONG delay) {
    repeat_reminder.due = now + delay;
    repeat_reminder.interval_minutes = settings.repeat_reminder_interval_minutes;
    repeat_reminder.frozen = is_paused && is_overtime;
    repeat_reminder.remaining_ms = delay;
    // Snapshot recovery must report scheduling failures even when the clock failed to start.
    repeat_reminder.armed = SetTimer(g_main_hwnd, ID_REPEAT_REMINDER_TIMER, 1000, NULL) != 0;
    if (repeat_reminder.frozen && repeat_reminder.armed) KillTimer(g_main_hwnd, ID_REPEAT_REMINDER_TIMER);
    if (!repeat_reminder.armed) repeat_reminder.frozen = 0;
    if (!repeat_reminder.armed)
        MessageBoxW(g_main_hwnd, L"无法安排重复提醒。", L"提醒失败", MB_OK | MB_ICONERROR);
    return repeat_reminder.armed;
}

static void repeat_reminder_arm(void) {
    if (!repeat_reminder_valid() || !settings.enable_repeat_reminder) return;
    repeat_reminder_schedule(GetTickCount64(), (ULONGLONG)settings.repeat_reminder_interval_minutes * 60000);
}

static void repeat_reminder_freeze(ULONGLONG now) {
    if (!repeat_reminder_valid() || !settings.enable_repeat_reminder || repeat_reminder.frozen) return;
    if (!repeat_reminder.armed) {
        repeat_reminder_arm();
        return;
    }
    KillTimer(g_main_hwnd, ID_REPEAT_REMINDER_TIMER);
    repeat_reminder.remaining_ms = repeat_reminder.due > now ? repeat_reminder.due - now : 0;
    repeat_reminder.frozen = 1;
}

static void repeat_reminder_thaw(ULONGLONG now) {
    if (repeat_reminder_valid() && repeat_reminder.frozen && settings.enable_repeat_reminder)
        repeat_reminder_schedule(now, repeat_reminder.remaining_ms);
}

static RepeatReminderSnapshot repeat_reminder_capture(ULONGLONG now) {
    RepeatReminderSnapshot saved = {0};
    if (repeat_reminder_valid() && settings.enable_repeat_reminder) {
        saved.valid = 1;
        saved.source = repeat_reminder.source;
        saved.armed = repeat_reminder.armed;
        saved.interval_minutes = repeat_reminder.interval_minutes;
        if (repeat_reminder.frozen) saved.remaining_ms = repeat_reminder.remaining_ms;
        else if (saved.armed && repeat_reminder.due > now) saved.remaining_ms = repeat_reminder.due - now;
    }
    return saved;
}

/* Rebind the event to the restored stage; never replay a completion or a window. */
static int repeat_reminder_restore(const RepeatReminderSnapshot *saved, ULONGLONG now) {
    repeat_reminder_cancel();
    if (!saved->valid || !settings.enable_repeat_reminder) return 1;
    repeat_reminder.valid = 1;
    repeat_reminder.generation = timer_stage_generation;
    repeat_reminder.source = saved->source;
    ULONGLONG delay = (ULONGLONG)settings.repeat_reminder_interval_minutes * 60000;
    if (saved->armed && saved->interval_minutes == settings.repeat_reminder_interval_minutes)
        delay = saved->remaining_ms;
    return repeat_reminder_schedule(now, delay);
}

static void repeat_reminder_user_closed(unsigned generation) {
    if (generation == timer_stage_generation && repeat_reminder_valid()) repeat_reminder_arm();
}

static void repeat_reminder_preferences_changed(void) {
    if (!repeat_reminder_valid()) { repeat_reminder_cancel(); return; }
    if (!settings.enable_repeat_reminder) {
        repeat_reminder.armed = repeat_reminder.frozen = 0;
        KillTimer(g_main_hwnd, ID_REPEAT_REMINDER_TIMER);
    } else if (repeat_reminder.armed && repeat_reminder.interval_minutes != settings.repeat_reminder_interval_minutes) repeat_reminder_arm();
}

/* 'now' is explicit so the real dispatch path can be tested without long sleeps. */
static void repeat_reminder_tick(ULONGLONG now) {
    if (!repeat_reminder_valid()) { repeat_reminder_cancel(); return; }
    if (!settings.enable_repeat_reminder) { repeat_reminder_preferences_changed(); return; }
    if (is_paused || repeat_reminder.frozen || !repeat_reminder.armed || now < repeat_reminder.due) return;
    repeat_reminder.armed = 0;
    KillTimer(g_main_hwnd, ID_REPEAT_REMINDER_TIMER);
    if (g_hToastWnd || sr_active()) return; /* Wait for an explicit close. */
    if (settings.enable_completion_sound) play_resource_sound("DING_WAV");
    if (settings.reminder_mode == 2) {
        if (!sr_start()) ShowCompletionNotification(g_main_hwnd, repeat_reminder.source);
    } else if (settings.reminder_mode == 1 && !fs_active) {
        ShowCompletionNotification(g_main_hwnd, repeat_reminder.source);
    }
    if (!g_hToastWnd && !sr_active()) repeat_reminder_arm();
}
#endif
