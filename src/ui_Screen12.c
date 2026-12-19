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

// event funtions
void ui_event_returnbutton12(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_CLICKED) {
        _ui_screen_change(&ui_Screen1, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 300, 0, &ui_Screen1_screen_init);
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

}
