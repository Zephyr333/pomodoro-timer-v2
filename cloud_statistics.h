#ifndef POMODORO_CLOUD_STATISTICS_H
#define POMODORO_CLOUD_STATISTICS_H

/* Independent writers never replace one another's log. Legacy logs are read-only
   in OneDrive mode. device.json lives beside the executable and is never exported,
   imported, migrated, or placed in the OneDrive data directory. */

static wchar_t cloud_writer[40];
static time_t stats_current_time(void);
static int stats_localtime(time_t t, struct tm *out);

#ifdef POMODORO_TEST_IO
static wchar_t test_app_dir[MAX_PATH];
static wchar_t test_machine_fingerprint[128];
static int test_app_dir_readonly;
static int test_pending_dir_unwritable;
#endif

typedef struct {
    char month[8];
    char file[160];
    ULONGLONG size;
    char hash[17];
    DWORD vol;
    DWORD idx_hi;
    DWORD idx_lo;
    int has_written;
} CloudLogSlot;

typedef struct {
    int loaded;
    int ephemeral;
    char device_id[17];
    char machine_hash[17];
    char install_dir_hash[17];
    char data_dir_hash[17];
    char gap_month[8];
    char gap_file[160];
    CloudLogSlot completion;
    CloudLogSlot adjustment;
} CloudDeviceState;

static CloudDeviceState g_cloud_state;
static CRITICAL_SECTION g_cloud_state_lock;
static INIT_ONCE g_cloud_state_init = INIT_ONCE_STATIC_INIT;

static BOOL CALLBACK cloud_lock_init_cb(PINIT_ONCE once, PVOID param, PVOID *ctx) {
    (void)once; (void)param; (void)ctx;
    InitializeCriticalSection(&g_cloud_state_lock);
    return TRUE;
}

static void cloud_lock(void) {
    InitOnceExecuteOnce(&g_cloud_state_init, cloud_lock_init_cb, NULL, NULL);
    EnterCriticalSection(&g_cloud_state_lock);
}

static void cloud_unlock(void) {
    LeaveCriticalSection(&g_cloud_state_lock);
}

static void cloud_reset_runtime_state(void) {
    cloud_lock();
    memset(&g_cloud_state, 0, sizeof(g_cloud_state));
    cloud_writer[0] = L'\0';
    cloud_unlock();
}

static ULONGLONG cloud_fnv1a_update(ULONGLONG h, const void *data, size_t len) {
    const unsigned char *p = (const unsigned char *)data;
    for (size_t i = 0; i < len; ++i) {
        h ^= (ULONGLONG)p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

static void cloud_hash_hex(ULONGLONG h, char out[17]) {
    sprintf(out, "%016llx", (unsigned long long)h);
}

static void cloud_hash_bytes(const void *data, size_t len, char out[17]) {
    ULONGLONG h = cloud_fnv1a_update(14695981039346656037ULL, data, len);
    cloud_hash_hex(h, out);
}

static void cloud_hash_wpath_lower(const wchar_t *path, char out[17]) {
    ULONGLONG h = 14695981039346656037ULL;
    if (path) {
        for (size_t i = 0; path[i]; ++i) {
            wchar_t c = towlower(path[i]);
            h = cloud_fnv1a_update(h, &c, sizeof(c));
        }
    }
    cloud_hash_hex(h, out);
}

static int cloud_new_id(wchar_t out[40]) {
    GUID id;
    return SUCCEEDED(CoCreateGuid(&id)) && StringFromGUID2(&id, out, 40) > 0;
}

static int cloud_new_hex(char *out, int hex_chars) {
    GUID id;
    if (FAILED(CoCreateGuid(&id))) return 0;
    const unsigned char *b = (const unsigned char *)&id;
    static const char hex[] = "0123456789abcdef";
    for (int i = 0; i < hex_chars && i / 2 < 16; ++i) {
        unsigned v = (i % 2 == 0) ? (b[i / 2] >> 4) : (b[i / 2] & 0xF);
        out[i] = hex[v];
    }
    out[hex_chars] = '\0';
    return 1;
}

static int cloud_valid_hex(const char *s, int exact_len) {
    if (!s || (int)strlen(s) != exact_len) return 0;
    for (int i = 0; i < exact_len; ++i) {
        char c = s[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return 0;
    }
    return 1;
}

static void cloud_get_app_dir(wchar_t out[MAX_PATH]) {
#ifdef POMODORO_TEST_IO
    if (test_app_dir[0]) {
        wcsncpy(out, test_app_dir, MAX_PATH - 1);
        out[MAX_PATH - 1] = L'\0';
        return;
    }
#endif
    get_module_directory(out, MAX_PATH);
}

static void cloud_compute_machine_hash(char out[17]) {
#ifdef POMODORO_TEST_IO
    if (test_machine_fingerprint[0]) {
        cloud_hash_wpath_lower(test_machine_fingerprint, out);
        return;
    }
#endif
    wchar_t comp[MAX_COMPUTERNAME_LENGTH + 4] = {0};
    DWORD n = MAX_COMPUTERNAME_LENGTH + 1;
    GetComputerNameW(comp, &n);
    wchar_t win_dir[MAX_PATH] = {0};
    DWORD serial = 0;
    if (GetWindowsDirectoryW(win_dir, MAX_PATH) >= 3) {
        wchar_t root[4] = { win_dir[0], L':', L'\\', L'\0' };
        GetVolumeInformationW(root, NULL, 0, &serial, NULL, NULL, NULL, 0);
    }
    wchar_t combined[MAX_COMPUTERNAME_LENGTH + 32];
    swprintf(combined, MAX_COMPUTERNAME_LENGTH + 32, L"%ls|%08lx", comp, (unsigned long)serial);
    cloud_hash_wpath_lower(combined, out);
}

static int cloud_extract_json_str(const char *obj, const char *key, char *out, size_t out_size) {
    if (!obj || !key || !out || out_size == 0) return 0;
    const char *p = strstr(obj, key);
    if (!p) return 0;
    p += strlen(key);
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (*p != ':') return 0;
    ++p;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (*p != '"') return 0;
    ++p;
    size_t i = 0;
    while (*p && *p != '"' && i + 1 < out_size) {
        if (*p == '\\' && p[1]) ++p;
        out[i++] = *p++;
    }
    if (*p != '"') return 0;
    out[i] = '\0';
    return 1;
}

static int cloud_extract_json_u64(const char *obj, const char *key, ULONGLONG *out) {
    if (!obj || !key || !out) return 0;
    const char *p = strstr(obj, key);
    if (!p) return 0;
    p += strlen(key);
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (*p != ':') return 0;
    ++p;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (*p < '0' || *p > '9') return 0;
    char *end = NULL;
    unsigned long long v = _strtoui64(p, &end, 10);
    if (end == p) return 0;
    *out = (ULONGLONG)v;
    return 1;
}

static int cloud_extract_json_object(const char *src, const char *key, char *out, size_t out_size) {
    const char *p = strstr(src, key);
    if (!p) return 0;
    p += strlen(key);
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (*p != ':') return 0;
    ++p;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (*p != '{') return 0;
    const char *start = p;
    int depth = 0, in_str = 0;
    while (*p) {
        if (*p == '"' && (p == start || p[-1] != '\\')) in_str = !in_str;
        else if (!in_str) {
            if (*p == '{') ++depth;
            else if (*p == '}') {
                --depth;
                if (depth == 0) {
                    size_t len = (size_t)(p - start + 1);
                    if (len >= out_size) return 0;
                    memcpy(out, start, len);
                    out[len] = '\0';
                    return 1;
                }
            }
        }
        ++p;
    }
    return 0;
}

static void cloud_parse_slot(const char *root, const char *key, CloudLogSlot *slot) {
    memset(slot, 0, sizeof(*slot));
    char obj[1024];
    if (!cloud_extract_json_object(root, key, obj, sizeof(obj))) return;
    ULONGLONG hw = 0, vol = 0, hi = 0, lo = 0, sz = 0;
    if (!cloud_extract_json_u64(obj, "\"has_written\"", &hw) || !hw) return;
    if (!cloud_extract_json_str(obj, "\"month\"", slot->month, sizeof(slot->month))) return;
    if (!cloud_extract_json_str(obj, "\"file\"", slot->file, sizeof(slot->file))) return;
    if (!cloud_extract_json_str(obj, "\"hash\"", slot->hash, sizeof(slot->hash))) return;
    if (!cloud_extract_json_u64(obj, "\"size\"", &sz)) return;
    if (!cloud_extract_json_u64(obj, "\"vol\"", &vol)) return;
    if (!cloud_extract_json_u64(obj, "\"idx_hi\"", &hi)) return;
    if (!cloud_extract_json_u64(obj, "\"idx_lo\"", &lo)) return;
    slot->size = sz;
    slot->vol = (DWORD)vol;
    slot->idx_hi = (DWORD)hi;
    slot->idx_lo = (DWORD)lo;
    slot->has_written = 1;
}

static int cloud_device_json_path(wchar_t out[MAX_PATH]) {
    wchar_t app_dir[MAX_PATH];
    cloud_get_app_dir(app_dir);
    return swprintf(out, MAX_PATH, L"%ls\\device.json", app_dir) > 0;
}

static int cloud_save_device_state_locked(void) {
#ifdef POMODORO_TEST_IO
    if (test_app_dir_readonly) {
        g_cloud_state.ephemeral = 1;
        return 0;
    }
#endif
    wchar_t app_dir[MAX_PATH], path[MAX_PATH], stage[MAX_PATH];
    cloud_get_app_dir(app_dir);
    if (swprintf(path, MAX_PATH, L"%ls\\device.json", app_dir) < 0) return 0;
    if (!GetTempFileNameW(app_dir, L"pmd", 0, stage)) {
        g_cloud_state.ephemeral = 1;
        return 0;
    }
    char json[2560];
    int n = snprintf(json, sizeof(json),
        "{\"version\":1,\"device_id\":\"%s\",\"machine_hash\":\"%s\",\"install_dir_hash\":\"%s\",\"data_dir_hash\":\"%s\","
        "\"gap_month\":\"%s\",\"gap_file\":\"%s\","
        "\"completion\":{\"has_written\":%d,\"month\":\"%s\",\"file\":\"%s\",\"size\":%llu,\"hash\":\"%s\",\"vol\":%lu,\"idx_hi\":%lu,\"idx_lo\":%lu},"
        "\"adjustment\":{\"has_written\":%d,\"month\":\"%s\",\"file\":\"%s\",\"size\":%llu,\"hash\":\"%s\",\"vol\":%lu,\"idx_hi\":%lu,\"idx_lo\":%lu}}\n",
        g_cloud_state.device_id, g_cloud_state.machine_hash, g_cloud_state.install_dir_hash, g_cloud_state.data_dir_hash,
        g_cloud_state.gap_month, g_cloud_state.gap_file,
        g_cloud_state.completion.has_written, g_cloud_state.completion.month, g_cloud_state.completion.file,
        (unsigned long long)g_cloud_state.completion.size, g_cloud_state.completion.hash,
        (unsigned long)g_cloud_state.completion.vol, (unsigned long)g_cloud_state.completion.idx_hi, (unsigned long)g_cloud_state.completion.idx_lo,
        g_cloud_state.adjustment.has_written, g_cloud_state.adjustment.month, g_cloud_state.adjustment.file,
        (unsigned long long)g_cloud_state.adjustment.size, g_cloud_state.adjustment.hash,
        (unsigned long)g_cloud_state.adjustment.vol, (unsigned long)g_cloud_state.adjustment.idx_hi, (unsigned long)g_cloud_state.adjustment.idx_lo);
    if (n <= 0 || n >= (int)sizeof(json)) {
        DeleteFileW(stage);
        return 0;
    }
    HANDLE h = CreateFileW(stage, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_FLAG_WRITE_THROUGH, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        DeleteFileW(stage);
        g_cloud_state.ephemeral = 1;
        return 0;
    }
    DWORD written = 0;
    int ok = WriteFile(h, json, (DWORD)n, &written, NULL) && written == (DWORD)n && FlushFileBuffers(h);
    CloseHandle(h);
    if (ok) ok = replace_with_retry(stage, path);
    if (!ok) {
        DeleteFileW(stage);
        g_cloud_state.ephemeral = 1;
        return 0;
    }
    g_cloud_state.ephemeral = 0;
    return 1;
}

static void cloud_set_writer_wide(const char id[17]) {
    for (int i = 0; i < 16; ++i) cloud_writer[i] = (wchar_t)id[i];
    cloud_writer[16] = L'\0';
}

static int cloud_ensure_state_locked(void) {
    wchar_t app_dir[MAX_PATH];
    cloud_get_app_dir(app_dir);
    char cur_machine[17], cur_install[17], cur_data[17];
    cloud_compute_machine_hash(cur_machine);
    cloud_hash_wpath_lower(app_dir, cur_install);
    cloud_hash_wpath_lower(g_data_dir, cur_data);

    if (g_cloud_state.loaded &&
        !strcmp(g_cloud_state.machine_hash, cur_machine) &&
        !strcmp(g_cloud_state.install_dir_hash, cur_install)) {
        if (strcmp(g_cloud_state.data_dir_hash, cur_data) != 0) {
            strcpy(g_cloud_state.data_dir_hash, cur_data);
            g_cloud_state.gap_month[0] = '\0';
            g_cloud_state.gap_file[0] = '\0';
            memset(&g_cloud_state.completion, 0, sizeof(g_cloud_state.completion));
            memset(&g_cloud_state.adjustment, 0, sizeof(g_cloud_state.adjustment));
        }
        cloud_set_writer_wide(g_cloud_state.device_id);
        return 1;
    }

    memset(&g_cloud_state, 0, sizeof(g_cloud_state));
    strcpy(g_cloud_state.machine_hash, cur_machine);
    strcpy(g_cloud_state.install_dir_hash, cur_install);
    strcpy(g_cloud_state.data_dir_hash, cur_data);

    wchar_t path[MAX_PATH];
    int loaded_valid = 0;
    if (cloud_device_json_path(path)) {
        FILE *f = _wfopen(path, L"rb");
        if (f) {
            char buf[2560];
            size_t len = fread(buf, 1, sizeof(buf) - 1, f);
            int complete = (fgetc(f) == EOF) && !ferror(f);
            fclose(f);
            buf[len] = '\0';
            if (complete && len > 0) {
                ULONGLONG ver = 0;
                char dev_id[32] = {0}, f_machine[32] = {0}, f_install[32] = {0}, f_data[32] = {0};
                if (cloud_extract_json_u64(buf, "\"version\"", &ver) && ver == 1 &&
                    cloud_extract_json_str(buf, "\"device_id\"", dev_id, sizeof(dev_id)) &&
                    cloud_valid_hex(dev_id, 16) &&
                    cloud_extract_json_str(buf, "\"machine_hash\"", f_machine, sizeof(f_machine)) &&
                    cloud_extract_json_str(buf, "\"install_dir_hash\"", f_install, sizeof(f_install)) &&
                    !strcmp(f_machine, cur_machine) && !strcmp(f_install, cur_install)) {
                    strcpy(g_cloud_state.device_id, dev_id);
                    if (cloud_extract_json_str(buf, "\"data_dir_hash\"", f_data, sizeof(f_data)) &&
                        !strcmp(f_data, cur_data)) {
                        cloud_extract_json_str(buf, "\"gap_month\"", g_cloud_state.gap_month, sizeof(g_cloud_state.gap_month));
                        cloud_extract_json_str(buf, "\"gap_file\"", g_cloud_state.gap_file, sizeof(g_cloud_state.gap_file));
                        cloud_parse_slot(buf, "\"completion\"", &g_cloud_state.completion);
                        cloud_parse_slot(buf, "\"adjustment\"", &g_cloud_state.adjustment);
                    }
                    loaded_valid = 1;
                }
            }
        }
    }

    if (!loaded_valid) {
        if (!cloud_new_hex(g_cloud_state.device_id, 16)) return 0;
        cloud_save_device_state_locked();
    }
    g_cloud_state.loaded = 1;
    cloud_set_writer_wide(g_cloud_state.device_id);
    return 1;
}

static int cloud_writer_id(void) {
    cloud_lock();
    int ok = cloud_ensure_state_locked();
    cloud_unlock();
    return ok;
}

static int cloud_extract_month(const char *line, char out[8]) {
    if (!line || strlen(line) < 7) return 0;
    for (int i = 0; i < 7; ++i) {
        if (i == 4) { if (line[i] != '-') return 0; }
        else if (line[i] < '0' || line[i] > '9') return 0;
    }
    memcpy(out, line, 7);
    out[7] = '\0';
    return 1;
}

static int cloud_extract_date(const char *line, char out[11]) {
    if (!line || strlen(line) < 10) return 0;
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) { if (line[i] != '-') return 0; }
        else if (line[i] < '0' || line[i] > '9') return 0;
    }
    memcpy(out, line, 10);
    out[10] = '\0';
    return 1;
}

static int cloud_read_file_all_and_info(const wchar_t *path, unsigned char **out_buf, ULONGLONG *out_size,
    DWORD *out_vol, DWORD *out_hi, DWORD *out_lo, char out_hash[17]) {
    *out_buf = NULL;
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    BY_HANDLE_FILE_INFORMATION info;
    if (!GetFileInformationByHandle(h, &info) || (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        CloseHandle(h);
        return 0;
    }
    LARGE_INTEGER sz;
    sz.LowPart = info.nFileSizeLow;
    sz.HighPart = (LONG)info.nFileSizeHigh;
    if (sz.QuadPart < 0 || sz.QuadPart > 64 * 1024 * 1024) {
        CloseHandle(h);
        return 0;
    }
    size_t alloc_sz = sz.QuadPart > 0 ? (size_t)sz.QuadPart : 1;
    unsigned char *buf = (unsigned char *)malloc(alloc_sz);
    if (!buf) { CloseHandle(h); return 0; }
    size_t total = 0;
    int ok = 1;
    while (total < (size_t)sz.QuadPart) {
        DWORD to_read = (DWORD)min((size_t)(sz.QuadPart - total), (size_t)65536);
        DWORD got = 0;
        if (!ReadFile(h, buf + total, to_read, &got, NULL) || got == 0) { ok = 0; break; }
        total += got;
    }
    CloseHandle(h);
    if (!ok) { free(buf); return 0; }
    *out_buf = buf;
    *out_size = total;
    *out_vol = info.dwVolumeSerialNumber;
    *out_hi = info.nFileIndexHigh;
    *out_lo = info.nFileIndexLow;
    cloud_hash_bytes(buf, total, out_hash);
    return 1;
}

static int cloud_verify_file_matches_slot(const wchar_t *path, const CloudLogSlot *slot,
    unsigned char **out_buf, ULONGLONG *out_size) {
    unsigned char *buf = NULL;
    ULONGLONG sz = 0;
    DWORD vol = 0, hi = 0, lo = 0;
    char hash[17];
    if (!cloud_read_file_all_and_info(path, &buf, &sz, &vol, &hi, &lo, hash)) return 0;
    int same = (vol == slot->vol && hi == slot->idx_hi && lo == slot->idx_lo &&
                sz == slot->size && !strcmp(hash, slot->hash));
    if (!same) {
        free(buf);
        return 0;
    }
    if (out_buf) *out_buf = buf;
    else free(buf);
    if (out_size) *out_size = sz;
    return 1;
}

static int cloud_slot_update_from_disk(CloudLogSlot *slot, const char *month, const char *filename,
    const wchar_t *path, const unsigned char *fallback_bytes, size_t fallback_len,
    const BY_HANDLE_FILE_INFORMATION *stage_info) {
    unsigned char *buf = NULL;
    ULONGLONG sz = 0;
    DWORD vol = 0, hi = 0, lo = 0;
    char hash[17];
    int got_disk = cloud_read_file_all_and_info(path, &buf, &sz, &vol, &hi, &lo, hash);
    if (buf) free(buf);
    strncpy(slot->month, month, sizeof(slot->month) - 1);
    slot->month[sizeof(slot->month) - 1] = '\0';
    strncpy(slot->file, filename, sizeof(slot->file) - 1);
    slot->file[sizeof(slot->file) - 1] = '\0';
    if (got_disk) {
        slot->size = sz;
        slot->vol = vol;
        slot->idx_hi = hi;
        slot->idx_lo = lo;
        strcpy(slot->hash, hash);
    } else {
        slot->size = fallback_len;
        if (stage_info) {
            slot->vol = stage_info->dwVolumeSerialNumber;
            slot->idx_hi = stage_info->nFileIndexHigh;
            slot->idx_lo = stage_info->nFileIndexLow;
        } else {
            slot->vol = 0;
            slot->idx_hi = 0;
            slot->idx_lo = 0;
        }
        cloud_hash_bytes(fallback_bytes, fallback_len, slot->hash);
    }
    slot->has_written = 1;
    return 1;
}

static int cloud_get_missing_monthly_gap(const wchar_t *directory, wchar_t out_file[160]) {
    if (out_file) out_file[0] = L'\0';
    if (g_data_location_mode != DATA_LOC_ONEDRIVE || _wcsicmp(directory, g_data_dir) != 0) return 0;
    cloud_lock();
    if (!cloud_ensure_state_locked() || !g_cloud_state.gap_file[0]) {
        cloud_unlock();
        return 0;
    }
    time_t now = stats_current_time();
    struct tm lt;
    char cur_month[8] = {0};
    if (stats_localtime(now, &lt)) {
        sprintf(cur_month, "%04d-%02d", lt.tm_year + 1900, lt.tm_mon + 1);
    }
    wchar_t wgap[160], gap_path[MAX_PATH];
    size_t glen = strlen(g_cloud_state.gap_file);
    for (size_t i = 0; i < glen; ++i) wgap[i] = (wchar_t)g_cloud_state.gap_file[i];
    wgap[glen] = L'\0';
    DWORD attr = INVALID_FILE_ATTRIBUTES;
    if (swprintf(gap_path, MAX_PATH, L"%ls\\%ls", directory, wgap) >= 0) {
        attr = GetFileAttributesW(gap_path);
    }
    int healed = (attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY));
    int old_month = (cur_month[0] && strcmp(g_cloud_state.gap_month, cur_month) != 0);
    if (healed || old_month) {
        g_cloud_state.gap_month[0] = '\0';
        g_cloud_state.gap_file[0] = '\0';
        cloud_save_device_state_locked();
        cloud_unlock();
        return 0;
    }
    if (out_file) wcscpy(out_file, wgap);
    cloud_unlock();
    return 1;
}

static int cloud_has_missing_monthly_gap(const wchar_t *directory) {
    return cloud_get_missing_monthly_gap(directory, NULL);
}

static void cloud_clear_missing_monthly_gap(void) {
    cloud_lock();
    if (cloud_ensure_state_locked()) {
        g_cloud_state.gap_month[0] = '\0';
        g_cloud_state.gap_file[0] = '\0';
        cloud_save_device_state_locked();
    }
    cloud_unlock();
}

static void cloud_make_filename(int adjustment, const char *month, const char *device_id,
    const char *nonce, char out[160]) {
    if (nonce && nonce[0])
        snprintf(out, 160, "pomodoro_log_%s_%s_%s_%s.csv", adjustment ? "adjust" : "device", month, device_id, nonce);
    else
        snprintf(out, 160, "pomodoro_log_%s_%s_%s.csv", adjustment ? "adjust" : "device", month, device_id);
}

static int cloud_create_new_log_locked(int adjustment, const char *month, const char *line,
    int force_nonce, CloudLogSlot *slot, wchar_t out_path[MAX_PATH], DWORD *out_err) {
    if (out_err) *out_err = 0;
#ifdef POMODORO_TEST_IO
    if (test_fail_stats_commit) return 0;
#endif
    char nonce[9] = {0}, filename[160];
    if (force_nonce && !cloud_new_hex(nonce, 8)) return 0;
    cloud_make_filename(adjustment, month, g_cloud_state.device_id, nonce, filename);
    wchar_t wname[160];
    for (int i = 0; filename[i]; ++i) wname[i] = (wchar_t)filename[i];
    wname[strlen(filename)] = L'\0';
    if (swprintf(out_path, MAX_PATH, L"%ls\\%ls", g_data_dir, wname) < 0) return 0;
    if (!force_nonce && GetFileAttributesW(out_path) != INVALID_FILE_ATTRIBUTES) {
        if (out_err) *out_err = ERROR_ALREADY_EXISTS;
        return 0;
    }
    wchar_t stage[MAX_PATH];
    if (!GetTempFileNameW(g_data_dir, L"pml", 0, stage)) return 0;
    size_t line_len = strlen(line);
    HANDLE h = CreateFileW(stage, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_FLAG_WRITE_THROUGH, NULL);
    if (h == INVALID_HANDLE_VALUE) { DeleteFileW(stage); return 0; }
    DWORD written = 0;
    BY_HANDLE_FILE_INFORMATION stage_info;
    int has_stage_info = 0;
    int ok = WriteFile(h, line, (DWORD)line_len, &written, NULL) && written == (DWORD)line_len && FlushFileBuffers(h);
    if (ok) has_stage_info = (GetFileInformationByHandle(h, &stage_info) != 0);
    CloseHandle(h);
    if (ok) {
        if (!MoveFileExW(stage, out_path, MOVEFILE_WRITE_THROUGH)) {
            if (out_err) *out_err = GetLastError();
            ok = 0;
        }
    }
    if (!ok) {
        DeleteFileW(stage);
        return 0;
    }
    cloud_slot_update_from_disk(slot, month, filename, out_path, (const unsigned char *)line, line_len, has_stage_info ? &stage_info : NULL);
    cloud_save_device_state_locked();
    return 1;
}

static void cloud_note_written(const wchar_t *path, const char *line, int adjustment);

static int stats_append_record(int adjustment, const char *line) {
    if (g_data_location_mode != DATA_LOC_ONEDRIVE) {
        const wchar_t *target = adjustment ? g_adjustments_path : g_log_path;
        int ok = stats_append_line(target, line);
        if (ok) cloud_note_written(target, line, adjustment);
        return ok;
    }

    char month[8];
    if (!cloud_extract_month(line, month)) return 0;

    cloud_lock();
    if (!cloud_ensure_state_locked()) {
        cloud_unlock();
        return 0;
    }
    CloudLogSlot *slot = adjustment ? &g_cloud_state.adjustment : &g_cloud_state.completion;
    wchar_t target[MAX_PATH] = {0};
    int committed = 0;

    if (slot->has_written && !strcmp(slot->month, month) && slot->file[0]) {
        wchar_t wfile[160];
        size_t flen = strlen(slot->file);
        for (size_t i = 0; i < flen; ++i) wfile[i] = (wchar_t)slot->file[i];
        wfile[flen] = L'\0';
        if (swprintf(target, MAX_PATH, L"%ls\\%ls", g_data_dir, wfile) >= 0) {
            DWORD target_attr = GetFileAttributesW(target);
            int target_missing = (target_attr == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND);
            unsigned char *existing = NULL;
            ULONGLONG existing_sz = 0;
            if (!target_missing && cloud_verify_file_matches_slot(target, slot, &existing, &existing_sz)) {
#ifdef POMODORO_TEST_IO
                if (test_fail_stats_commit) {
                    free(existing);
                    cloud_unlock();
                    return 0;
                }
#endif
                size_t line_len = strlen(line);
                wchar_t stage[MAX_PATH];
                if (GetTempFileNameW(g_data_dir, L"pms", 0, stage)) {
                    HANDLE h = CreateFileW(stage, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_FLAG_WRITE_THROUGH, NULL);
                    DWORD w1 = 0, w2 = 0;
                    BY_HANDLE_FILE_INFORMATION stage_info;
                    int has_stage_info = 0;
                    int write_ok = (h != INVALID_HANDLE_VALUE) &&
                        (existing_sz == 0 || (WriteFile(h, existing, (DWORD)existing_sz, &w1, NULL) && w1 == (DWORD)existing_sz)) &&
                        WriteFile(h, line, (DWORD)line_len, &w2, NULL) && w2 == (DWORD)line_len &&
                        FlushFileBuffers(h);
                    if (write_ok) has_stage_info = (GetFileInformationByHandle(h, &stage_info) != 0);
                    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
                    if (write_ok) {
                        /* Re-verify target right before atomic replacement. */
                        if (cloud_verify_file_matches_slot(target, slot, NULL, NULL)) {
                            if (replace_with_retry(stage, target)) {
                                unsigned char *combined = (unsigned char *)malloc((size_t)existing_sz + line_len);
                                if (combined) {
                                    if (existing_sz) memcpy(combined, existing, (size_t)existing_sz);
                                    memcpy(combined + existing_sz, line, line_len);
                                    cloud_slot_update_from_disk(slot, month, slot->file, target, combined, (size_t)existing_sz + line_len, has_stage_info ? &stage_info : NULL);
                                    free(combined);
                                } else {
                                    cloud_slot_update_from_disk(slot, month, slot->file, target, (const unsigned char *)line, line_len, has_stage_info ? &stage_info : NULL);
                                }
                                cloud_save_device_state_locked();
                                committed = 1;
                            } else {
                                DeleteFileW(stage);
                                /* Uncertain write check: did the replacement actually land? */
                                unsigned char *check_buf = NULL;
                                ULONGLONG check_sz = 0;
                                DWORD cvol = 0, chi = 0, clo = 0;
                                char chash[17];
                                if (cloud_read_file_all_and_info(target, &check_buf, &check_sz, &cvol, &chi, &clo, chash)) {
                                    if (check_sz == existing_sz + line_len &&
                                        (existing_sz == 0 || !memcmp(check_buf, existing, (size_t)existing_sz)) &&
                                        !memcmp(check_buf + existing_sz, line, line_len)) {
                                        cloud_slot_update_from_disk(slot, month, slot->file, target, check_buf, (size_t)check_sz, NULL);
                                        cloud_save_device_state_locked();
                                        committed = 1;
                                    }
                                    free(check_buf);
                                }
                            }
                        } else {
                            DeleteFileW(stage);
                        }
                    } else {
                        DeleteFileW(stage);
                    }
                }
                free(existing);
            } else if (target_missing) {
                strncpy(g_cloud_state.gap_month, slot->month, sizeof(g_cloud_state.gap_month) - 1);
                g_cloud_state.gap_month[sizeof(g_cloud_state.gap_month) - 1] = '\0';
                strncpy(g_cloud_state.gap_file, slot->file, sizeof(g_cloud_state.gap_file) - 1);
                g_cloud_state.gap_file[sizeof(g_cloud_state.gap_file) - 1] = '\0';
            }
        }
        /* Anomaly fallback: missing, locked, mismatched, or raced monthly file -> create new independent log. */
        if (!committed) {
            committed = cloud_create_new_log_locked(adjustment, month, line, 1, slot, target, NULL);
        }
    } else {
        DWORD err = 0;
        committed = cloud_create_new_log_locked(adjustment, month, line, 0, slot, target, &err);
        if (!committed && (err == ERROR_ALREADY_EXISTS || err == ERROR_FILE_EXISTS)) {
            committed = cloud_create_new_log_locked(adjustment, month, line, 1, slot, target, NULL);
        }
    }

    cloud_unlock();
    if (committed) cloud_note_written(target, line, adjustment);
    return committed;
}

/* A failed credit is stored under a unique name with its original destination.
   Replaying the same file after a crash cannot append the same credit twice. */
typedef struct {
    wchar_t directory[MAX_PATH];
    char line[128];
} PendingCredit;

static int pending_directory(wchar_t *dir) {
#ifdef POMODORO_TEST_IO
    if (test_pending_dir_unwritable || !test_cloud_root[0]) return 0;
    return swprintf(dir, MAX_PATH, L"%ls\\Pending", test_cloud_root) > 0;
#else
    wchar_t portable[MAX_PATH];
    get_module_directory(portable, MAX_PATH);
    return swprintf(dir, MAX_PATH, L"%ls\\PomodoroPending", portable) > 0;
#endif
}

static int queue_cloud_credit(const char *line) {
#ifdef POMODORO_TEST_IO
    if (test_pending_dir_unwritable) return 0;
#endif
    wchar_t dir[MAX_PATH], file[MAX_PATH], id[40];
    if (!pending_directory(dir) || !cloud_new_id(id) ||
        swprintf(file, MAX_PATH, L"%ls\\%ls.pending", dir, id) < 0) return 0;
    ensure_directory_exists(dir);
    PendingCredit record = {0};
    wcscpy(record.directory, g_data_dir);
    if (strlen(line) >= sizeof(record.line)) return 0;
    strcpy(record.line, line);
    HANDLE h = CreateFileW(file, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_FLAG_WRITE_THROUGH, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    DWORD written = 0;
    int ok = WriteFile(h, &record, sizeof(record), &written, NULL) && written == sizeof(record) && FlushFileBuffers(h);
    CloseHandle(h);
    if (!ok) DeleteFileW(file);
    return ok;
}

static int publish_credit_to_dir(const wchar_t *data_dir, const wchar_t *path, const char *line) {
    size_t length = strlen(line);
    if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES) {
        char bytes[128];
        FILE *existing = _wfopen(path, L"rb");
        if (!existing) return 0;
        int same = fread(bytes, 1, sizeof(bytes), existing) == length && !ferror(existing) && !memcmp(bytes, line, length);
        fclose(existing);
        return same;
    }
    wchar_t stage[MAX_PATH];
    if (!GetTempFileNameW(data_dir, L"pml", 0, stage)) return 0;
    FILE *f = _wfopen(stage, L"wb");
    int ok = f && fwrite(line, 1, length, f) == length && !fflush(f) && !_commit(_fileno(f));
    if (f && fclose(f)) ok = 0;
    if (ok) ok = MoveFileExW(stage, path, MOVEFILE_WRITE_THROUGH) != 0;
    if (!ok) DeleteFileW(stage);
    return ok;
}

static int flush_cloud_credits_for_dir(const wchar_t *data_dir, int mode) {
    wchar_t dir[MAX_PATH], pattern[MAX_PATH], file[MAX_PATH], target[MAX_PATH];
    if (mode != DATA_LOC_ONEDRIVE) return 1;
    if (!pending_directory(dir) || swprintf(pattern, MAX_PATH, L"%ls\\*.pending", dir) < 0) return 0;
    WIN32_FIND_DATAW item;
    HANDLE find = FindFirstFileW(pattern, &item);
    if (find == INVALID_HANDLE_VALUE) {
        DWORD err = GetLastError();
        return err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND;
    }
    int ok = 1;
    do {
        if ((item.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || wcslen(item.cFileName) != 46) continue;
        if (swprintf(file, MAX_PATH, L"%ls\\%ls", dir, item.cFileName) < 0 ||
            swprintf(target, MAX_PATH, L"%ls\\pomodoro_log_retry_%.38ls.csv", data_dir, item.cFileName) < 0) {
            ok = 0; continue;
        }
        PendingCredit record;
        FILE *f = _wfopen(file, L"rb");
        if (!f) { ok = 0; continue; }
        int valid = fread(&record, 1, sizeof(record), f) == sizeof(record) && !record.directory[MAX_PATH - 1] &&
            record.line[0] && !record.line[sizeof(record.line) - 1];
        fclose(f);
        if (!valid) { ok = 0; continue; }
        if (_wcsicmp(record.directory, data_dir)) continue;
        if (!publish_credit_to_dir(data_dir, target, record.line) || !DeleteFileW(file)) ok = 0;
    } while (FindNextFileW(find, &item));
    if (GetLastError() != ERROR_NO_MORE_FILES) ok = 0;
    FindClose(find);
    return ok;
}

static int flush_cloud_credits(void) {
    return flush_cloud_credits_for_dir(g_data_dir, g_data_location_mode);
}

#endif
