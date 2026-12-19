// Install screen: winget repositories from the SD card (files "winget*.txt"), one program per line
// LVGL version: 8.3.11

#include "ui.h"

lv_obj_t * ui_Screen12 = NULL;
lv_obj_t * ui_background12 = NULL;
lv_obj_t * ui_Roller8 = NULL;
lv_obj_t * ui_programlist = NULL;
lv_obj_t * ui_returnbutton12 = NULL;
lv_obj_t * ui_checkallbutton = NULL;
lv_obj_t * ui_uncheckallbutton = NULL;
lv_obj_t * ui_programcountlabel = NULL;
lv_obj_t * ui_installbutton = NULL;
lv_obj_t * ui_installbuttonicon = NULL;
lv_obj_t * ui_adminpopup = NULL;
lv_obj_t * ui_Roller9 = NULL;
lv_obj_t * ui_adminpinlabel = NULL;
lv_obj_t * ui_admindigitbutton[10] = {NULL};
lv_obj_t * ui_adminbackspacebutton = NULL;
lv_obj_t * ui_admincancelbutton = NULL;
lv_obj_t * ui_adminconfirmbutton = NULL;
lv_obj_t * ui_adminusercheckbox = NULL;
lv_obj_t * ui_adminusericon = NULL;
lv_obj_t * ui_adminlockicon = NULL;

// event funtions
void ui_event_returnbutton12(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_Screen1, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 300, 0, &ui_Screen1_screen_init);
    }
}

void ui_event_admincancelbutton(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        lv_obj_add_flag(ui_adminpopup, LV_OBJ_FLAG_HIDDEN);
    }
}

// build funtions

static void ui_screen12_style_box(lv_obj_t * obj)
{
    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(obj, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
}

// transparent symbol button, a red frame appears while pressed
static lv_obj_t * ui_screen12_icon_button(const lv_img_dsc_t * icon, lv_coord_t x, lv_coord_t y)
{
    lv_obj_t * btn = lv_btn_create(ui_Screen12);
    lv_obj_set_width(btn, 50);
    lv_obj_set_height(btn, 46);
    lv_obj_set_x(btn, x);
    lv_obj_set_y(btn, y);
    lv_obj_set_align(btn, LV_ALIGN_CENTER);
    lv_obj_clear_flag(btn, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_SCROLL_ON_FOCUS);      /// Flags
    lv_obj_set_style_radius(btn, 4, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(btn, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(btn, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(btn, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(btn, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(btn, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_border_opa(btn, 255, LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_border_width(btn, 2, LV_PART_MAIN | LV_STATE_PRESSED);

    lv_obj_t * img = lv_img_create(btn);
    lv_img_set_src(img, icon);
    lv_obj_set_align(img, LV_ALIGN_CENTER);
    lv_obj_clear_flag(img, LV_OBJ_FLAG_CLICKABLE);

    return btn;
}

lv_obj_t * ui_programlist_add(const char * text)
{
    lv_obj_t * cb = lv_checkbox_create(ui_programlist);
    lv_checkbox_set_text(cb, text);
    lv_obj_set_width(cb, lv_pct(100));
    lv_obj_set_height(cb, LV_SIZE_CONTENT);
    lv_obj_add_state(cb, LV_STATE_CHECKED);          // all programs start ticked
    lv_obj_set_style_text_color(cb, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(cb, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(cb, &ui_font_pixel22, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_column(cb, 8, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_set_style_radius(cb, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(cb, lv_color_hex(0x000000), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(cb, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(cb, lv_color_hex(0xFF1010), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(cb, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(cb, 2, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(cb, lv_color_hex(0xFF1010), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(cb, 255, LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_border_color(cb, lv_color_hex(0xFF1010), LV_PART_INDICATOR | LV_STATE_CHECKED);

    return cb;
}

void ui_Screen12_screen_init(void)
{
    ui_Screen12 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen12, LV_OBJ_FLAG_SCROLLABLE);      /// Flags

    ui_background12 = lv_img_create(ui_Screen12);
    lv_img_set_src(ui_background12, &ui_img_background_png);
    lv_obj_set_width(ui_background12, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_height(ui_background12, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_background12, -1);
    lv_obj_set_y(ui_background12, 0);
    lv_obj_set_align(ui_background12, LV_ALIGN_CENTER);
    lv_obj_add_flag(ui_background12, LV_OBJ_FLAG_ADV_HITTEST);     /// Flags
    lv_obj_clear_flag(ui_background12, LV_OBJ_FLAG_SCROLLABLE);      /// Flags

    // repositories (winget*.txt on the SD card)
    ui_Roller8 = lv_roller_create(ui_Screen12);
    lv_roller_set_options(ui_Roller8, "-empty-", LV_ROLLER_MODE_NORMAL);
    lv_obj_set_width(ui_Roller8, 140);
    lv_obj_set_height(ui_Roller8, 222);
    lv_obj_set_x(ui_Roller8, -152);
    lv_obj_set_y(ui_Roller8, -27);
    lv_obj_set_align(ui_Roller8, LV_ALIGN_CENTER);
    lv_obj_set_style_text_color(ui_Roller8, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_Roller8, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_Roller8, &ui_font_pixel22, LV_PART_MAIN | LV_STATE_DEFAULT);
    ui_screen12_style_box(ui_Roller8);
    lv_obj_set_style_bg_color(ui_Roller8, lv_color_hex(0xFF1010), LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_Roller8, 255, LV_PART_SELECTED | LV_STATE_DEFAULT);

    // programs of the selected repository, one checkbox per line of the file
    ui_programlist = lv_obj_create(ui_Screen12);
    lv_obj_set_width(ui_programlist, 296);
    lv_obj_set_height(ui_programlist, 222);
    lv_obj_set_x(ui_programlist, 72);
    lv_obj_set_y(ui_programlist, -27);
    lv_obj_set_align(ui_programlist, LV_ALIGN_CENTER);
    lv_obj_set_flex_flow(ui_programlist, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(ui_programlist, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_scroll_dir(ui_programlist, LV_DIR_VER);
    ui_screen12_style_box(ui_programlist);
    lv_obj_set_style_pad_all(ui_programlist, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_row(ui_programlist, 8, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_programlist, lv_color_hex(0xFF1010), LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_programlist, 255, LV_PART_SCROLLBAR | LV_STATE_DEFAULT);

    ui_returnbutton12 = lv_imgbtn_create(ui_Screen12);
    lv_imgbtn_set_src(ui_returnbutton12, LV_IMGBTN_STATE_RELEASED, NULL, &ui_img_backbutton_png, NULL);
    lv_obj_set_width(ui_returnbutton12, 50);
    lv_obj_set_height(ui_returnbutton12, 35);
    lv_obj_set_x(ui_returnbutton12, -202);
    lv_obj_set_y(ui_returnbutton12, 125);
    lv_obj_set_align(ui_returnbutton12, LV_ALIGN_CENTER);

    ui_checkallbutton = ui_screen12_icon_button(&ui_img_check_all_m_png, -124, 119);
    ui_uncheckallbutton = ui_screen12_icon_button(&ui_img_uncheck_all_m_png, -64, 119);

    // "selected / total"
    ui_programcountlabel = lv_label_create(ui_Screen12);
    lv_obj_set_width(ui_programcountlabel, 110);
    lv_obj_set_height(ui_programcountlabel, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_programcountlabel, 36);
    lv_obj_set_y(ui_programcountlabel, 119);
    lv_obj_set_align(ui_programcountlabel, LV_ALIGN_CENTER);
    lv_label_set_text(ui_programcountlabel, "");
    lv_obj_set_style_text_color(ui_programcountlabel, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_programcountlabel, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_programcountlabel, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_programcountlabel, &ui_font_pixel30, LV_PART_MAIN | LV_STATE_DEFAULT);

    ui_installbutton = lv_btn_create(ui_Screen12);
    lv_obj_set_width(ui_installbutton, 100);
    lv_obj_set_height(ui_installbutton, 45);
    lv_obj_set_x(ui_installbutton, 158);
    lv_obj_set_y(ui_installbutton, 118);
    lv_obj_set_align(ui_installbutton, LV_ALIGN_CENTER);
    lv_obj_add_flag(ui_installbutton, LV_OBJ_FLAG_SCROLL_ON_FOCUS);     /// Flags
    lv_obj_clear_flag(ui_installbutton, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    ui_screen12_style_box(ui_installbutton);
    lv_obj_set_style_bg_color(ui_installbutton, lv_color_hex(0x500000), LV_PART_MAIN | LV_STATE_PRESSED);

    ui_installbuttonicon = lv_img_create(ui_installbutton);
    lv_img_set_src(ui_installbuttonicon, &ui_img_install_m_png);
    lv_obj_set_align(ui_installbuttonicon, LV_ALIGN_CENTER);
    lv_obj_clear_flag(ui_installbuttonicon, LV_OBJ_FLAG_CLICKABLE);

    // ---- popup: account for the UAC prompt (same layout as the login data screen) ----
    ui_adminpopup = lv_obj_create(ui_Screen12);
    lv_obj_remove_style_all(ui_adminpopup);
    lv_obj_set_width(ui_adminpopup, 480);
    lv_obj_set_height(ui_adminpopup, 320);
    lv_obj_set_align(ui_adminpopup, LV_ALIGN_CENTER);
    lv_obj_clear_flag(ui_adminpopup, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    lv_obj_add_flag(ui_adminpopup, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t * popupbg = lv_img_create(ui_adminpopup);
    lv_img_set_src(popupbg, &ui_img_background_png);
    lv_obj_set_x(popupbg, -1);
    lv_obj_set_align(popupbg, LV_ALIGN_CENTER);
    lv_obj_add_flag(popupbg, LV_OBJ_FLAG_CLICKABLE);    // swallow touches meant for the screen below

    ui_Roller9 = lv_roller_create(ui_adminpopup);
    lv_roller_set_options(ui_Roller9, "Current user", LV_ROLLER_MODE_NORMAL);
    lv_obj_set_width(ui_Roller9, 210);
    lv_obj_set_height(ui_Roller9, 225);
    lv_obj_set_x(ui_Roller9, -98);
    lv_obj_set_y(ui_Roller9, -23);
    lv_obj_set_align(ui_Roller9, LV_ALIGN_CENTER);
    lv_obj_set_style_text_color(ui_Roller9, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_Roller9, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_Roller9, &ui_font_pixel30, LV_PART_MAIN | LV_STATE_DEFAULT);
    ui_screen12_style_box(ui_Roller9);
    lv_obj_set_style_bg_color(ui_Roller9, lv_color_hex(0xFF1010), LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_Roller9, 255, LV_PART_SELECTED | LV_STATE_DEFAULT);

    lv_obj_t * pinpanel = lv_obj_create(ui_adminpopup);
    lv_obj_set_width(pinpanel, 155);
    lv_obj_set_height(pinpanel, 40);
    lv_obj_set_x(pinpanel, 127);
    lv_obj_set_y(pinpanel, -114);
    lv_obj_set_align(pinpanel, LV_ALIGN_CENTER);
    lv_obj_clear_flag(pinpanel, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    ui_screen12_style_box(pinpanel);

    ui_adminpinlabel = lv_label_create(pinpanel);
    lv_obj_set_align(ui_adminpinlabel, LV_ALIGN_CENTER);
    lv_label_set_text(ui_adminpinlabel, "");
    lv_obj_set_style_text_color(ui_adminpinlabel, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_adminpinlabel, &ui_font_pixel40, LV_PART_MAIN | LV_STATE_DEFAULT);

    static const lv_img_dsc_t * const digit_imgs[10] = {
        &ui_img_zero_png, &ui_img_one_png, &ui_img_two_png, &ui_img_three_png, &ui_img_four_png,
        &ui_img_five_png, &ui_img_six_png, &ui_img_seven_png, &ui_img_eight_png, &ui_img_nine_png
    };
    for(int digit = 0; digit < 10; digit++) {
        int x = 127, y = 111;                      // 0 sits below 8
        if(digit > 0) {
            x = 75 + ((digit - 1) % 3) * 52 + (((digit - 1) % 3) == 2 ? 1 : 0);   // 75 / 127 / 180
            y = -55 + ((digit - 1) / 3) * 55;                                     // -55 / 0 / 55
        }
        lv_obj_t * btn = lv_imgbtn_create(ui_adminpopup);
        lv_imgbtn_set_src(btn, LV_IMGBTN_STATE_RELEASED, NULL, digit_imgs[digit], NULL);
        lv_obj_set_width(btn, 50);
        lv_obj_set_height(btn, 53);
        lv_obj_set_x(btn, x);
        lv_obj_set_y(btn, y);
        lv_obj_set_align(btn, LV_ALIGN_CENTER);
        ui_admindigitbutton[digit] = btn;
    }

    ui_adminbackspacebutton = lv_btn_create(ui_adminpopup);
    lv_obj_set_width(ui_adminbackspacebutton, 40);
    lv_obj_set_height(ui_adminbackspacebutton, 40);
    lv_obj_set_x(ui_adminbackspacebutton, 182);
    lv_obj_set_y(ui_adminbackspacebutton, 113);
    lv_obj_set_align(ui_adminbackspacebutton, LV_ALIGN_CENTER);
    ui_screen12_style_box(ui_adminbackspacebutton);
    lv_obj_set_style_radius(ui_adminbackspacebutton, 30, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_t * bslabel = lv_label_create(ui_adminbackspacebutton);
    lv_obj_set_align(bslabel, LV_ALIGN_CENTER);
    lv_label_set_text(bslabel, "<");
    lv_obj_set_style_text_color(bslabel, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(bslabel, &ui_font_pixel40, LV_PART_MAIN | LV_STATE_DEFAULT);

    // lock state (open while the stored data is unlocked), where the login screen has its shortcuts link
    ui_adminlockicon = lv_img_create(ui_adminpopup);
    lv_img_set_src(ui_adminlockicon, &ui_img_lock_closed_xs_png);
    lv_obj_set_x(ui_adminlockicon, 74);
    lv_obj_set_y(ui_adminlockicon, 113);
    lv_obj_set_align(ui_adminlockicon, LV_ALIGN_CENTER);

    ui_admincancelbutton = lv_imgbtn_create(ui_adminpopup);
    lv_imgbtn_set_src(ui_admincancelbutton, LV_IMGBTN_STATE_RELEASED, NULL, &ui_img_backbutton_png, NULL);
    lv_obj_set_width(ui_admincancelbutton, 50);
    lv_obj_set_height(ui_admincancelbutton, 35);
    lv_obj_set_x(ui_admincancelbutton, -202);
    lv_obj_set_y(ui_admincancelbutton, 125);
    lv_obj_set_align(ui_admincancelbutton, LV_ALIGN_CENTER);

    // checked: the UAC prompt asks for user name AND password (type user, TAB, password)
    // unchecked: the admin account is preselected, only the password is typed
    ui_adminusercheckbox = lv_checkbox_create(ui_adminpopup);
    lv_checkbox_set_text(ui_adminusercheckbox, "");
    lv_obj_set_x(ui_adminusercheckbox, -160);
    lv_obj_set_y(ui_adminusercheckbox, 120);
    lv_obj_set_align(ui_adminusercheckbox, LV_ALIGN_CENTER);
    lv_obj_add_state(ui_adminusercheckbox, LV_STATE_CHECKED);
    lv_obj_set_style_pad_column(ui_adminusercheckbox, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui_adminusercheckbox, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_adminusercheckbox, lv_color_hex(0x000000), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_adminusercheckbox, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_adminusercheckbox, lv_color_hex(0xFF1010), LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_adminusercheckbox, 255, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_adminusercheckbox, 2, LV_PART_INDICATOR | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_adminusercheckbox, lv_color_hex(0xFF1010), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_border_color(ui_adminusercheckbox, lv_color_hex(0xFF1010), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_ext_click_area(ui_adminusercheckbox, 10);

    ui_adminusericon = lv_img_create(ui_adminpopup);
    lv_img_set_src(ui_adminusericon, &ui_img_login_xs_png);
    lv_obj_set_x(ui_adminusericon, -122);
    lv_obj_set_y(ui_adminusericon, 120);
    lv_obj_set_align(ui_adminusericon, LV_ALIGN_CENTER);

    ui_adminconfirmbutton = lv_btn_create(ui_adminpopup);
    lv_obj_set_width(ui_adminconfirmbutton, 100);
    lv_obj_set_height(ui_adminconfirmbutton, 45);
    lv_obj_set_x(ui_adminconfirmbutton, -43);
    lv_obj_set_y(ui_adminconfirmbutton, 118);
    lv_obj_set_align(ui_adminconfirmbutton, LV_ALIGN_CENTER);
    lv_obj_clear_flag(ui_adminconfirmbutton, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    ui_screen12_style_box(ui_adminconfirmbutton);
    lv_obj_set_style_bg_color(ui_adminconfirmbutton, lv_color_hex(0x500000), LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_t * confirmicon = lv_img_create(ui_adminconfirmbutton);
    lv_img_set_src(confirmicon, &ui_img_install_m_png);
    lv_obj_set_align(confirmicon, LV_ALIGN_CENTER);
    lv_obj_clear_flag(confirmicon, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_add_event_cb(ui_admincancelbutton, ui_event_admincancelbutton, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(ui_returnbutton12, ui_event_returnbutton12, LV_EVENT_ALL, NULL);

}

void ui_Screen12_screen_destroy(void)
{
    if(ui_Screen12) lv_obj_del(ui_Screen12);

    // NULL screen variables
    ui_Screen12 = NULL;
    ui_background12 = NULL;
    ui_Roller8 = NULL;
    ui_programlist = NULL;
    ui_returnbutton12 = NULL;
    ui_checkallbutton = NULL;
    ui_uncheckallbutton = NULL;
    ui_programcountlabel = NULL;
    ui_installbutton = NULL;
    ui_installbuttonicon = NULL;
    ui_adminpopup = NULL;
    ui_Roller9 = NULL;
    ui_adminpinlabel = NULL;
    for(int i = 0; i < 10; i++) ui_admindigitbutton[i] = NULL;
    ui_adminbackspacebutton = NULL;
    ui_admincancelbutton = NULL;
    ui_adminconfirmbutton = NULL;
    ui_adminusercheckbox = NULL;
    ui_adminusericon = NULL;
    ui_adminlockicon = NULL;

}
