// Login data screen (user + TAB + password), same layout as the passkeys screen (ui_Screen5)
// LVGL version: 8.3.11

#ifndef UI_SCREEN11_H
#define UI_SCREEN11_H

#ifdef __cplusplus
extern "C" {
#endif

// SCREEN: ui_Screen11
extern void ui_Screen11_screen_init(void);
extern void ui_Screen11_screen_destroy(void);
extern lv_obj_t * ui_Screen11;
extern lv_obj_t * ui_background11;
extern lv_obj_t * ui_Roller7;
extern void ui_event_returnbutton11(lv_event_t * e);
extern lv_obj_t * ui_returnbutton11;
extern lv_obj_t * ui_loginicon;
extern lv_obj_t * ui_loginlockicon;
extern lv_obj_t * ui_loginpinpanel;
extern lv_obj_t * ui_loginpinlabel;
extern lv_obj_t * ui_loginenterbutton;
extern lv_obj_t * ui_loginenterlabel;
extern lv_obj_t * ui_loginbackspacebutton;
extern lv_obj_t * ui_loginbackspacelabel;
extern void ui_event_gotoShortcuts11(lv_event_t * e);
extern lv_obj_t * ui_gotoShortcuts11;
extern lv_obj_t * ui_logindigitbutton[10];   // index = digit 0..9
// CUSTOM VARIABLES

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
