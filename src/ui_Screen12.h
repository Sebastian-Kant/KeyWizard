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

// popup: choose the account for the UAC prompt (current user or a stored login entry)
extern lv_obj_t * ui_adminpopup;
extern lv_obj_t * ui_Roller9;              // "Current user" + login data keys
extern lv_obj_t * ui_adminpinlabel;
extern lv_obj_t * ui_admindigitbutton[10]; // index = digit 0..9
extern lv_obj_t * ui_adminbackspacebutton;
extern lv_obj_t * ui_admincancelbutton;
extern lv_obj_t * ui_adminconfirmbutton;
extern lv_obj_t * ui_adminusercheckbox;    // checked: type user name + TAB + password, else password only
extern lv_obj_t * ui_adminusericon;
extern lv_obj_t * ui_adminlockicon;
extern void ui_event_admincancelbutton(lv_event_t * e);

// creates one (checked) program entry in ui_programlist and returns its checkbox
lv_obj_t * ui_programlist_add(const char * text);
// CUSTOM VARIABLES

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
