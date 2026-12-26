#ifndef POMODORO_STATISTICS_SNAPSHOT_H
#define POMODORO_STATISTICS_SNAPSHOT_H

#define POMODORO_STATS_V312_ASYNC 1

typedef enum { STATS_READ_OK, STATS_READ_MISSING, STATS_READ_FAILED } StatsReadStatus;

typedef struct {
    DayCount days[4096];
    int count;
    int files;
    char date[11];
    wchar_t directory[MAX_PATH];
    int year, month, day;
    time_t now;
    int today, week, month_total, year_total, total;
} StatsSnapshot;

typedef struct {
    wchar_t name[MAX_PATH];
    int adjustments;
    DWORD volume_serial;
    ULONGLONG file_id;
    ULONGLONG file_size;
    FILETIME mtime;
    FILETIME ctime;
    int has_file_id;
    DayCount *days;
    int day_count;
    int day_cap;
    int missing_strikes;
    int seen_this_scan;
} StatsFileEntry;

typedef struct {
    wchar_t directory[MAX_PATH];
    StatsFileEntry *entries;
    int count;
    int capacity;
    int initialized;
    int has_missing_grace;
    int files_present;
    char last_date[11];
    StatsSnapshot agg;
} StatsCache;

typedef struct {
    wchar_t name[MAX_PATH];
    int adjustments;
    ULONGLONG file_size;
    FILETIME mtime;
    FILETIME ctime;
    ULONGLONG file_id;
    int has_file_id;
} StatsDirMeta;

typedef struct {
    HWND hwnd;
    wchar_t directory[MAX_PATH];
    int mode;
    unsigned dir_epoch;
    unsigned write_seq;
} StatsScanJob;

typedef struct {
    wchar_t name[MAX_PATH];
    DWORD volume_serial;
    ULONGLONG file_id;
    int has_file_id;
    ULONGLONG file_size;
    FILETIME mtime;
    FILETIME ctime;
    int cache_index;
} StatsPrevMeta;

typedef struct {
    int existing_index; /* -1 for new file */
    StatsFileEntry updated;
} StatsStagedUpdate;

typedef struct {
    int ok;
    int stale;
    int files_present;
    unsigned dir_epoch;
    unsigned write_seq;
    wchar_t directory[MAX_PATH];
    StatsSnapshot snap;
} StatsScanResult;

/* Local definition matching Windows SDK FILE_BASIC_INFO (class 0) for MinGW compatibility. */
typedef struct {
    LARGE_INTEGER CreationTime;
    LARGE_INTEGER LastAccessTime;
    LARGE_INTEGER LastWriteTime;
    LARGE_INTEGER ChangeTime;
    DWORD FileAttributes;
    DWORD Reserved;
} StatsFileBasicInfo;

/* Local definition matching Windows SDK FILE_ID_BOTH_DIR_INFO (class 10) for MinGW compatibility. */
typedef struct {
    ULONG NextEntryOffset;
    ULONG FileIndex;
    LARGE_INTEGER CreationTime;
    LARGE_INTEGER LastAccessTime;
    LARGE_INTEGER LastWriteTime;
    LARGE_INTEGER ChangeTime;
    LARGE_INTEGER EndOfFile;
    LARGE_INTEGER AllocationSize;
    ULONG FileAttributes;
    ULONG FileNameLength;
    ULONG EaSize;
    CCHAR ShortNameLength;
    WCHAR ShortName[12];
    LARGE_INTEGER FileId;
    WCHAR FileName[1];
} StatsFileIdBothDirInfo;

typedef BOOL (WINAPI *StatsGetFileInfoExFn)(HANDLE, int, LPVOID, DWORD);

static int stats_read_warning;
static char stats_snapshot_date[11];
static wchar_t stats_snapshot_dir[MAX_PATH];
static StatsReadStatus stats_last_status;
static StatsCache g_stats_cache;
static CRITICAL_SECTION g_stats_cache_lock;
static INIT_ONCE g_stats_cache_init = INIT_ONCE_STATIC_INIT;

static unsigned stats_dir_epoch;
static unsigned stats_write_seq;
static volatile LONG stats_async_busy;
static volatile LONG stats_async_rescan;
static volatile LONG stats_shutting_down;
static HANDLE stats_async_thread;
static ULONGLONG stats_async_completed_seq;

#ifdef POMODORO_TEST_IO
static int test_stats_read_failure;
static unsigned stats_io_dir_checks, stats_io_files_read;
static ULONGLONG stats_io_bytes_parsed;
static void stats_io_reset(void) { stats_io_dir_checks = 0; stats_io_files_read = 0; stats_io_bytes_parsed = 0; }
static HANDLE test_stats_scan_gate_enter;
static HANDLE test_stats_scan_gate_release;
static time_t test_stats_now_override;
#endif

static time_t stats_current_time(void) {
#ifdef POMODORO_TEST_IO
    if (test_stats_now_override) return test_stats_now_override;
#endif
    return time(NULL);
}

static int stats_localtime(time_t t, struct tm *out) {
    if (!out) return 0;
    return localtime_s(out, &t) == 0;
}

static StatsGetFileInfoExFn g_pGetFileInfoEx;
static INIT_ONCE g_get_file_info_ex_init = INIT_ONCE_STATIC_INIT;

static BOOL CALLBACK stats_file_info_ex_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    g_pGetFileInfoEx = (StatsGetFileInfoExFn)(void *)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetFileInformationByHandleEx");
    return TRUE;
}

static StatsGetFileInfoExFn stats_get_file_info_ex_fn(void) {
    InitOnceExecuteOnce(&g_get_file_info_ex_init, stats_file_info_ex_init_cb, NULL, NULL);
    return g_pGetFileInfoEx;
}

static BOOL CALLBACK stats_cache_lock_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    InitializeCriticalSection(&g_stats_cache_lock);
    return TRUE;
}

static void stats_cache_lock(void) {
    InitOnceExecuteOnce(&g_stats_cache_init, stats_cache_lock_init_cb, NULL, NULL);
    EnterCriticalSection(&g_stats_cache_lock);
}

static void stats_cache_unlock(void) {
    LeaveCriticalSection(&g_stats_cache_lock);
}

static int stats_has_read_error(void) { return stats_last_status == STATS_READ_FAILED; }
static void stats_suppress_read_warning(void) { if (stats_read_warning) stats_read_warning = 2; }
static void stats_read_failed(void) {
    stats_last_status = STATS_READ_FAILED;
    stats_needs_refresh = 1;
    if (!stats_read_warning) {
        stats_read_warning = 1;
        if (g_main_hwnd) PostMessageW(g_main_hwnd, WM_STATS_READ_FAILED, 0, 0);
    }
}

static void stats_cache_clear_entries_locked(void) {
    for (int i = 0; i < g_stats_cache.count; ++i) {
        free(g_stats_cache.entries[i].days);
    }
    free(g_stats_cache.entries);
    g_stats_cache.entries = NULL;
    g_stats_cache.count = 0;
    g_stats_cache.capacity = 0;
    g_stats_cache.initialized = 0;
    g_stats_cache.has_missing_grace = 0;
    g_stats_cache.files_present = 0;
    g_stats_cache.last_date[0] = '\0';
}

static void stats_cache_invalidate(void) {
    stats_cache_lock();
    stats_cache_clear_entries_locked();
    g_stats_cache.directory[0] = L'\0';
    ++stats_dir_epoch;
    stats_cache_unlock();
}

static int stats_is_csv_name(const wchar_t *name, int *out_adjustments) {
    if (!_wcsicmp(name, L"pomodoro_log.csv")) { *out_adjustments = 0; return 1; }
    if (!_wcsicmp(name, L"pomodoro_adjustments.csv")) { *out_adjustments = 1; return 1; }
    size_t len = wcslen(name);
    if (len > 17 && !_wcsnicmp(name, L"pomodoro_log_", 13) && !_wcsicmp(name + len - 4, L".csv")) {
        *out_adjustments = (_wcsnicmp(name, L"pomodoro_log_adjust_", 20) == 0);
        return 1;
    }
    return 0;
}

static int stats_filetime_eq(FILETIME a, FILETIME b) {
    return a.dwLowDateTime == b.dwLowDateTime && a.dwHighDateTime == b.dwHighDateTime;
}

static int stats_entry_add_day(StatsFileEntry *e, const char *date, int delta) {
    if (!delta) return 1;
    for (int i = 0; i < e->day_count; ++i) {
        if (!strcmp(e->days[i].date, date)) {
            LONGLONG n = (LONGLONG)e->days[i].count + delta;
            if (n < INT_MIN || n > INT_MAX) return 0;
            e->days[i].count = (int)n;
            return 1;
        }
    }
    if (e->day_count >= e->day_cap) {
        int new_cap = e->day_cap ? e->day_cap * 2 : 8;
        DayCount *next = (DayCount *)realloc(e->days, (size_t)new_cap * sizeof(DayCount));
        if (!next) return 0;
        e->days = next;
        e->day_cap = new_cap;
    }
    DayCount *item = &e->days[e->day_count++];
    strncpy(item->date, date, 10);
    item->date[10] = '\0';
    item->count = delta;
    return 1;
}

static int stats_parse_line(StatsFileEntry *e, const char *line, size_t len, int adjustments) {
    if (len == 127 && line[126] != '\n') return 0;
    char date[11] = {0};
    int delta = 1;
    if (adjustments) {
        if (sscanf(line, "%10[^,],%d", date, &delta) != 2) return 1;
    } else if (!parse_pomodoro_log_entry(line, date, &delta)) {
        return 1;
    }
    return stats_entry_add_day(e, date, delta);
}

/* Read CSV with bulk ReadFile + consistency re-check against concurrent writers. */
static int stats_read_file_entry(const wchar_t *path, int adjustments, StatsFileEntry *out_entry) {
    for (int attempt = 0; attempt < 3; ++attempt) {
        HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h == INVALID_HANDLE_VALUE) {
            return 0;
        }
        BY_HANDLE_FILE_INFORMATION before, after;
        if (!GetFileInformationByHandle(h, &before) || (before.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            CloseHandle(h);
            return 0;
        }
#ifdef POMODORO_TEST_IO
        ++stats_io_files_read;
#endif
        DayCount *saved_days = NULL;
        int saved_count = 0, saved_cap = 0;
        StatsFileEntry tmp;
        memset(&tmp, 0, sizeof(tmp));
        char chunk[65536];
        char line[128];
        size_t line_len = 0;
        int ok = 1;
        for (;;) {
            DWORD got = 0;
            if (!ReadFile(h, chunk, sizeof(chunk), &got, NULL)) { ok = 0; break; }
            if (got == 0) break;
            for (DWORD i = 0; i < got; ++i) {
                char c = chunk[i];
                if (c == '\r') continue;
                if (line_len < 127) {
                    line[line_len++] = c;
                } else {
                    /* Line exceeded 126 chars without newline -> same error as fgets(line,128). */
                    ok = 0;
                    break;
                }
                if (c == '\n') {
                    line[line_len] = '\0';
#ifdef POMODORO_TEST_IO
                    stats_io_bytes_parsed += (ULONGLONG)line_len;
#endif
                    if (!stats_parse_line(&tmp, line, line_len, adjustments)) { ok = 0; break; }
                    line_len = 0;
                }
            }
            if (!ok) break;
        }
        if (ok && line_len > 0) {
            line[line_len] = '\0';
#ifdef POMODORO_TEST_IO
            stats_io_bytes_parsed += (ULONGLONG)line_len;
#endif
            if (!stats_parse_line(&tmp, line, line_len, adjustments)) ok = 0;
        }
        int got_after = GetFileInformationByHandle(h, &after);
        FILETIME basic_ctime = after.ftCreationTime;
        if (got_after) {
            StatsGetFileInfoExFn pGetInfoEx = stats_get_file_info_ex_fn();
            if (pGetInfoEx) {
                StatsFileBasicInfo basic;
                /* 0 = FileBasicInfo */
                if (pGetInfoEx(h, 0, &basic, sizeof(basic))) {
                    basic_ctime.dwLowDateTime = basic.ChangeTime.LowPart;
                    basic_ctime.dwHighDateTime = (DWORD)basic.ChangeTime.HighPart;
                }
            }
        }
        CloseHandle(h);
        if (!ok) {
            free(tmp.days);
            return 0;
        }
        if (!got_after ||
            before.nFileSizeLow != after.nFileSizeLow ||
            before.nFileSizeHigh != after.nFileSizeHigh ||
            !stats_filetime_eq(before.ftLastWriteTime, after.ftLastWriteTime)) {
            free(tmp.days);
            continue; /* File changed mid-read; retry. */
        }
        saved_days = tmp.days;
        saved_count = tmp.day_count;
        saved_cap = tmp.day_cap;
        free(out_entry->days);
        out_entry->days = saved_days;
        out_entry->day_count = saved_count;
        out_entry->day_cap = saved_cap;
        out_entry->volume_serial = after.dwVolumeSerialNumber;
        out_entry->file_id = (((ULONGLONG)after.nFileIndexHigh) << 32) | after.nFileIndexLow;
        out_entry->has_file_id = (out_entry->file_id != 0);
        out_entry->file_size = (((ULONGLONG)after.nFileSizeHigh) << 32) | after.nFileSizeLow;
        out_entry->mtime = after.ftLastWriteTime;
        out_entry->ctime = basic_ctime;
        out_entry->adjustments = adjustments;
        return 1;
    }
    return 0;
}

static int stats_enum_dir(const wchar_t *directory, StatsDirMeta **out_list, int *out_count, DWORD *out_vol) {
    *out_list = NULL;
    *out_count = 0;
    *out_vol = 0;
    int cap = 0, count = 0;
    StatsDirMeta *list = NULL;

    StatsGetFileInfoExFn pGetInfoEx = stats_get_file_info_ex_fn();

    HANDLE hDir = CreateFileW(directory, FILE_LIST_DIRECTORY | FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
        OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
    if (hDir != INVALID_HANDLE_VALUE && pGetInfoEx) {
        BY_HANDLE_FILE_INFORMATION dinfo;
        if (GetFileInformationByHandle(hDir, &dinfo)) {
            *out_vol = dinfo.dwVolumeSerialNumber;
        }
        unsigned char *buf = (unsigned char *)malloc(65536);
        if (buf) {
            int ok = 1;
            int supported = 1;
            for (;;) {
                /* 10 = FileIdBothDirectoryInfo */
                if (!pGetInfoEx(hDir, 10, buf, 65536)) {
                    DWORD err = GetLastError();
                    if (err == ERROR_NO_MORE_FILES) break;
                    if (count == 0) supported = 0;
                    else ok = 0;
                    break;
                }
                StatsFileIdBothDirInfo *info = (StatsFileIdBothDirInfo *)buf;
                for (;;) {
                    if (!(info->FileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                        size_t name_chars = info->FileNameLength / sizeof(wchar_t);
                        if (name_chars > 0 && name_chars < MAX_PATH) {
                            wchar_t name[MAX_PATH];
                            memcpy(name, info->FileName, name_chars * sizeof(wchar_t));
                            name[name_chars] = L'\0';
                            int adj = 0;
                            if (stats_is_csv_name(name, &adj)) {
                                if (count >= cap) {
                                    int ncap = cap ? cap * 2 : 64;
                                    StatsDirMeta *next = (StatsDirMeta *)realloc(list, (size_t)ncap * sizeof(StatsDirMeta));
                                    if (!next) { ok = 0; break; }
                                    list = next;
                                    cap = ncap;
                                }
                                StatsDirMeta *m = &list[count++];
                                wcscpy(m->name, name);
                                m->adjustments = adj;
                                m->file_size = (ULONGLONG)info->EndOfFile.QuadPart;
                                m->mtime.dwLowDateTime = info->LastWriteTime.LowPart;
                                m->mtime.dwHighDateTime = (DWORD)info->LastWriteTime.HighPart;
                                m->ctime.dwLowDateTime = info->ChangeTime.LowPart;
                                m->ctime.dwHighDateTime = (DWORD)info->ChangeTime.HighPart;
                                m->file_id = (ULONGLONG)info->FileId.QuadPart;
                                m->has_file_id = (m->file_id != 0);
                            }
                        }
                    }
                    if (!info->NextEntryOffset) break;
                    info = (StatsFileIdBothDirInfo *)((unsigned char *)info + info->NextEntryOffset);
                }
                if (!ok) break;
            }
            free(buf);
            CloseHandle(hDir);
            if (supported) {
                if (!ok) { free(list); return 0; }
                *out_list = list;
                *out_count = count;
                return 1;
            }
            free(list);
            list = NULL; count = 0; cap = 0;
        } else {
            CloseHandle(hDir);
        }
    } else if (hDir != INVALID_HANDLE_VALUE) {
        CloseHandle(hDir);
    }

    /* Fallback: FindFirstFileW + no file_id (always re-read or match size+mtime). */
    wchar_t pattern[MAX_PATH];
    if (swprintf(pattern, MAX_PATH, L"%ls\\*.csv", directory) < 0) return 0;
    WIN32_FIND_DATAW item;
    HANDLE find = FindFirstFileW(pattern, &item);
    if (find == INVALID_HANDLE_VALUE) {
        return GetLastError() == ERROR_FILE_NOT_FOUND;
    }
    int ok = 1;
    do {
        if (item.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        int adj = 0;
        if (!stats_is_csv_name(item.cFileName, &adj)) continue;
        if (count >= cap) {
            int ncap = cap ? cap * 2 : 64;
            StatsDirMeta *next = (StatsDirMeta *)realloc(list, (size_t)ncap * sizeof(StatsDirMeta));
            if (!next) { ok = 0; break; }
            list = next;
            cap = ncap;
        }
        StatsDirMeta *m = &list[count++];
        wcscpy(m->name, item.cFileName);
        m->adjustments = adj;
        m->file_size = (((ULONGLONG)item.nFileSizeHigh) << 32) | item.nFileSizeLow;
        m->mtime = item.ftLastWriteTime;
        m->ctime = item.ftCreationTime;
        m->file_id = 0;
        m->has_file_id = 0;
    } while (FindNextFileW(find, &item));
    if (ok && GetLastError() != ERROR_NO_MORE_FILES) ok = 0;
    FindClose(find);
    if (!ok) { free(list); return 0; }
    *out_list = list;
    *out_count = count;
    return 1;
}

static int stats_date_key(const char *date) {
    int y = 0, m = 0, d = 0;
    if (sscanf(date, "%d-%d-%d", &y, &m, &d) != 3) return -1;
    return y * 10000 + m * 100 + d;
}

static int stats_aggregate_cache_locked(const wchar_t *directory, time_t now, const struct tm *lt) {
    StatsSnapshot *s = &g_stats_cache.agg;
    memset(s, 0, sizeof(*s));
    s->now = now;
    s->year = lt->tm_year + 1900;
    s->month = lt->tm_mon + 1;
    s->day = lt->tm_mday;
    sprintf(s->date, "%04d-%02d-%02d", s->year, s->month, s->day);
    wcscpy(s->directory, directory);
    s->files = g_stats_cache.files_present;

    /* 8192-slot open-addressed hash table mapping YYYYMMDD -> index in s->days[4096]. */
    int ht_key[8192];
    int ht_idx[8192];
    memset(ht_key, -1, sizeof(ht_key));

    for (int i = 0; i < g_stats_cache.count; ++i) {
        const StatsFileEntry *e = &g_stats_cache.entries[i];
        for (int j = 0; j < e->day_count; ++j) {
            int delta = e->days[j].count;
            if (!delta) continue;
            int key = stats_date_key(e->days[j].date);
            if (key < 0) continue;
            unsigned slot = ((unsigned)key * 2654435761u) & 8191u;
            while (ht_key[slot] != -1 && ht_key[slot] != key) {
                slot = (slot + 1u) & 8191u;
            }
            if (ht_key[slot] == key) {
                int idx = ht_idx[slot];
                LONGLONG n = (LONGLONG)s->days[idx].count + delta;
                if (n < INT_MIN || n > INT_MAX) return 0;
                s->days[idx].count = (int)n;
            } else {
                if (s->count >= 4096) return 0;
                int idx = s->count++;
                ht_key[slot] = key;
                ht_idx[slot] = idx;
                strncpy(s->days[idx].date, e->days[j].date, 10);
                s->days[idx].date[10] = '\0';
                s->days[idx].count = delta;
            }
        }
    }

    LONGLONG total = 0, year = 0, month = 0, week = 0;
    int today = 0;
    for (int i = 0; i < s->count; ++i) {
        int y = 0, m = 0, d = 0;
        if (sscanf(s->days[i].date, "%d-%d-%d", &y, &m, &d) != 3) continue;
        int n = max(0, s->days[i].count);
        s->days[i].count = n;
        total += n;
        if (y == s->year) year += n;
        if (y == s->year && m == s->month) month += n;
        if (!strcmp(s->days[i].date, s->date)) today = n;
        struct tm entry = {0};
        entry.tm_year = y - 1900;
        entry.tm_mon = m - 1;
        entry.tm_mday = d;
        entry.tm_hour = 12;
        double days = difftime(now, mktime(&entry)) / 86400.0;
        if (days >= 0 && days < 7) week += n;
    }
    s->total = (int)min(total, 999999);
    s->year_total = (int)min(year, 999999);
    s->month_total = (int)min(month, 999999);
    s->week = (int)min(week, 999999);
    s->today = clamp_int(today, 0, 9999);
    strcpy(g_stats_cache.last_date, s->date);
    return 1;
}

static unsigned stats_name_hash_lower(const wchar_t *s) {
    unsigned h = 2166136261u;
    while (*s) {
        h ^= (unsigned)towlower(*s++);
        h *= 16777619u;
    }
    return h;
}

static int stats_read_and_diff_dir(const wchar_t *directory,
    const StatsPrevMeta *prev_metas, int prev_count,
    StatsStagedUpdate **out_updates, int *out_update_count,
    int **out_seen_prev, int *out_meta_count) {
    *out_updates = NULL;
    *out_update_count = 0;
    *out_seen_prev = NULL;
    *out_meta_count = 0;

#ifdef POMODORO_TEST_IO
    ++stats_io_dir_checks;
    if (test_stats_read_failure) return 0;
#endif

    StatsDirMeta *metas = NULL;
    int meta_count = 0;
    DWORD dir_vol = 0;
    if (!stats_enum_dir(directory, &metas, &meta_count, &dir_vol)) {
        return 0;
    }

    int ht_cap = 64;
    while (ht_cap < prev_count * 2 + 16) ht_cap *= 2;
    int *ht = (int *)malloc((size_t)ht_cap * sizeof(int));
    if (!ht) { free(metas); return 0; }
    for (int i = 0; i < ht_cap; ++i) ht[i] = -1;
    for (int i = 0; i < prev_count; ++i) {
        unsigned slot = stats_name_hash_lower(prev_metas[i].name) & (unsigned)(ht_cap - 1);
        while (ht[slot] != -1) slot = (slot + 1u) & (unsigned)(ht_cap - 1);
        ht[slot] = i;
    }

    int *seen_prev = (int *)calloc((size_t)(prev_count + 1), sizeof(int));
    if (!seen_prev) { free(ht); free(metas); return 0; }

    StatsStagedUpdate *updates = NULL;
    int update_count = 0, update_cap = 0;
    int read_ok = 1;

    for (int i = 0; i < meta_count; ++i) {
        const StatsDirMeta *m = &metas[i];
        int prev_idx = -1;
        unsigned slot = stats_name_hash_lower(m->name) & (unsigned)(ht_cap - 1);
        while (ht[slot] != -1) {
            if (!_wcsicmp(prev_metas[ht[slot]].name, m->name)) {
                prev_idx = ht[slot];
                break;
            }
            slot = (slot + 1u) & (unsigned)(ht_cap - 1);
        }

        if (prev_idx >= 0) {
            seen_prev[prev_idx] = 1;
            const StatsPrevMeta *p = &prev_metas[prev_idx];
            int hit = p->has_file_id && m->has_file_id &&
                      p->file_id == m->file_id &&
                      p->volume_serial == dir_vol &&
                      p->file_size == m->file_size &&
                      stats_filetime_eq(p->mtime, m->mtime) &&
                      stats_filetime_eq(p->ctime, m->ctime);
            if (hit) continue;
        }

        wchar_t path[MAX_PATH];
        if (swprintf(path, MAX_PATH, L"%ls\\%ls", directory, m->name) < 0) { read_ok = 0; break; }
        StatsFileEntry tmp;
        memset(&tmp, 0, sizeof(tmp));
        wcscpy(tmp.name, m->name);
        if (!stats_read_file_entry(path, m->adjustments, &tmp)) {
            free(tmp.days);
            read_ok = 0;
            break;
        }
        tmp.ctime = m->ctime;
        if (m->has_file_id) {
            tmp.file_id = m->file_id;
            tmp.has_file_id = 1;
        }
        if (dir_vol) tmp.volume_serial = dir_vol;

        if (update_count >= update_cap) {
            int ncap = update_cap ? update_cap * 2 : 16;
            StatsStagedUpdate *next = (StatsStagedUpdate *)realloc(updates, (size_t)ncap * sizeof(StatsStagedUpdate));
            if (!next) { free(tmp.days); read_ok = 0; break; }
            updates = next;
            update_cap = ncap;
        }
        updates[update_count].existing_index = (prev_idx >= 0) ? prev_metas[prev_idx].cache_index : -1;
        updates[update_count].updated = tmp;
        ++update_count;
    }

    free(ht);
    free(metas);

    if (!read_ok) {
        for (int i = 0; i < update_count; ++i) free(updates[i].updated.days);
        free(updates);
        free(seen_prev);
        return 0;
    }

    *out_updates = updates;
    *out_update_count = update_count;
    *out_seen_prev = seen_prev;
    *out_meta_count = meta_count;
    return 1;
}

static int stats_commit_updates_locked(const wchar_t *directory, int meta_count,
    StatsStagedUpdate *updates, int update_count,
    const int *seen_existing, int prev_count,
    time_t now, const struct tm *lt, StatsSnapshot *out_snap) {
    char today[11];
    sprintf(today, "%04d-%02d-%02d", lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday);

    /* Pre-expand cache capacity once so commit never leaves half-updated state on OOM. */
    int new_entries = 0;
    for (int i = 0; i < update_count; ++i) {
        if (updates[i].existing_index < 0) ++new_entries;
    }
    if (g_stats_cache.count + new_entries > g_stats_cache.capacity) {
        int ncap = g_stats_cache.capacity ? g_stats_cache.capacity : 64;
        while (ncap < g_stats_cache.count + new_entries) ncap *= 2;
        StatsFileEntry *next = (StatsFileEntry *)realloc(g_stats_cache.entries, (size_t)ncap * sizeof(StatsFileEntry));
        if (!next) return 0;
        g_stats_cache.entries = next;
        g_stats_cache.capacity = ncap;
    }

    for (int i = 0; i < g_stats_cache.count; ++i) {
        g_stats_cache.entries[i].seen_this_scan = 0;
    }

    int changed = (update_count > 0);
    for (int i = 0; i < update_count; ++i) {
        if (updates[i].existing_index >= 0) {
            StatsFileEntry *dst = &g_stats_cache.entries[updates[i].existing_index];
            free(dst->days);
            *dst = updates[i].updated;
            dst->missing_strikes = 0;
            dst->seen_this_scan = 1;
        } else {
            StatsFileEntry *dst = &g_stats_cache.entries[g_stats_cache.count++];
            *dst = updates[i].updated;
            dst->missing_strikes = 0;
            dst->seen_this_scan = 1;
        }
        updates[i].updated.days = NULL; /* ownership transferred to cache */
    }

    /* Two-pass removal hysteresis for previously cached files. */
    int grace_count = 0;
    for (int i = prev_count - 1; i >= 0; --i) {
        if (i >= g_stats_cache.count) continue;
        if (g_stats_cache.entries[i].seen_this_scan) continue;
        if (seen_existing[i]) {
            g_stats_cache.entries[i].missing_strikes = 0;
            g_stats_cache.entries[i].seen_this_scan = 1;
            continue;
        }
        if (g_stats_cache.entries[i].missing_strikes == 0) {
            g_stats_cache.entries[i].missing_strikes = 1;
            ++grace_count;
        } else {
            free(g_stats_cache.entries[i].days);
            g_stats_cache.entries[i] = g_stats_cache.entries[--g_stats_cache.count];
            changed = 1;
        }
    }
    g_stats_cache.has_missing_grace = (grace_count > 0);
    g_stats_cache.files_present = meta_count;

    if (changed || !g_stats_cache.initialized || strcmp(g_stats_cache.last_date, today) != 0) {
        if (!stats_aggregate_cache_locked(directory, now, lt)) return 0;
        g_stats_cache.initialized = 1;
    } else {
        g_stats_cache.agg.now = now;
        g_stats_cache.agg.files = meta_count;
    }

    if (out_snap) *out_snap = g_stats_cache.agg;
    return 1;
}

static int stats_incremental_scan_locked(const wchar_t *directory, StatsSnapshot *out_snap) {
    time_t now = stats_current_time();
    struct tm lt;
    if (!stats_localtime(now, &lt)) return 0;

    if (_wcsicmp(g_stats_cache.directory, directory) != 0) {
        stats_cache_clear_entries_locked();
        wcscpy(g_stats_cache.directory, directory);
    }

    int prev_count = g_stats_cache.count;
    StatsPrevMeta *prev_metas = NULL;
    if (prev_count > 0) {
        prev_metas = (StatsPrevMeta *)malloc((size_t)prev_count * sizeof(StatsPrevMeta));
        if (!prev_metas) return 0;
        for (int i = 0; i < prev_count; ++i) {
            wcscpy(prev_metas[i].name, g_stats_cache.entries[i].name);
            prev_metas[i].volume_serial = g_stats_cache.entries[i].volume_serial;
            prev_metas[i].file_id = g_stats_cache.entries[i].file_id;
            prev_metas[i].has_file_id = g_stats_cache.entries[i].has_file_id;
            prev_metas[i].file_size = g_stats_cache.entries[i].file_size;
            prev_metas[i].mtime = g_stats_cache.entries[i].mtime;
            prev_metas[i].ctime = g_stats_cache.entries[i].ctime;
            prev_metas[i].cache_index = i;
        }
    }

    StatsStagedUpdate *updates = NULL;
    int update_count = 0, meta_count = 0;
    int *seen_prev = NULL;
    int ok = stats_read_and_diff_dir(directory, prev_metas, prev_count,
        &updates, &update_count, &seen_prev, &meta_count);
    free(prev_metas);
    if (!ok) return 0;

    ok = stats_commit_updates_locked(directory, meta_count, updates, update_count,
        seen_prev, prev_count, now, &lt, out_snap);
    for (int i = 0; i < update_count; ++i) free(updates[i].updated.days);
    free(updates);
    free(seen_prev);
    return ok;
}

static int stats_days_differ(const DayCount *a, int a_count, const DayCount *b, int b_count) {
    if (a_count != b_count) return 1;
    for (int i = 0; i < a_count; ++i) {
        int found = 0;
        for (int j = 0; j < b_count; ++j) {
            if (!strcmp(a[i].date, b[j].date)) {
                if (a[i].count != b[j].count) return 1;
                found = 1;
                break;
            }
        }
        if (!found) return 1;
    }
    return 0;
}

static int stats_publish_snapshot(const StatsSnapshot *s, int *out_any_day_changed, int *out_date_changed) {
    int any_changed = stats_days_differ(g_day_counts, g_day_count, s->days, s->count);
    int date_changed = (strcmp(stats_snapshot_date, s->date) != 0);
    memcpy(g_day_counts, s->days, (size_t)s->count * sizeof(DayCount));
    g_day_count = s->count;
    g_heatmap_total = s->total;
    g_heatmap_yearTotal = s->year_total;
    g_heatmap_monthTotal = s->month_total;
    g_heatmap_weekTotal = s->week;
    if (!g_heatmap_display_year || !g_heatmap_display_month) {
        g_heatmap_display_year = s->year;
        g_heatmap_display_month = s->month;
    }
    wcscpy(stats_snapshot_dir, s->directory);
    strcpy(stats_snapshot_date, s->date);
    stats_last_status = s->files ? STATS_READ_OK : STATS_READ_MISSING;
    stats_read_warning = 0;
    if (out_any_day_changed) *out_any_day_changed = any_changed;
    if (out_date_changed) *out_date_changed = date_changed;
    return s->today;
}

static void stats_note_local_write(const wchar_t *written_path) {
    if (!written_path || !written_path[0]) return;
    stats_cache_lock();
    ++stats_write_seq;
#ifdef POMODORO_TEST_IO
    if (test_stats_read_failure) {
        stats_cache_unlock();
        return;
    }
#endif
    if (g_stats_cache.initialized && !_wcsicmp(g_stats_cache.directory, g_data_dir)) {
        const wchar_t *base = wcsrchr(written_path, L'\\');
        base = base ? base + 1 : written_path;
        int adj = 0;
        if (stats_is_csv_name(base, &adj)) {
            StatsFileEntry tmp;
            memset(&tmp, 0, sizeof(tmp));
            wcscpy(tmp.name, base);
            if (stats_read_file_entry(written_path, adj, &tmp)) {
                int found = -1;
                for (int i = 0; i < g_stats_cache.count; ++i) {
                    if (!_wcsicmp(g_stats_cache.entries[i].name, base)) { found = i; break; }
                }
                if (found >= 0) {
                    free(g_stats_cache.entries[found].days);
                    g_stats_cache.entries[found] = tmp;
                    g_stats_cache.entries[found].missing_strikes = 0;
                } else {
                    if (g_stats_cache.count >= g_stats_cache.capacity) {
                        int ncap = g_stats_cache.capacity ? g_stats_cache.capacity * 2 : 64;
                        StatsFileEntry *next = (StatsFileEntry *)realloc(g_stats_cache.entries, (size_t)ncap * sizeof(StatsFileEntry));
                        if (next) {
                            g_stats_cache.entries = next;
                            g_stats_cache.capacity = ncap;
                        }
                    }
                    if (g_stats_cache.count < g_stats_cache.capacity) {
                        g_stats_cache.entries[g_stats_cache.count++] = tmp;
                        ++g_stats_cache.files_present;
                    } else {
                        free(tmp.days);
                    }
                }
                time_t now = stats_current_time();
                struct tm lt;
                if (stats_localtime(now, &lt) && stats_aggregate_cache_locked(g_data_dir, now, &lt)) {
                    int today = stats_publish_snapshot(&g_stats_cache.agg, NULL, NULL);
                    pomodoro_count = today;
                    stats_needs_refresh = 0;
                    strncpy(g_last_count_sync_date, g_stats_cache.agg.date, 10);
                    g_last_count_sync_date[10] = '\0';
                }
            } else {
                free(tmp.days);
            }
        }
    }
    stats_cache_unlock();
}

static void cloud_note_written(const wchar_t *path, const char *line, int adjustment) {
    (void)line; (void)adjustment;
    stats_note_local_write(path);
}

static int stats_verify_readable_for_edit(const wchar_t *directory) {
#ifdef POMODORO_TEST_IO
    if (test_stats_read_failure) return 0;
#endif
    stats_cache_lock();
    int has_grace = g_stats_cache.initialized &&
                    !_wcsicmp(g_stats_cache.directory, directory) &&
                    g_stats_cache.has_missing_grace;
    stats_cache_unlock();
    if (has_grace) return 0;
    if (cloud_has_missing_monthly_gap(directory)) return 0;

    StatsDirMeta *metas = NULL;
    int count = 0;
    DWORD vol = 0;
    if (!stats_enum_dir(directory, &metas, &count, &vol)) return 0;
    int ok = 1;
    for (int i = 0; i < count; ++i) {
        wchar_t path[MAX_PATH];
        if (swprintf(path, MAX_PATH, L"%ls\\%ls", directory, metas[i].name) < 0) { ok = 0; break; }
        HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h == INVALID_HANDLE_VALUE) { ok = 0; break; }
        CloseHandle(h);
    }
    free(metas);
    return ok;
}

static int stats_directory_readable(const wchar_t *directory) {
#ifdef POMODORO_TEST_IO
    if (test_stats_read_failure) return 0;
#endif
    StatsDirMeta *metas = NULL;
    int count = 0;
    DWORD vol = 0;
    if (!stats_enum_dir(directory, &metas, &count, &vol)) return 0;
    int ok = 1;
    for (int i = 0; i < count; ++i) {
        wchar_t path[MAX_PATH];
        if (swprintf(path, MAX_PATH, L"%ls\\%ls", directory, metas[i].name) < 0) { ok = 0; break; }
        StatsFileEntry tmp;
        memset(&tmp, 0, sizeof(tmp));
        int rok = stats_read_file_entry(path, metas[i].adjustments, &tmp);
        free(tmp.days);
        if (!rok) { ok = 0; break; }
    }
    free(metas);
    return ok;
}

static int stats_snapshot_read(StatsSnapshot *s) {
    stats_cache_lock();
    int ok = stats_incremental_scan_locked(g_data_dir, s);
    stats_cache_unlock();
    return ok && !_wcsicmp(s->directory, g_data_dir);
}

static int stats_try_today(int *value) {
    StatsSnapshot *s = (StatsSnapshot *)calloc(1, sizeof(*s));
    if (!s) { stats_read_failed(); return 0; }
    if (!stats_snapshot_read(s)) { free(s); stats_read_failed(); return 0; }
    *value = stats_publish_snapshot(s, NULL, NULL);
    free(s);
    return 1;
}

static int stats_try_today_ex(int *value, int *out_any_day_changed, int *out_date_changed) {
    StatsSnapshot *s = (StatsSnapshot *)calloc(1, sizeof(*s));
    if (!s) { stats_read_failed(); return 0; }
    if (!stats_snapshot_read(s)) { free(s); stats_read_failed(); return 0; }
    *value = stats_publish_snapshot(s, out_any_day_changed, out_date_changed);
    free(s);
    return 1;
}

static int stats_fallback_credit(int count) {
    int value;
    if (!stats_try_today(&value)) return 0;
    time_t now = stats_current_time();
    struct tm date;
    if (!stats_localtime(now, &date)) return 0;
    char today[11];
    sprintf(today, "%04d-%02d-%02d", date.tm_year + 1900, date.tm_mon + 1, date.tm_mday);
    if (strcmp(today, stats_snapshot_date) || _wcsicmp(g_data_dir, stats_snapshot_dir)) return 0;
    int raw = get_day_count_value(date.tm_year + 1900, date.tm_mon + 1, date.tm_mday);
    if ((LONGLONG)raw + count > INT_MAX) return 0;
    char line[96];
    sprintf(line, "%s,%d\n", today, count);
    return stats_append_record(1, line);
}

static DWORD WINAPI stats_async_worker(LPVOID param) {
    StatsScanJob *job = (StatsScanJob *)param;
    StatsScanResult *res = (StatsScanResult *)calloc(1, sizeof(*res));
    if (res) {
        res->dir_epoch = job->dir_epoch;
        res->write_seq = job->write_seq;
        wcscpy(res->directory, job->directory);

        /* Phase 1 (lock held briefly): snapshot metadata only. */
        int prev_count = 0;
        StatsPrevMeta *prev_metas = NULL;
        unsigned snap_write_seq = 0;
        int abort_stale = 0;
        stats_cache_lock();
        if (stats_shutting_down || job->dir_epoch != stats_dir_epoch) {
            abort_stale = 1;
        } else {
            snap_write_seq = stats_write_seq;
            if (!_wcsicmp(g_stats_cache.directory, job->directory) && g_stats_cache.count > 0) {
                prev_count = g_stats_cache.count;
                prev_metas = (StatsPrevMeta *)malloc((size_t)prev_count * sizeof(StatsPrevMeta));
                if (prev_metas) {
                    for (int i = 0; i < prev_count; ++i) {
                        wcscpy(prev_metas[i].name, g_stats_cache.entries[i].name);
                        prev_metas[i].volume_serial = g_stats_cache.entries[i].volume_serial;
                        prev_metas[i].file_id = g_stats_cache.entries[i].file_id;
                        prev_metas[i].has_file_id = g_stats_cache.entries[i].has_file_id;
                        prev_metas[i].file_size = g_stats_cache.entries[i].file_size;
                        prev_metas[i].mtime = g_stats_cache.entries[i].mtime;
                        prev_metas[i].ctime = g_stats_cache.entries[i].ctime;
                        prev_metas[i].cache_index = i;
                    }
                } else {
                    prev_count = 0;
                }
            }
        }
        stats_cache_unlock();

        if (abort_stale) {
            res->stale = 1;
        } else {
            /* Phase 2 (NO lock held): all disk I/O runs concurrently with UI and local writes. */
            if (job->mode == DATA_LOC_ONEDRIVE) {
                flush_cloud_credits_for_dir(job->directory, job->mode);
            }
            StatsStagedUpdate *updates = NULL;
            int update_count = 0, meta_count = 0;
            int *seen_prev = NULL;
            int io_ok = stats_read_and_diff_dir(job->directory, prev_metas, prev_count,
                &updates, &update_count, &seen_prev, &meta_count);
            free(prev_metas);

#ifdef POMODORO_TEST_IO
            if (test_stats_scan_gate_enter) SetEvent(test_stats_scan_gate_enter);
            if (test_stats_scan_gate_release) WaitForSingleObject(test_stats_scan_gate_release, 5000);
#endif

            /* Phase 3 (lock held briefly): re-validate epoch & write_seq before committing. */
            time_t now = stats_current_time();
            struct tm lt;
            int got_tm = stats_localtime(now, &lt);

            stats_cache_lock();
            if (stats_shutting_down || job->dir_epoch != stats_dir_epoch) {
                res->stale = 1;
            } else if (stats_write_seq != snap_write_seq) {
                res->stale = 1;
                InterlockedExchange(&stats_async_rescan, 1);
            } else if (io_ok && got_tm) {
                if (_wcsicmp(g_stats_cache.directory, job->directory) != 0) {
                    res->stale = 1;
                } else {
                    res->ok = stats_commit_updates_locked(job->directory, meta_count,
                        updates, update_count, seen_prev, prev_count, now, &lt, &res->snap);
                    res->files_present = res->snap.files;
                }
            }
            stats_cache_unlock();

            for (int i = 0; i < update_count; ++i) free(updates[i].updated.days);
            free(updates);
            free(seen_prev);
        }
    }
    HWND hwnd = job->hwnd;
    free(job);
    if (!stats_shutting_down && hwnd && IsWindow(hwnd) && PostMessageW(hwnd, WM_STATS_SCAN_DONE, 0, (LPARAM)res)) {
        return 0;
    }
    free(res);
    InterlockedExchange(&stats_async_busy, 0);
    return 0;
}

static void stats_start_async_refresh(HWND hwnd) {
    if (stats_shutting_down || !hwnd) return;
    if (InterlockedCompareExchange(&stats_async_busy, 1, 0) != 0) {
        InterlockedExchange(&stats_async_rescan, 1);
        return;
    }
    StatsScanJob *job = (StatsScanJob *)calloc(1, sizeof(*job));
    if (!job) {
        InterlockedExchange(&stats_async_busy, 0);
        return;
    }
    stats_cache_lock();
    job->hwnd = hwnd;
    wcscpy(job->directory, g_data_dir);
    job->mode = g_data_location_mode;
    job->dir_epoch = stats_dir_epoch;
    job->write_seq = stats_write_seq;
    stats_cache_unlock();
    HANDLE th = CreateThread(NULL, 0, stats_async_worker, job, 0, NULL);
    if (!th) {
        free(job);
        InterlockedExchange(&stats_async_busy, 0);
        return;
    }
    if (stats_async_thread) CloseHandle(stats_async_thread);
    stats_async_thread = th;
}

static void stats_shutdown_async(void) {
    InterlockedExchange(&stats_shutting_down, 1);
    HANDLE th = stats_async_thread;
    if (th) {
        WaitForSingleObject(th, 2000);
        CloseHandle(th);
        stats_async_thread = NULL;
    }
    stats_cache_lock();
    stats_cache_clear_entries_locked();
    stats_cache_unlock();
}

static void stats_handle_scan_done(HWND hwnd, StatsScanResult *res) {
    if (stats_async_thread) {
        CloseHandle(stats_async_thread);
        stats_async_thread = NULL;
    }
    InterlockedExchange(&stats_async_busy, 0);
    ++stats_async_completed_seq;
    if (res) {
        stats_cache_lock();
        int fresh = !stats_shutting_down &&
                    res->dir_epoch == stats_dir_epoch &&
                    res->write_seq == stats_write_seq &&
                    !_wcsicmp(res->directory, g_data_dir);
        stats_cache_unlock();
        if (!res->stale && fresh) {
            if (res->ok) {
                int any_changed = 0, date_changed = 0;
                int newCount = stats_publish_snapshot(&res->snap, &any_changed, &date_changed);
                stats_needs_refresh = 0;
                strncpy(g_last_count_sync_date, res->snap.date, 10);
                g_last_count_sync_date[10] = '\0';
                if ((any_changed || date_changed) && g_hHeatmapWnd) {
                    if (g_heatmap_selected_day > 0) {
                        int c = get_day_count_value(g_heatmap_display_year, g_heatmap_display_month, g_heatmap_selected_day);
                        swprintf(g_heatmap_info_text, 160, L"%04d-%02d-%02d 完成番茄钟: %d",
                            g_heatmap_display_year, g_heatmap_display_month, g_heatmap_selected_day, c);
                    }
                    InvalidateRect(g_hHeatmapWnd, NULL, TRUE);
                }
                if (newCount != pomodoro_count) {
                    pomodoro_count = newCount;
                    if (hwnd && nid.hWnd) refresh_timer_icon_by_state(hwnd);
                }
            } else {
                stats_read_failed();
            }
        }
        free(res);
    }
    if (!stats_shutting_down && InterlockedExchange(&stats_async_rescan, 0)) {
        stats_start_async_refresh(hwnd);
    }
}

#endif
