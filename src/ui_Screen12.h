// Install screen: winget repositories from the SD card (files "winget*.txt"), one program per line
// LVGL version: 8.3.11

#ifndef UI_SCREEN12_H
#define UI_SCREEN12_H

#ifdef __cplusplus
extern "C" {
#endif

// SCREEN: ui_Screen12
extern void ui_Screen12_screen_init(void);
extern void ui_Screen12_screen_destroy(void);
extern lv_obj_t * ui_Screen12;
extern lv_obj_t * ui_background12;
extern lv_obj_t * ui_Roller8;              // winget repositories (files)
extern lv_obj_t * ui_programlist;          // checkboxes of the programs of the selected repository
extern void ui_event_returnbutton12(lv_event_t * e);
extern lv_obj_t * ui_returnbutton12;
extern lv_obj_t * ui_checkallbutton;
extern lv_obj_t * ui_uncheckallbutton;
extern lv_obj_t * ui_programcountlabel;
extern lv_obj_t * ui_installbutton;
extern lv_obj_t * ui_installbuttonicon;

// creates one (checked) program entry in ui_programlist and returns its checkbox
lv_obj_t * ui_programlist_add(const char * text);
// CUSTOM VARIABLES

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
