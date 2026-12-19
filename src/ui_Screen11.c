// Login data screen (user + TAB + password), same layout as the passkeys screen (ui_Screen5)
// LVGL version: 8.3.11

#include "ui.h"

lv_obj_t * ui_Screen11 = NULL;
lv_obj_t * ui_background11 = NULL;
lv_obj_t * ui_Roller7 = NULL;
lv_obj_t * ui_returnbutton11 = NULL;
lv_obj_t * ui_loginicon = NULL;
lv_obj_t * ui_loginlockicon = NULL;
lv_obj_t * ui_loginpinpanel = NULL;
lv_obj_t * ui_loginpinlabel = NULL;
lv_obj_t * ui_loginenterbutton = NULL;
lv_obj_t * ui_loginenterlabel = NULL;
lv_obj_t * ui_loginbackspacebutton = NULL;
lv_obj_t * ui_loginbackspacelabel = NULL;
lv_obj_t * ui_gotoShortcuts11 = NULL;
lv_obj_t * ui_logindigitbutton[10] = {NULL};

// event funtions
void ui_event_returnbutton11(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_Screen1, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 300, 0, &ui_Screen1_screen_init);
    }
}

void ui_event_gotoShortcuts11(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_Screen3, LV_SCR_LOAD_ANIM_MOVE_TOP, 300, 0, &ui_Screen3_screen_init);
    }
}

// build funtions

static void ui_screen11_style_box(lv_obj_t * obj)
{
    lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(obj, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static lv_obj_t * ui_screen11_red_label(lv_obj_t * parent, const char * text, const lv_font_t * font)
{
    lv_obj_t * label = lv_label_create(parent);
    lv_obj_set_width(label, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_height(label, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_align(label, LV_ALIGN_CENTER);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_color(label, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(label, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(label, font, LV_PART_MAIN | LV_STATE_DEFAULT);
    return label;
}

void ui_Screen11_screen_init(void)
{
    ui_Screen11 = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_Screen11, LV_OBJ_FLAG_SCROLLABLE);      /// Flags

    ui_background11 = lv_img_create(ui_Screen11);
    lv_img_set_src(ui_background11, &ui_img_background_png);
    lv_obj_set_width(ui_background11, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_height(ui_background11, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_background11, -1);
    lv_obj_set_y(ui_background11, 0);
    lv_obj_set_align(ui_background11, LV_ALIGN_CENTER);
    lv_obj_add_flag(ui_background11, LV_OBJ_FLAG_ADV_HITTEST);     /// Flags
    lv_obj_clear_flag(ui_background11, LV_OBJ_FLAG_SCROLLABLE);      /// Flags

    // list of the stored login entries (their keys)
    ui_Roller7 = lv_roller_create(ui_Screen11);
    lv_roller_set_options(ui_Roller7, "-empty-", LV_ROLLER_MODE_NORMAL);
    lv_obj_set_width(ui_Roller7, 210);
    lv_obj_set_height(ui_Roller7, 225);
    lv_obj_set_x(ui_Roller7, -98);
    lv_obj_set_y(ui_Roller7, -23);
    lv_obj_set_align(ui_Roller7, LV_ALIGN_CENTER);
    lv_obj_set_style_text_color(ui_Roller7, lv_color_hex(0xFF1010), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_Roller7, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_Roller7, &ui_font_pixel30, LV_PART_MAIN | LV_STATE_DEFAULT);
    ui_screen11_style_box(ui_Roller7);
    lv_obj_set_style_bg_color(ui_Roller7, lv_color_hex(0xFF1010), LV_PART_SELECTED | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_Roller7, 255, LV_PART_SELECTED | LV_STATE_DEFAULT);

    ui_returnbutton11 = lv_imgbtn_create(ui_Screen11);
    lv_imgbtn_set_src(ui_returnbutton11, LV_IMGBTN_STATE_RELEASED, NULL, &ui_img_backbutton_png, NULL);
    lv_obj_set_width(ui_returnbutton11, 50);
    lv_obj_set_height(ui_returnbutton11, 35);
    lv_obj_set_x(ui_returnbutton11, -202);
    lv_obj_set_y(ui_returnbutton11, 125);
    lv_obj_set_align(ui_returnbutton11, LV_ALIGN_CENTER);

    // small upper body icon (tells this screen apart from the passkeys screen) + lock state
    ui_loginicon = lv_img_create(ui_Screen11);
    lv_img_set_src(ui_loginicon, &ui_img_login_xs_png);
    lv_obj_set_width(ui_loginicon, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_height(ui_loginicon, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_loginicon, -153);
    lv_obj_set_y(ui_loginicon, 120);
    lv_obj_set_align(ui_loginicon, LV_ALIGN_CENTER);

    ui_loginlockicon = lv_img_create(ui_Screen11);
    lv_img_set_src(ui_loginlockicon, &ui_img_lock_closed_xs_png);
    lv_obj_set_width(ui_loginlockicon, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_height(ui_loginlockicon, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_loginlockicon, -117);
    lv_obj_set_y(ui_loginlockicon, 120);
    lv_obj_set_align(ui_loginlockicon, LV_ALIGN_CENTER);

    ui_loginpinpanel = lv_obj_create(ui_Screen11);
    lv_obj_set_width(ui_loginpinpanel, 155);
    lv_obj_set_height(ui_loginpinpanel, 40);
    lv_obj_set_x(ui_loginpinpanel, 127);
    lv_obj_set_y(ui_loginpinpanel, -114);
    lv_obj_set_align(ui_loginpinpanel, LV_ALIGN_CENTER);
    lv_obj_clear_flag(ui_loginpinpanel, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    ui_screen11_style_box(ui_loginpinpanel);

    ui_loginpinlabel = ui_screen11_red_label(ui_loginpinpanel, "", &ui_font_pixel40);

    ui_loginenterbutton = lv_btn_create(ui_Screen11);
    lv_obj_set_width(ui_loginenterbutton, 100);
    lv_obj_set_height(ui_loginenterbutton, 45);
    lv_obj_set_x(ui_loginenterbutton, -43);
    lv_obj_set_y(ui_loginenterbutton, 118);
    lv_obj_set_align(ui_loginenterbutton, LV_ALIGN_CENTER);
    lv_obj_add_flag(ui_loginenterbutton, LV_OBJ_FLAG_SCROLL_ON_FOCUS);     /// Flags
    lv_obj_clear_flag(ui_loginenterbutton, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    ui_screen11_style_box(ui_loginenterbutton);

    ui_loginenterlabel = ui_screen11_red_label(ui_loginenterbutton, "Enter", &ui_font_pixel30);

    ui_loginbackspacebutton = lv_btn_create(ui_Screen11);
    lv_obj_set_width(ui_loginbackspacebutton, 40);
    lv_obj_set_height(ui_loginbackspacebutton, 40);
    lv_obj_set_x(ui_loginbackspacebutton, 182);
    lv_obj_set_y(ui_loginbackspacebutton, 113);
    lv_obj_set_align(ui_loginbackspacebutton, LV_ALIGN_CENTER);
    lv_obj_add_flag(ui_loginbackspacebutton, LV_OBJ_FLAG_SCROLL_ON_FOCUS);     /// Flags
    lv_obj_clear_flag(ui_loginbackspacebutton, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    ui_screen11_style_box(ui_loginbackspacebutton);
    lv_obj_set_style_radius(ui_loginbackspacebutton, 30, LV_PART_MAIN | LV_STATE_DEFAULT);

    ui_loginbackspacelabel = ui_screen11_red_label(ui_loginbackspacebutton, "<", &ui_font_pixel40);

    ui_gotoShortcuts11 = lv_imgbtn_create(ui_Screen11);
    lv_imgbtn_set_src(ui_gotoShortcuts11, LV_IMGBTN_STATE_RELEASED, NULL, &ui_img_shortcuts2_png, NULL);
    lv_obj_set_height(ui_gotoShortcuts11, 40);
    lv_obj_set_width(ui_gotoShortcuts11, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_x(ui_gotoShortcuts11, 74);
    lv_obj_set_y(ui_gotoShortcuts11, 112);
    lv_obj_set_align(ui_gotoShortcuts11, LV_ALIGN_CENTER);

    // numpad, same positions as on the passkeys screen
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
        lv_obj_t * btn = lv_imgbtn_create(ui_Screen11);
        lv_imgbtn_set_src(btn, LV_IMGBTN_STATE_RELEASED, NULL, digit_imgs[digit], NULL);
        lv_obj_set_width(btn, 50);
        lv_obj_set_height(btn, 53);
        lv_obj_set_x(btn, x);
        lv_obj_set_y(btn, y);
        lv_obj_set_align(btn, LV_ALIGN_CENTER);
        ui_logindigitbutton[digit] = btn;
    }

    lv_obj_add_event_cb(ui_returnbutton11, ui_event_returnbutton11, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(ui_gotoShortcuts11, ui_event_gotoShortcuts11, LV_EVENT_ALL, NULL);

}

void ui_Screen11_screen_destroy(void)
{
    if(ui_Screen11) lv_obj_del(ui_Screen11);

    // NULL screen variables
    ui_Screen11 = NULL;
    ui_background11 = NULL;
    ui_Roller7 = NULL;
    ui_returnbutton11 = NULL;
    ui_loginicon = NULL;
    ui_loginlockicon = NULL;
    ui_loginpinpanel = NULL;
    ui_loginpinlabel = NULL;
    ui_loginenterbutton = NULL;
    ui_loginenterlabel = NULL;
    ui_loginbackspacebutton = NULL;
    ui_loginbackspacelabel = NULL;
    ui_gotoShortcuts11 = NULL;
    for(int i = 0; i < 10; i++) ui_logindigitbutton[i] = NULL;

}
