/* Actual window message dispatch, native online displays, owned isolated desktop. */
static void click_check_teardown(void) {
    CHECK(!fs_active && !fs_count && !fs_windows,"last-screen exit fully clears overlay selection");
    CHECK(!fs_foreground_hook && !fs_show_hook && !fs_hidden_count && !fs_hud_visible,"last-screen exit clears guards hidden windows and mouse HUD");
}
static void check_direct_transitions(void) {
    TimerSettings original=settings;
    int stub=test_notify_stub, silent=test_silent_sound;
    test_notify_stub=test_silent_sound=1;
    settings.no_idle=1;
    settings.reminder_mode=settings.enable_pomodoro_count=settings.enable_micro_break=0;
    settings.enable_clock_sound=1;
    settings.default_pomodoro_is_long=settings.default_break_is_long=0;
    timer_test_reset();
    start_timer(g_main_hwnd,45,TIMER_SHORT_POMODORO);
    fs_show_all();
    if (fs_count) {
        for (int i=0;i<6;i++) {
            TimerMode before=current_timer_mode;
            TimerMode target=before==TIMER_SHORT_POMODORO ? TIMER_SHORT_BREAK : TIMER_SHORT_POMODORO;
            unsigned stage=timer_stage_generation;
            int calls=test_notify_calls, starts=test_clock_restarts;
            direct_ready_frames=direct_frames=0;
            direct_observe=1;
            if (i==2) choose_menu(ID_MENU_COMPLETE_EARLY);
            else if (i==4) SendMessageW(g_main_hwnd,WM_USER+1,1,WM_LBUTTONUP);
            else SendMessageW(fs_windows[0],WM_RBUTTONUP,0,0);
            direct_observe=0;
            printf("DIRECT: step=%d screens=%zu ready=%d paints=%d tray=%d restarts=%d\n",i,fs_count,
                direct_ready_frames,direct_frames,test_notify_calls-calls,test_clock_restarts-starts);
            CHECK(is_running && current_timer_mode==target && !wcscmp(fs_view.status,timer_mode_name(target)),
                  "every click immediately shows the running destination");
            CHECK(!direct_ready_frames && direct_frames==(int)fs_count,"one destination paint per display with no ready frame");
            CHECK(timer_stage_generation==stage+1 && test_notify_calls==calls+1,"one stage transition and tray publish");
            CHECK(test_clock_restarts==starts && timer_clock_id && g_clock_loop_playing,"running clock stays active");
            CHECK(i==2 ? !snapshot_valid : snapshot_valid && timer_snapshot.mode==before,"undo records only the running source unless settled");
        }
        settings.enable_micro_break=1;
        settings.micro_break_interval_minutes=15;
        start_timer(g_main_hwnd,45,TIMER_SHORT_POMODORO);
        timer_advance_seconds(g_main_hwnd,900);
        timer_primary_action(g_main_hwnd);
        fs_refresh();
        direct_ready_frames=direct_frames=0;
        direct_observe=1;
        SendMessageW(fs_windows[0],WM_RBUTTONUP,0,0);
        direct_observe=0;
        CHECK(!direct_ready_frames && direct_frames==(int)fs_count && remaining_seconds==1800 &&
              current_timer_mode==TIMER_SHORT_POMODORO && is_running,"micro returns directly to frozen focus");
    } else CHECK(0,"direct transition requires a native fullscreen");
    fs_exit();timer_test_reset();
    test_notify_stub=stub;test_silent_sound=silent;settings=original;
}

static void test_fullscreen_clicks(void) {
    check_direct_transitions();
    TimerSettings saved=settings;
    FullscreenMonitors online;
    wchar_t hint[192];
    int i, action, today;
    settings.enable_clock_sound=settings.enable_completion_sound=settings.reminder_mode=settings.enable_pomodoro_count=0;
    timer_test_reset();start_timer(g_main_hwnd,40,TIMER_SHORT_POMODORO);choose_menu(ID_MENU_PAUSE_RESUME);
    int seconds=remaining_seconds;unsigned generation=timer_stage_generation;today=get_today_count_from_storage();
    CHECK(fs_get_monitors(&online) && online.count>0,"native display inventory exists");
    fs_show_all();size_t initial=fs_count;
    HWND clicked=fs_windows[initial-1];wchar_t removed_identity[128];
    wcscpy(removed_identity,((FullscreenMonitor *)GetWindowLongPtrW(clicked,GWLP_USERDATA))->identity);
    HWND kept=initial>1 ? fs_windows[0] : NULL;
    fs_mouse_hint(hint,192);
    CHECK(wcsstr(hint,L"左键：退出此屏") && wcsstr(hint,L"中键 / Esc：退出全部") && wcsstr(hint,L"右键：开始") && wcsstr(hint,L"中键点击托盘：全部全屏"),"ordinary mouse hint matches actual single-screen and all-screen actions");
    SendMessageW(clicked,WM_LBUTTONDOWN,0,0);
    CHECK(!IsWindow(clicked) && fs_window_index(removed_identity)<0,"left click removes only the clicked device");
    if(initial>1) CHECK(fs_active && fs_count==initial-1 && IsWindow(kept),"left click leaves other overlay windows intact");
    else click_check_teardown();
    SendMessageW(g_main_hwnd,WM_USER+1,0,WM_MBUTTONUP);
    CHECK(fs_count==online.count,"tray middle click still adds all online screens");
    SendMessageW(fs_windows[0],WM_MBUTTONDOWN,0,0);click_check_teardown();
    fs_show_all();SendMessageW(fs_windows[0],WM_KEYDOWN,VK_ESCAPE,0);click_check_teardown();
    /* An owned hidden window proves the existing restoration path is exercised. */
    WNDCLASSW fixture={0};fixture.hInstance=GetModuleHandleW(NULL);fixture.lpfnWndProc=DefWindowProcW;fixture.lpszClassName=L"DFTaskbar:ClickFixture";RegisterClassW(&fixture);
    RECT area=online.items[0].info.rcMonitor;HANDLE prior=fs_enter_dpi();
    HWND hidden=CreateWindowExW(WS_EX_TOOLWINDOW,fixture.lpszClassName,L"owned taskbar fixture",WS_POPUP,area.left+4,area.top+4,40,40,NULL,NULL,fixture.hInstance,NULL);fs_leave_dpi(prior);
    ShowWindow(hidden,SW_SHOWNOACTIVATE);ShowWindow(hidden,SW_SHOWNOACTIVATE);
    fs_begin();fs_add_screen(&online.items[0]);pump(40);
    SendMessageW(fs_windows[0],WM_LBUTTONDOWN,0,0);pump(40);click_check_teardown();
    CHECK(IsWindowVisible(hidden),"closing last screen restores genuinely protected taskbar fixture");DestroyWindow(hidden);
    CHECK(is_paused && !is_running && current_timer_mode==TIMER_SHORT_POMODORO && remaining_seconds==seconds && timer_stage_generation==generation && get_today_count_from_storage()==today,"ordinary screen close does not alter timer phase progress or statistics");
    for(i=0;i<2;++i) {
        FullscreenColorDraft color={0};FullscreenSignatureDraft signature={0};
        color.index=0;color.color=settings.fullscreen_colors[0];color.scale=100;wcscpy(color.font,L"Segoe UI");
        signature.color=settings.fullscreen_colors[5];signature.scale=100;wcscpy(signature.font,L"KaiTi");
        HWND editor=CreateDialogParamW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(i ? IDD_FULLSCREEN_SIGNATURE : IDD_FULLSCREEN_COLORS),g_main_hwnd,
            i ? FullscreenSignatureDlgProc : FullscreenColorsDlgProc,(LPARAM)(i ? (void *)&signature : (void *)&color));
        CHECK(editor!=NULL,"native preview editor created");ShowWindow(editor,SW_SHOW);
        for(action=0;action<3;++action) {
            fs_begin();fs_add_screen(&online.items[0]);
            FullscreenView view;fs_read_timer_view(&view);fs_start_preview(editor,i ? IDC_FS_SIGNATURE : IDC_FS_EDIT_FIRST,&view);
            CHECK(fs_preview_active && fs_count==online.count && !IsWindowVisible(editor),"preview initially covers every online screen");
            fs_mouse_hint(hint,192);CHECK(!wcscmp(hint,L"左键 / 中键 / Esc：返回编辑"),"preview hint states left middle and Esc all return to editor");
            if(action==2) SendMessageW(fs_windows[fs_count-1],WM_KEYDOWN,VK_ESCAPE,0);
            else SendMessageW(fs_windows[fs_count-1],action ? WM_MBUTTONDOWN : WM_LBUTTONDOWN,0,0);
            pump(350);
            CHECK(!fs_preview_active && fs_count==1 && fs_window_index(online.items[0].identity)>=0,"each preview exit action ends all preview and restores original device");
            CHECK(IsWindowVisible(editor) && GetFocus()==GetDlgItem(editor,i ? IDC_FS_SIGNATURE : IDC_FS_EDIT_FIRST) && surface_overlay_above(editor)==0,"preview exit restores visible editor input focus above fullscreen");
            CHECK(remaining_seconds==seconds && is_paused && timer_stage_generation==generation,"preview clicks leave timer session unchanged");
            fs_exit();
        }
        FullscreenView view;fs_read_timer_view(&view);fs_start_preview(editor,i ? IDC_FS_SIGNATURE : IDC_FS_EDIT_FIRST,&view);
        SendMessageW(fs_windows[0],WM_LBUTTONDOWN,0,0);
        CHECK(!fs_preview_active && IsWindowVisible(editor),"preview left click without prior fullscreen returns editor immediately");click_check_teardown();
        DestroyWindow(editor);
    }
    timer_test_reset();settings=saved;save_settings();
    printf("FULLSCREEN_CLICK_TEST: %s (%d failures), %zu native displays\n",failures ? "FAIL" : "PASS",failures,online.count);
}
