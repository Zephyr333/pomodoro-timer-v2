/* v3.1.2 benchmark and acceptance tests (isolated scratch directory only). */
#ifndef POMODORO_STATS_V312_TEST_H
#define POMODORO_STATS_V312_TEST_H

static double stats_bench_ms(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
}

static int stats_bench_cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static double stats_bench_percentile(double *values, int count, double p) {
    double copy[128];
    if (count <= 0) return 0.0;
    if (count > 128) count = 128;
    memcpy(copy, values, (size_t)count * sizeof(double));
    qsort(copy, (size_t)count, sizeof(double), stats_bench_cmp_double);
    int idx = (int)(p * (double)(count - 1) + 0.5);
    if (idx < 0) idx = 0;
    if (idx >= count) idx = count - 1;
    return copy[idx];
}

static void stats_bench_write_text(const wchar_t *path, const char *text) {
    FILE *f = _wfopen(path, L"wb");
    if (!f) { CHECK(0, "bench write file failed"); return; }
    size_t n = strlen(text);
    CHECK(fwrite(text, 1, n, f) == n && fclose(f) == 0, "bench write file complete");
}

static int stats_count_matching(const wchar_t *dir, const wchar_t *pattern) {
    wchar_t full[MAX_PATH];
    swprintf(full, MAX_PATH, L"%ls\\%ls", dir, pattern);
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(full, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    int n = 0;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) ++n;
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return n;
}

static int stats_find_first_matching(const wchar_t *dir, const wchar_t *pattern, wchar_t out[MAX_PATH]) {
    wchar_t full[MAX_PATH];
    swprintf(full, MAX_PATH, L"%ls\\%ls", dir, pattern);
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(full, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    int found = 0;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            swprintf(out, MAX_PATH, L"%ls\\%ls", dir, fd.cFileName);
            found = 1;
            break;
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return found;
}

static void stats_bench_format_day(time_t t, char out[11]) {
    struct tm *lt = localtime(&t);
    sprintf(out, "%04d-%02d-%02d", lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);
}

static void stats_bench_build_1000(const wchar_t *dir, int *exp_today, int *exp_yesterday, int *exp_total, int *exp_year, int *exp_month, int *exp_week) {
    wchar_t path[MAX_PATH];
    char today[11], yesterday[11], buf[256];
    time_t now = time(NULL);
    struct tm *lt_now = localtime(&now);
    int cur_y = lt_now->tm_year + 1900, cur_m = lt_now->tm_mon + 1;
    stats_bench_format_day(now, today);
    stats_bench_format_day(now - 86400, yesterday);

    int total = 0, year = 0, month = 0, week = 0, today_total = 0, yd = 0;
    /* File 1: legacy main log */
    join_path(path, MAX_PATH, dir, L"pomodoro_log.csv");
    sprintf(buf, "%s,09:00:00,2\n%s,10:00:00,3\n2024-06-15,11:00:00,4\n", yesterday, today);
    stats_bench_write_text(path, buf);
    yd += 2; today_total += 3; total += 9; year += 5; month += 5; week += 5;
    if (strncmp(yesterday, today, 7) != 0) month -= 2;
    if (strncmp(yesterday, today, 4) != 0) year -= 2;

    /* File 2: legacy adjustments (positive and negative) */
    join_path(path, MAX_PATH, dir, L"pomodoro_adjustments.csv");
    sprintf(buf, "%s,-1\n2024-06-15,2\n", today);
    stats_bench_write_text(path, buf);
    today_total -= 1; total += 1; year -= 1; month -= 1; week -= 1;

    /* File 3: historical monthly archive */
    join_path(path, MAX_PATH, dir, L"pomodoro_log_2025-01.csv");
    stats_bench_write_text(path, "2025-01-10,08:00:00,3\n2025-01-11,08:00:00,2\n");
    total += 5;
    if (cur_y == 2025) year += 5;
    if (cur_y == 2025 && cur_m == 1) month += 5;

    /* File 4: independent adjustment log */
    join_path(path, MAX_PATH, dir, L"pomodoro_log_adjust_2026-12_benchA.csv");
    sprintf(buf, "%s,2\n%s,-1\n", yesterday, yesterday);
    stats_bench_write_text(path, buf);
    yd += 1; total += 1;
    if (strncmp(yesterday, today, 4) == 0) year += 1;
    if (strncmp(yesterday, today, 7) == 0) month += 1;
    week += 1;

    /* File 5: retry log */
    join_path(path, MAX_PATH, dir, L"pomodoro_log_retry_00000000-0000-0000-0000-000000000001.csv");
    sprintf(buf, "%s,12:00:00,1\n", today);
    stats_bench_write_text(path, buf);
    today_total += 1; total += 1; year += 1; month += 1; week += 1;

    /* Files 6..1000: 995 independent device logs across historical dates (2023-01 to 2025-12) */
    for (int i = 0; i < 995; ++i) {
        int dy = 2023 + (i % 3);
        int dm = 1 + ((i / 3) % 12);
        int dd = 1 + (i % 28);
        swprintf(path, MAX_PATH, L"%ls\\pomodoro_log_device_bench_%04d.csv", dir, i);
        sprintf(buf, "%04d-%02d-%02d,10:00:00,1\n", dy, dm, dd);
        stats_bench_write_text(path, buf);
        total += 1;
        if (dy == cur_y) year += 1;
        if (dy == cur_y && dm == cur_m) month += 1;
    }

    *exp_today = today_total;
    *exp_yesterday = yd;
    *exp_total = total;
    *exp_year = year;
    *exp_month = month;
    *exp_week = week;
}

static void stats_bench_print_row(const char *name, int iters, unsigned dir_checks, unsigned files_read, ULONGLONG bytes, double *lat, double *ui_delay) {
    double med = stats_bench_percentile(lat, iters, 0.5);
    double p95 = stats_bench_percentile(lat, iters, 0.95);
    double max_ui = 0.0;
    for (int i = 0; i < iters; ++i) if (ui_delay[i] > max_ui) max_ui = ui_delay[i];
    printf("BENCH | %-18s | iters=%2d | dir=%u | files=%u | bytes=%llu | med=%.3fms | p95=%.3fms | max_ui=%.3fms\n",
        name, iters, dir_checks, files_read, (unsigned long long)bytes, med, p95, max_ui);
}

static void stats_bench_trigger_refresh(void) {
#ifdef POMODORO_STATS_V312_ASYNC
    ULONGLONG before = stats_async_completed_seq;
    stats_start_async_refresh(g_main_hwnd);
    MSG msg;
    DWORD start = GetTickCount();
    while (stats_async_completed_seq == before && GetTickCount() - start < 5000) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        Sleep(0);
    }
#else
    refresh_today_count_if_day_changed(g_main_hwnd, 1);
#endif
}

static void test_stats_bench(void) {
    TimerSettings saved = settings;
    wchar_t saved_dir[MAX_PATH], bench_dir[MAX_PATH];
    wcscpy(saved_dir, g_data_dir);
    swprintf(bench_dir, MAX_PATH, L"%ls\\bench_1000", saved_dir);
    CreateDirectoryW(bench_dir, NULL);
    wcscpy(g_data_dir, bench_dir);
    build_data_file_paths();
    g_data_location_mode = DATA_LOC_ONEDRIVE;
#ifdef POMODORO_STATS_V312_ASYNC
    stats_cache_invalidate();
#endif

    int exp_today = 0, exp_yesterday = 0, exp_total = 0, exp_year = 0, exp_month = 0, exp_week = 0;
    stats_bench_build_1000(bench_dir, &exp_today, &exp_yesterday, &exp_total, &exp_year, &exp_month, &exp_week);

    time_t now = time(NULL);
    char today[11], yesterday[11];
    stats_bench_format_day(now, today);
    stats_bench_format_day(now - 86400, yesterday);
    int yd_y, yd_m, yd_d;
    sscanf(yesterday, "%d-%d-%d", &yd_y, &yd_m, &yd_d);

    LARGE_INTEGER freq, t0, t1, u0, u1;
    QueryPerformanceFrequency(&freq);
    double lat[30], ui[30];

    /* 1. Cold load (1,000 files) */
    stats_io_reset();
    QueryPerformanceCounter(&t0);
    int cold_val = 0;
    CHECK(stats_try_today(&cold_val), "bench cold load succeeds");
    QueryPerformanceCounter(&u0);
    SendMessageW(g_main_hwnd, WM_NULL, 0, 0);
    QueryPerformanceCounter(&u1);
    t1 = u0;
    pomodoro_count = cold_val;
    lat[0] = stats_bench_ms(t0, t1, freq);
    ui[0] = stats_bench_ms(t0, u1, freq);
    CHECK(cold_val == exp_today, "bench cold today matches ground truth");
    CHECK(get_day_count_value(yd_y, yd_m, yd_d) == exp_yesterday, "bench cold yesterday matches ground truth");
    CHECK(g_heatmap_total == exp_total, "bench cold total matches ground truth");
    CHECK(g_heatmap_yearTotal == exp_year, "bench cold year matches ground truth");
    CHECK(g_heatmap_monthTotal == exp_month, "bench cold month matches ground truth");
    CHECK(g_heatmap_weekTotal == exp_week, "bench cold week matches ground truth");
    stats_bench_print_row("cold_load", 1, stats_io_dir_checks, stats_io_files_read, stats_io_bytes_parsed, lat, ui);

    /* 2. No change (30 iterations) */
    unsigned tot_dir = 0, tot_files = 0; ULONGLONG tot_bytes = 0;
    for (int i = 0; i < 30; ++i) {
        stats_io_reset();
        QueryPerformanceCounter(&t0);
        stats_bench_trigger_refresh();
        QueryPerformanceCounter(&u0);
        SendMessageW(g_main_hwnd, WM_NULL, 0, 0);
        QueryPerformanceCounter(&u1);
        lat[i] = stats_bench_ms(t0, u0, freq);
        ui[i] = stats_bench_ms(t0, u1, freq);
        tot_dir += stats_io_dir_checks;
        tot_files += stats_io_files_read;
        tot_bytes += stats_io_bytes_parsed;
        CHECK(pomodoro_count == exp_today, "bench no-change today stable");
    }
    stats_bench_print_row("no_change", 30, tot_dir / 30, tot_files / 30, tot_bytes / 30, lat, ui);

    /* 3. Modify 1 file (30 iterations) */
    wchar_t mod_path[MAX_PATH];
    join_path(mod_path, MAX_PATH, bench_dir, L"pomodoro_log_device_bench_0000.csv");
    tot_dir = 0; tot_files = 0; tot_bytes = 0;
    for (int i = 0; i < 30; ++i) {
        char line[64];
        int val = (i % 2 == 0) ? 2 : 1;
        sprintf(line, "2023-01-01,10:00:00,%d\n", val);
        stats_bench_write_text(mod_path, line);
        HANDLE h = CreateFileW(mod_path, FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h != INVALID_HANDLE_VALUE) {
            FILETIME ft; GetSystemTimeAsFileTime(&ft);
            ULARGE_INTEGER uli; uli.LowPart = ft.dwLowDateTime; uli.HighPart = ft.dwHighDateTime;
            uli.QuadPart += (ULONGLONG)(i + 1) * 10000000ULL;
            ft.dwLowDateTime = uli.LowPart; ft.dwHighDateTime = uli.HighPart;
            SetFileTime(h, NULL, NULL, &ft);
            CloseHandle(h);
        }
        stats_io_reset();
        QueryPerformanceCounter(&t0);
        stats_bench_trigger_refresh();
        QueryPerformanceCounter(&u0);
        SendMessageW(g_main_hwnd, WM_NULL, 0, 0);
        QueryPerformanceCounter(&u1);
        lat[i] = stats_bench_ms(t0, u0, freq);
        ui[i] = stats_bench_ms(t0, u1, freq);
        tot_dir += stats_io_dir_checks;
        tot_files += stats_io_files_read;
        tot_bytes += stats_io_bytes_parsed;
        CHECK(g_heatmap_total == exp_total + (val - 1), "bench modify-1 total exact");
    }
    stats_bench_print_row("modify_1", 30, tot_dir / 30, tot_files / 30, tot_bytes / 30, lat, ui);

    /* 4. Add 1 file (30 iterations, 1000 -> 1030 cumulative) */
    tot_dir = 0; tot_files = 0; tot_bytes = 0;
    int added_expected = exp_total;
    for (int i = 0; i < 30; ++i) {
        wchar_t add_path[MAX_PATH];
        swprintf(add_path, MAX_PATH, L"%ls\\pomodoro_log_device_extra_%02d.csv", bench_dir, i);
        stats_bench_write_text(add_path, "2023-02-01,10:00:00,1\n");
        added_expected += 1;
        stats_io_reset();
        QueryPerformanceCounter(&t0);
        stats_bench_trigger_refresh();
        QueryPerformanceCounter(&u0);
        SendMessageW(g_main_hwnd, WM_NULL, 0, 0);
        QueryPerformanceCounter(&u1);
        lat[i] = stats_bench_ms(t0, u0, freq);
        ui[i] = stats_bench_ms(t0, u1, freq);
        tot_dir += stats_io_dir_checks;
        tot_files += stats_io_files_read;
        tot_bytes += stats_io_bytes_parsed;
        CHECK(g_heatmap_total == added_expected, "bench add-1 total exact");
    }
    stats_bench_print_row("add_1", 30, tot_dir / 30, tot_files / 30, tot_bytes / 30, lat, ui);

    /* 5. Heatmap repaint (30 iterations) */
    ShowHeatmapWindow(g_main_hwnd);
    pump(20);
    CHECK(g_hHeatmapWnd != NULL, "bench heatmap window open");
    tot_dir = 0; tot_files = 0; tot_bytes = 0;
    for (int i = 0; i < 30; ++i) {
        stats_io_reset();
        QueryPerformanceCounter(&t0);
        InvalidateRect(g_hHeatmapWnd, NULL, TRUE);
        UpdateWindow(g_hHeatmapWnd);
        QueryPerformanceCounter(&u0);
        SendMessageW(g_main_hwnd, WM_NULL, 0, 0);
        QueryPerformanceCounter(&u1);
        lat[i] = stats_bench_ms(t0, u0, freq);
        ui[i] = stats_bench_ms(t0, u1, freq);
        tot_dir += stats_io_dir_checks;
        tot_files += stats_io_files_read;
        tot_bytes += stats_io_bytes_parsed;
    }
    stats_bench_print_row("heatmap_paint", 30, tot_dir / 30, tot_files / 30, tot_bytes / 30, lat, ui);
    if (g_hHeatmapWnd) DestroyWindow(g_hHeatmapWnd);

    g_data_location_mode = DATA_LOC_DEFAULT;
    wcscpy(g_data_dir, saved_dir);
    build_data_file_paths();
    settings = saved;
    printf("STATS_BENCH: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
}

#ifdef POMODORO_STATS_V312_ASYNC

static void v312_setup_case(const wchar_t *root, const wchar_t *name, const wchar_t *app_sub, const wchar_t *machine) {
    wchar_t case_dir[MAX_PATH], cloud_sub[MAX_PATH];
    swprintf(case_dir, MAX_PATH, L"%ls\\%ls", root, name);
    CreateDirectoryW(case_dir, NULL);
    swprintf(cloud_sub, MAX_PATH, L"%ls\\PomodoroTimer", case_dir);
    CreateDirectoryW(cloud_sub, NULL);
    swprintf(test_app_dir, MAX_PATH, L"%ls\\%ls", case_dir, app_sub);
    CreateDirectoryW(test_app_dir, NULL);
    wcscpy(test_cloud_root, case_dir);
    wcscpy(g_data_dir, cloud_sub);
    wcscpy(test_machine_fingerprint, machine);
    g_data_location_mode = DATA_LOC_ONEDRIVE;
    test_app_dir_readonly = 0;
    test_pending_dir_unwritable = 0;
    test_fail_stats_commit = 0;
    test_stats_read_failure = 0;
    test_stats_now_override = 0;
    test_stats_scan_gate_enter = NULL;
    test_stats_scan_gate_release = NULL;
    build_data_file_paths();
    cloud_reset_runtime_state();
    stats_cache_invalidate();
    pomodoro_count = 0;
    g_day_count = 0;
    stats_read_warning = 0;
    MSG m;
    while (PeekMessageW(&m, g_main_hwnd, WM_STATS_SAVE_FAILED, WM_STATS_READ_FAILED, PM_REMOVE)) {}
}

static void v312_test_micro_boundaries(void) {
    consistency_reset();
    settings.enable_micro_break = 1;
    settings.micro_break_interval_minutes = 15;
    settings.micro_break_duration_minutes = 1;
    settings.enable_overtime_count_up = 0;
    settings.reminder_mode = 0;
    settings.enable_pomodoro_count = 0;

    /* 45m/15m adjusted to 45 -> no immediate trigger, next 30, 15 */
    start_timer(g_main_hwnd, 45, TIMER_SHORT_POMODORO);
    consistency_clock();
    timer_advance_seconds(g_main_hwnd, 1);
    CHECK(micro.phase == MICRO_NONE, "45m/15m at 45 does not immediately trigger");
    timer_advance_seconds(g_main_hwnd, 15 * 60 - 1);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 30 * 60, "45m/15m triggers at 30");
    consistency_micro_cycle();
    timer_advance_seconds(g_main_hwnd, 15 * 60);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 15 * 60, "45m/15m triggers at 15");
    consistency_micro_cycle();
    timer_advance_seconds(g_main_hwnd, 15 * 60);
    CHECK(!is_running && micro.phase == MICRO_NONE, "45m/15m settles at 0");

    /* 45m/15m adjusted to 50 -> triggers at 45, 30, 15 */
    consistency_reset();
    start_timer(g_main_hwnd, 45, TIMER_SHORT_POMODORO);
    consistency_clock();
    choose_menu(ID_MENU_PLUS_5_MIN);
    CHECK(remaining_seconds == 50 * 60, "step extends 45m to 50m");
    timer_advance_seconds(g_main_hwnd, 5 * 60);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 45 * 60, "45m/15m adjusted to 50 triggers at 45");
    consistency_micro_cycle();
    timer_advance_seconds(g_main_hwnd, 15 * 60);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 30 * 60, "then triggers at 30");

    /* 45m/15m adjusted to 60 -> triggers at 45, 30, 15 */
    consistency_reset();
    start_timer(g_main_hwnd, 45, TIMER_SHORT_POMODORO);
    consistency_clock();
    consistency_input(60);
    timer_advance_seconds(g_main_hwnd, 15 * 60);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 45 * 60, "45m/15m adjusted to 60 triggers at 45");

    /* 45m/15m adjusted to 70 -> triggers at 60, 45, 30, 15 */
    consistency_reset();
    start_timer(g_main_hwnd, 45, TIMER_SHORT_POMODORO);
    consistency_clock();
    consistency_input(70);
    timer_advance_seconds(g_main_hwnd, 10 * 60);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 60 * 60, "45m/15m adjusted to 70 triggers at 60");
    /* Snapshot restore across pause/resume before next tick */
    consistency_micro_cycle();
    choose_menu(ID_MENU_PAUSE_RESUME);
    choose_menu(ID_MENU_PAUSE_RESUME);
    consistency_clock();
    timer_advance_seconds(g_main_hwnd, 15 * 60);
    CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == 45 * 60, "then 45 after pause/resume");

    /* Direct set on tick does not trigger */
    consistency_reset();
    start_timer(g_main_hwnd, 45, TIMER_SHORT_POMODORO);
    consistency_clock();
    consistency_input(30);
    timer_advance_seconds(g_main_hwnd, 1);
    CHECK(micro.phase == MICRO_NONE, "direct set to 30m tick does not trigger");

    /* 40m/15m adjusted to 70 -> triggers at 55, 40, 25, 10 */
    consistency_reset();
    settings.enable_pomodoro_count = 1;
    start_timer(g_main_hwnd, 40, TIMER_SHORT_POMODORO);
    consistency_clock();
    int before_c = get_today_count_from_storage();
    consistency_input(70);
    int expected_ticks[4] = { 55 * 60, 40 * 60, 25 * 60, 10 * 60 };
    for (int i = 0; i < 4; ++i) {
        int step = remaining_seconds - expected_ticks[i];
        timer_advance_seconds(g_main_hwnd, step);
        CHECK(micro.phase == MICRO_WAIT_START && remaining_seconds == expected_ticks[i], "40m/15m->70m hits expected tick");
        consistency_micro_cycle();
    }
    timer_advance_seconds(g_main_hwnd, 10 * 60);
    CHECK(!is_running && get_today_count_from_storage() == before_c + 1, "40m/15m->70m settles once");

    /* Snapshot restore of active focus before natural expiry */
    consistency_reset();
    start_timer(g_main_hwnd, 45, TIMER_SHORT_POMODORO);
    consistency_clock();
    snapshot_begin(g_main_hwnd);
    timer_advance_seconds(g_main_hwnd, 5 * 60);
    snapshot_end();
    snapshot_restore(g_main_hwnd);
    CHECK(remaining_seconds == 45 * 60 && micro.phase == MICRO_NONE, "snapshot restore preserves micro state");
}

static void v312_test_cache_and_async(const wchar_t *root) {
    v312_setup_case(root, L"cache", L"appA", L"PC-A");
    time_t now = time(NULL);
    char today[11], yesterday[11], line[128];
    stats_bench_format_day(now, today);
    stats_bench_format_day(now - 86400, yesterday);
    int yd_y, yd_m, yd_d;
    sscanf(yesterday, "%d-%d-%d", &yd_y, &yd_m, &yd_d);

    wchar_t f1[MAX_PATH], tmp[MAX_PATH];
    join_path(f1, MAX_PATH, g_data_dir, L"pomodoro_log_device_test_replace.csv");
    sprintf(line, "%s,10:00:00,2\n", today);
    stats_bench_write_text(f1, line);
    int val = 0;
    stats_io_reset();
    CHECK(stats_try_today(&val) && val == 2 && stats_io_files_read == 1, "initial cache load reads 1 file");
    stats_io_reset();
    CHECK(stats_try_today(&val) && val == 2 && stats_io_files_read == 0, "unchanged cache load reads 0 files");

    /* Same-name atomic replacement with identical byte length and preserved mtime */
    FILETIME saved_mtime;
    HANDLE h = CreateFileW(f1, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    CHECK(h != INVALID_HANDLE_VALUE && GetFileTime(h, NULL, NULL, &saved_mtime), "captured original mtime");
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    join_path(tmp, MAX_PATH, g_data_dir, L"replace_stage.tmp");
    sprintf(line, "%s,10:00:00,5\n", today); /* exact same length */
    stats_bench_write_text(tmp, line);
    h = CreateFileW(tmp, FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h != INVALID_HANDLE_VALUE) { SetFileTime(h, NULL, NULL, &saved_mtime); CloseHandle(h); }
    CHECK(MoveFileExW(tmp, f1, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH), "atomic same-name replace succeeded");
    stats_io_reset();
    CHECK(stats_try_today(&val) && val == 5 && stats_io_files_read == 1, "same-size same-mtime replacement detected by file id / ctime");

    /* Day / month / year rollover with 0 file changes */
    struct tm future = *localtime(&now);
    future.tm_year += 1; future.tm_mon = 0; future.tm_mday = 1; future.tm_hour = 12;
    test_stats_now_override = mktime(&future);
    stats_io_reset();
    CHECK(stats_try_today(&val) && val == 0 && stats_io_files_read == 0 && g_heatmap_yearTotal == 0 && g_heatmap_total == 5,
        "year/month/day rollover updates derived totals with 0 file reads");
    test_stats_now_override = 0;
    CHECK(stats_try_today(&val) && val == 5, "returning clock restores today count");
    pomodoro_count = val;

    /* Yesterday-only change refreshes open heatmap */
    ShowHeatmapWindow(g_main_hwnd);
    pump(20);
    g_heatmap_display_year = yd_y; g_heatmap_display_month = yd_m; g_heatmap_selected_day = yd_d;
    wchar_t fy[MAX_PATH];
    join_path(fy, MAX_PATH, g_data_dir, L"pomodoro_log_device_yesterday.csv");
    sprintf(line, "%s,15:00:00,3\n", yesterday);
    stats_bench_write_text(fy, line);
    stats_bench_trigger_refresh();
    CHECK(get_day_count_value(yd_y, yd_m, yd_d) == 3 && wcsstr(g_heatmap_info_text, L"3") != NULL,
        "yesterday-only sync updates open heatmap and selected day label");
    stats_io_reset();
    InvalidateRect(g_hHeatmapWnd, NULL, TRUE);
    UpdateWindow(g_hHeatmapWnd);
    CHECK(stats_io_files_read == 0 && stats_io_dir_checks == 0, "heatmap repaint performs 0 CSV reads and 0 dir checks");
    if (g_hHeatmapWnd) DestroyWindow(g_hHeatmapWnd);

    /* Stale async scan race: scan pauses mid-flight, local write increments to 6, stale scan finishes and MUST NOT roll back to 5 */
    test_stats_scan_gate_enter = CreateEventW(NULL, TRUE, FALSE, NULL);
    test_stats_scan_gate_release = CreateEventW(NULL, TRUE, FALSE, NULL);
    ULONGLONG before_seq = stats_async_completed_seq;
    stats_start_async_refresh(g_main_hwnd);
    CHECK(WaitForSingleObject(test_stats_scan_gate_enter, 2000) == WAIT_OBJECT_0, "async scan reached gate");
    /* O(1) local write must NOT perform a directory scan, and its cached metadata must hit cleanly. */
    stats_io_reset();
    CHECK(record_completed_pomodoros(1), "local completion succeeds while async scan is in flight");
    CHECK(stats_io_dir_checks == 0, "local completion performs 0 directory enumerations");
    CHECK(pomodoro_count == 6, "local completion immediately updates pomodoro_count to 6");
    SetEvent(test_stats_scan_gate_release);
    DWORD wait_start = GetTickCount();
    MSG msg;
    while ((stats_async_completed_seq == before_seq || stats_async_busy) && GetTickCount() - wait_start < 3000) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        Sleep(1);
    }
    CHECK(pomodoro_count == 6, "stale async scan discarded without rolling back count");
    stats_io_reset();
    CHECK(stats_try_today(&val) && val == 6 && stats_io_files_read == 0, "post-write FileBasicInfo metadata yields 0-read cache hit");

    /* Async scan vs directory switch race: Dir A scan paused, switch to Dir B (count 7), release A -> cache stays Dir B */
    wchar_t dirB[MAX_PATH], fB[MAX_PATH];
    swprintf(dirB, MAX_PATH, L"%ls\\cache\\PomodoroTimerB", root);
    CreateDirectoryW(dirB, NULL);
    join_path(fB, MAX_PATH, dirB, L"pomodoro_log_device_B.csv");
    sprintf(line, "%s,08:00:00,7\n", today);
    stats_bench_write_text(fB, line);
    ResetEvent(test_stats_scan_gate_enter);
    ResetEvent(test_stats_scan_gate_release);
    before_seq = stats_async_completed_seq;
    stats_start_async_refresh(g_main_hwnd);
    CHECK(WaitForSingleObject(test_stats_scan_gate_enter, 2000) == WAIT_OBJECT_0, "dirA async scan reached gate");
    wcscpy(g_data_dir, dirB);
    build_data_file_paths();
    stats_cache_invalidate();
    CHECK(stats_try_today(&val) && val == 7, "switched to dirB with count 7 while dirA scan in flight");
    pomodoro_count = val;
    SetEvent(test_stats_scan_gate_release);
    wait_start = GetTickCount();
    while ((stats_async_completed_seq == before_seq || stats_async_busy) && GetTickCount() - wait_start < 3000) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        Sleep(1);
    }
    CHECK(pomodoro_count == 7 && !_wcsicmp(g_stats_cache.directory, dirB), "stale dirA scan cannot overwrite dirB cache");
    stats_io_reset();
    CHECK(stats_try_today(&val) && val == 7 && stats_io_files_read == 0, "dirB cache remains warm with 0 reads after dirA finishes");

    CloseHandle(test_stats_scan_gate_enter); test_stats_scan_gate_enter = NULL;
    CloseHandle(test_stats_scan_gate_release); test_stats_scan_gate_release = NULL;
}

static void v312_test_device_and_monthly(const wchar_t *root) {
    v312_setup_case(root, L"monthly", L"appA", L"PC-A");
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    int cy = lt->tm_year + 1900, cm = lt->tm_mon + 1, cd = lt->tm_mday;

    /* 5 restarts in the same month -> 1 completion log with count 5 */
    wchar_t first_id[40] = {0};
    for (int i = 0; i < 5; ++i) {
        cloud_reset_runtime_state();
        CHECK(record_completed_pomodoros(1), "same-month completion succeeds after restart");
        if (i == 0) wcscpy(first_id, cloud_writer);
        else CHECK(!wcscmp(first_id, cloud_writer), "restarted process reuses device.json id");
    }
    CHECK(stats_count_matching(g_data_dir, L"pomodoro_log_device_*.csv") == 1, "5 restarts in same month keep exactly 1 completion log");
    CHECK(get_today_count_from_storage() == 5, "same-month restarted log totals 5");

    /* Cross-month completion creates a separate monthly log */
    int ny = cm == 12 ? cy + 1 : cy;
    int nm = cm == 12 ? 1 : cm + 1;
    char next_month_line[64];
    sprintf(next_month_line, "%04d-%02d-01,09:00:00,2\n", ny, nm);
    CHECK(stats_append_record(0, next_month_line), "cross-month append succeeds");
    CHECK(stats_count_matching(g_data_dir, L"pomodoro_log_device_*.csv") == 2, "cross-month creates separate monthly log");
    load_heatmap_data();
    CHECK(get_day_count_value(cy, cm, cd) == 5 && get_day_count_value(ny, nm, 1) == 2, "both months retained independently");

    /* Copying entire app dir (with device.json) to PC B -> new device_id */
    wchar_t appB[MAX_PATH], devA[MAX_PATH], devB[MAX_PATH];
    swprintf(appB, MAX_PATH, L"%ls\\monthly\\appB_copy", root);
    CreateDirectoryW(appB, NULL);
    join_path(devA, MAX_PATH, test_app_dir, L"device.json");
    join_path(devB, MAX_PATH, appB, L"device.json");
    CHECK(CopyFileW(devA, devB, FALSE), "copied device.json to second pc dir");
    wcscpy(test_app_dir, appB);
    wcscpy(test_machine_fingerprint, L"PC-B");
    cloud_reset_runtime_state();
    CHECK(record_completed_pomodoros(1), "PC B completion succeeds after copying app dir");
    CHECK(wcscmp(first_id, cloud_writer) != 0, "copied device.json on PC B allocates new device_id");
    CHECK(stats_count_matching(g_data_dir, L"pomodoro_log_device_*.csv") == 3, "PC B writes its own separate monthly file");
    CHECK(get_today_count_from_storage() == 6, "PC A (5) + PC B (1) = 6");

    /* Copying app dir to another install directory on SAME PC also allocates new device_id */
    wchar_t appA2[MAX_PATH], devA2[MAX_PATH];
    swprintf(appA2, MAX_PATH, L"%ls\\monthly\\appA_second_dir", root);
    CreateDirectoryW(appA2, NULL);
    join_path(devA2, MAX_PATH, appA2, L"device.json");
    CHECK(CopyFileW(devA, devA2, FALSE), "copied device.json to second install dir on same PC");
    wcscpy(test_app_dir, appA2);
    wcscpy(test_machine_fingerprint, L"PC-A");
    wchar_t pcB_id[40]; wcscpy(pcB_id, cloud_writer);
    cloud_reset_runtime_state();
    CHECK(record_completed_pomodoros(1), "second install dir writes successfully");
    CHECK(wcscmp(first_id, cloud_writer) != 0 && wcscmp(pcB_id, cloud_writer) != 0, "second install dir allocates unique device_id");

    /* Read-only app dir uses ephemeral ID without failing OneDrive writes */
    wchar_t appRO[MAX_PATH];
    swprintf(appRO, MAX_PATH, L"%ls\\monthly\\app_ro", root);
    CreateDirectoryW(appRO, NULL);
    wcscpy(test_app_dir, appRO);
    test_app_dir_readonly = 1;
    cloud_reset_runtime_state();
    CHECK(record_completed_pomodoros(1) && g_cloud_state.ephemeral, "read-only app dir uses ephemeral device_id and still writes CSV");
    test_app_dir_readonly = 0;

    /* device.json is excluded from data_manifest_read */
    DataManifest man = {0};
    CHECK(data_manifest_read(g_data_dir, &man), "manifest read succeeds");
    for (size_t i = 0; i < man.count; ++i) CHECK(_wcsicmp(man.names[i], L"device.json") != 0, "device.json never appears in stats manifest");
    free(man.names);
}

static void v312_test_exceptions_and_dual_delta(const wchar_t *root) {
    /* 1. Active monthly file temporarily disappears -> fallback created; gap blocks silent edit, heals on return */
    v312_setup_case(root, L"anomaly_missing", L"appA", L"PC-A");
    CHECK(record_completed_pomodoros(5), "create initial monthly file with 5");
    wchar_t orig[MAX_PATH], parked[MAX_PATH];
    CHECK(stats_find_first_matching(g_data_dir, L"pomodoro_log_device_*.csv", orig), "found active monthly file");
    swprintf(parked, MAX_PATH, L"%ls\\parked.csv", root);
    CHECK(MoveFileW(orig, parked), "temporarily hid active monthly file");
    CHECK(record_completed_pomodoros(1), "write while monthly file missing creates fallback");
    CHECK(stats_count_matching(g_data_dir, L"pomodoro_log_device_*.csv") == 1, "fallback file created");
    /* Two scans evict the missing entry from cache, yet unhealed monthly gap MUST still block silent edit. */
    CHECK(get_today_count_from_storage() == 1 && get_today_count_from_storage() == 1, "missing original evicted after two scans");
    CHECK(!sync_today_count_to_target(2), "direct manual edit refused while active monthly gap is unhealed");
    CHECK(MoveFileW(parked, orig), "restored original monthly file");
    CHECK(get_today_count_from_storage() == 6 && get_today_count_from_storage() == 6,
        "original (5) + fallback (1) = 6 and repeated refresh stays 6");
    CHECK(sync_today_count_to_target(6), "manual edit allowed again after monthly gap heals");

    /* 1a. Permanent missing monthly file: user can cancel (IDNO) or explicitly confirm edit (IDYES) to clear gap */
    v312_setup_case(root, L"anomaly_gap_confirm", L"appA", L"PC-A");
    CHECK(record_completed_pomodoros(5), "create initial monthly file for gap confirm");
    CHECK(stats_find_first_matching(g_data_dir, L"pomodoro_log_device_*.csv", orig), "found active monthly file for gap confirm");
    swprintf(parked, MAX_PATH, L"%ls\\parked_confirm.csv", root);
    CHECK(MoveFileW(orig, parked), "removed original monthly file permanently");
    CHECK(record_completed_pomodoros(1), "fallback created while original missing");
    CHECK(get_today_count_from_storage() == 1 && get_today_count_from_storage() == 1, "missing entry evicted after two scans (gap confirm)");
    test_io_yesno_answer = IDNO;
    CHECK(!timer_correct_today_count(g_main_hwnd, 2) && get_today_count_from_storage() == 1, "user declining gap confirmation keeps count unchanged");
    CHECK(cloud_has_missing_monthly_gap(g_data_dir), "declining confirmation preserves gap marker");
    test_io_yesno_answer = IDYES;
    CHECK(timer_correct_today_count(g_main_hwnd, 2) && get_today_count_from_storage() == 2, "user confirming gap edit clears gap and applies delta");
    CHECK(!cloud_has_missing_monthly_gap(g_data_dir), "confirming edit clears gap marker");
    cloud_reset_runtime_state();
    CHECK(!cloud_has_missing_monthly_gap(g_data_dir) && sync_today_count_to_target(2), "cleared gap persists across restart");
    test_io_yesno_answer = 0;

    /* 1b. Active monthly file exclusively locked -> original untouched, fallback created and reused */
    v312_setup_case(root, L"anomaly_locked", L"appA", L"PC-A");
    CHECK(record_completed_pomodoros(2), "create initial monthly file with 2 before lock");
    CHECK(stats_find_first_matching(g_data_dir, L"pomodoro_log_device_*.csv", orig), "found active monthly file for lock");
    HANDLE lock_h = CreateFileW(orig, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    CHECK(lock_h != INVALID_HANDLE_VALUE, "acquired exclusive lock on active monthly file");
    CHECK(record_completed_pomodoros(1) && record_completed_pomodoros(1), "two writes while monthly file locked create and reuse fallback");
    CHECK(stats_count_matching(g_data_dir, L"pomodoro_log_device_*.csv") == 2, "exactly one fallback file created and reused under lock");
    if (lock_h != INVALID_HANDLE_VALUE) CloseHandle(lock_h);
    CHECK(get_today_count_from_storage() == 4, "locked original (2) + fallback (1+1) = 4");

    /* 2. Externally corrupted active monthly file -> original untouched, fallback created and reused */
    v312_setup_case(root, L"anomaly_corrupt", L"appA", L"PC-A");
    CHECK(record_completed_pomodoros(2), "create initial monthly file with 2");
    CHECK(stats_find_first_matching(g_data_dir, L"pomodoro_log_device_*.csv", orig), "found active monthly file");
    stats_bench_write_text(orig, "2020-01-01,00:00:00,1\n");
    CHECK(record_completed_pomodoros(1) && record_completed_pomodoros(1), "two writes after corruption create and reuse fallback");
    CHECK(stats_count_matching(g_data_dir, L"pomodoro_log_device_*.csv") == 2, "only one fallback file created and reused");
    {
        FILE *f = _wfopen(orig, L"rb");
        char buf[64] = {0};
        size_t n = f ? fread(buf, 1, sizeof(buf) - 1, f) : 0;
        if (f) fclose(f);
        CHECK(n == 22 && !strcmp(buf, "2020-01-01,00:00:00,1\n"), "corrupted original file untouched");
    }

    /* 3. Two-pass removal hysteresis + blocks manual edit during grace */
    v312_setup_case(root, L"hysteresis", L"appA", L"PC-A");
    time_t now = time(NULL);
    char today[11], yesterday[11], line[128];
    stats_bench_format_day(now, today);
    stats_bench_format_day(now - 86400, yesterday);
    wchar_t ext_file[MAX_PATH], ext_parked[MAX_PATH];
    join_path(ext_file, MAX_PATH, g_data_dir, L"pomodoro_log_device_external.csv");
    sprintf(line, "%s,10:00:00,4\n", today);
    stats_bench_write_text(ext_file, line);
    int v = 0;
    CHECK(stats_try_today(&v) && v == 4, "external file initially counted as 4");
    pomodoro_count = v;
    swprintf(ext_parked, MAX_PATH, L"%ls\\ext_parked.csv", root);
    CHECK(MoveFileW(ext_file, ext_parked), "temporarily remove external file");
    /* Immediate manual edit BEFORE any 30s background scan MUST still detect disappearance and refuse. */
    CHECK(!sync_today_count_to_target(2) && pomodoro_count == 4, "immediate manual edit refused when file disappeared before scan");
    CHECK(stats_try_today(&v) && v == 0, "second consecutive missing scan removes contribution");
    CHECK(MoveFileW(ext_parked, ext_file), "return external file");
    CHECK(stats_try_today(&v) && v == 4 && stats_try_today(&v) && v == 4, "returned file re-included once");

    /* 4. Unwritable OneDrive dir queues cross-day pending credit; both unwritable fails explicitly */
    v312_setup_case(root, L"offline", L"appA", L"PC-A");
    test_fail_stats_commit = 1;
    char yd_line[128];
    sprintf(yd_line, "%s,23:55:00,1\n", yesterday);
    CHECK(!stats_append_record(0, yd_line) && queue_cloud_credit(yd_line), "queued cross-day offline record");
    test_fail_stats_commit = 0;
    CHECK(flush_cloud_credits() && flush_cloud_credits(), "flush replays cross-day record once");
    load_heatmap_data();
    int yd_y, yd_m, yd_d;
    sscanf(yesterday, "%d-%d-%d", &yd_y, &yd_m, &yd_d);
    CHECK(get_day_count_value(yd_y, yd_m, yd_d) == 1 && get_today_count_from_storage() == 0, "cross-day replay credited to original date only");

    test_fail_stats_commit = 1;
    test_pending_dir_unwritable = 1;
    CHECK(!record_completed_pomodoros(1), "both OneDrive and pending unwritable returns failure");
    test_fail_stats_commit = 0;
    test_pending_dir_unwritable = 0;

    /* 5. Dual-PC delta edit: B offline completes 1, A sees 5 edits to 3 (-2), B arrives -> 4, A completes 1 -> 5 */
    v312_setup_case(root, L"dual_delta", L"appA", L"PC-A");
    CHECK(record_completed_pomodoros(5), "A completes 5");
    CHECK(sync_today_count_to_target(3) && get_today_count_from_storage() == 3, "A adjusts 5 -> 3 (writes -2)");
    wchar_t b_file[MAX_PATH];
    join_path(b_file, MAX_PATH, g_data_dir, L"pomodoro_log_device_2026-12_pcB_offline.csv");
    sprintf(line, "%s,10:00:00,1\n", today);
    stats_bench_write_text(b_file, line);
    CHECK(get_today_count_from_storage() == 4 && get_today_count_from_storage() == 4, "B late record arrives -> 4 and stable");
    cloud_reset_runtime_state();
    CHECK(get_today_count_from_storage() == 4, "restart still shows 4");
    CHECK(record_completed_pomodoros(1) && get_today_count_from_storage() == 5, "A completes 1 more -> 5");

    /* 6. Dual-PC reset: A clears 5 -> 0, B earlier 1 syncs -> 1 */
    v312_setup_case(root, L"dual_reset", L"appA", L"PC-A");
    CHECK(record_completed_pomodoros(5), "A completes 5 for reset case");
    CHECK(sync_today_count_to_target(0) && get_today_count_from_storage() == 0, "A clears 5 -> 0");
    join_path(b_file, MAX_PATH, g_data_dir, L"pomodoro_log_device_2026-12_pcB_reset.csv");
    sprintf(line, "%s,10:00:00,1\n", today);
    stats_bench_write_text(b_file, line);
    CHECK(get_today_count_from_storage() == 1 && get_today_count_from_storage() == 1, "B late record after clear -> 1 and stable");

    /* 7. Historical CSVs and pomodoro_settings.json remain bit-for-bit unchanged across timer & stats operations */
    v312_setup_case(root, L"immutable_legacy", L"appA", L"PC-A");
    wchar_t leg_main[MAX_PATH], leg_arch[MAX_PATH], leg_cfg[MAX_PATH];
    join_path(leg_main, MAX_PATH, g_data_dir, L"pomodoro_log.csv");
    join_path(leg_arch, MAX_PATH, g_data_dir, L"pomodoro_log_2025-01.csv");
    join_path(leg_cfg, MAX_PATH, g_data_dir, L"pomodoro_settings.json");
    const char *main_bytes = "2024-12-01,09:00:00,2\n";
    const char *arch_bytes = "2025-01-15,10:00:00,3\n";
    const char *cfg_bytes = "{\"pomodoro_duration\":45,\"pomodoro_count\":0,\"no_idle\":1}\n";
    stats_bench_write_text(leg_main, main_bytes);
    stats_bench_write_text(leg_arch, arch_bytes);
    stats_bench_write_text(leg_cfg, cfg_bytes);
    unsigned char *b1 = NULL, *b2 = NULL, *b3 = NULL;
    ULONGLONG s1 = 0, s2 = 0, s3 = 0;
    DWORD dv = 0, dhi = 0, dlo = 0;
    char h1_before[17], h2_before[17], h3_before[17], h1_after[17], h2_after[17], h3_after[17];
    CHECK(cloud_read_file_all_and_info(leg_main, &b1, &s1, &dv, &dhi, &dlo, h1_before) &&
          cloud_read_file_all_and_info(leg_arch, &b2, &s2, &dv, &dhi, &dlo, h2_before) &&
          cloud_read_file_all_and_info(leg_cfg, &b3, &s3, &dv, &dhi, &dlo, h3_before), "hashed legacy files before ops");
    free(b1); free(b2); free(b3);
    consistency_reset();
    start_timer(g_main_hwnd, 25, TIMER_SHORT_POMODORO);
    timer_stop_action(g_main_hwnd);
    CHECK(record_completed_pomodoros(1), "OneDrive completion writes to device log");
    CHECK(get_today_count_from_storage() == 1, "refresh aggregates new completion with legacy files");
    stats_bench_trigger_refresh();
    CHECK(cloud_read_file_all_and_info(leg_main, &b1, &s1, &dv, &dhi, &dlo, h1_after) &&
          cloud_read_file_all_and_info(leg_arch, &b2, &s2, &dv, &dhi, &dlo, h2_after) &&
          cloud_read_file_all_and_info(leg_cfg, &b3, &s3, &dv, &dhi, &dlo, h3_after), "hashed legacy files after ops");
    free(b1); free(b2); free(b3);
    CHECK(!strcmp(h1_before, h1_after) && !strcmp(h2_before, h2_after) && !strcmp(h3_before, h3_after),
        "legacy CSVs and pomodoro_settings.json bytes are completely unchanged");
}

static void test_stats_v312(void) {
    TimerSettings saved = settings;
    wchar_t saved_dir[MAX_PATH], saved_app[MAX_PATH], saved_machine[128], root[MAX_PATH];
    wcscpy(saved_dir, g_data_dir);
    wcscpy(saved_app, test_app_dir);
    wcscpy(saved_machine, test_machine_fingerprint);
    swprintf(root, MAX_PATH, L"%ls\\v312_suite", saved_dir);
    CreateDirectoryW(root, NULL);
    test_io_active = test_notify_stub = test_silent_sound = 1;

    v312_test_micro_boundaries();
    v312_test_cache_and_async(root);
    v312_test_device_and_monthly(root);
    v312_test_exceptions_and_dual_delta(root);

    consistency_reset();
    g_data_location_mode = DATA_LOC_DEFAULT;
    test_cloud_root[0] = L'\0';
    wcscpy(g_data_dir, saved_dir);
    wcscpy(test_app_dir, saved_app);
    wcscpy(test_machine_fingerprint, saved_machine);
    test_app_dir_readonly = 0;
    test_pending_dir_unwritable = 0;
    test_fail_stats_commit = 0;
    test_stats_read_failure = 0;
    test_stats_now_override = 0;
    test_io_yesno_answer = 0;
    build_data_file_paths();
    cloud_reset_runtime_state();
    stats_cache_invalidate();
    settings = saved;
    test_io_active = test_notify_stub = test_silent_sound = 0;
    printf("STATS_V312_TEST: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
}

#else
static void test_stats_v312(void) {
    printf("STATS_V312_TEST: PASS (0 failures)\n");
}
#endif

#endif
