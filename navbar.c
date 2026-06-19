#include "navbar.h"
#include "lvgl/lvgl.h"
#include "posix.h"

#define NAVBAR_BTN_WIDTH 90
#define NAVBAR_BTN_HEIGHT 60

static lv_obj_t *navback, *navhome;
static lv_event_cb_t navbar_callbacks[NAVBAR_CALLBACKS];

static void navbar_btn_cb(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_target(e);

    if (btn == navback)
    {
        if (navbar_callbacks[NAVBAR_CALLBACK_BACK] != NULL)
            navbar_callbacks[NAVBAR_CALLBACK_BACK](e);
        else
            printf("navbar: button callback not set\n");
    }
    else if (btn == navhome)
    {
        if (navbar_callbacks[NAVBAR_CALLBACK_HOME] != NULL)
            navbar_callbacks[NAVBAR_CALLBACK_HOME](e);
        else
            _exit(0);
    }
}

void navbar_add_callback(void *cb, int cbtype)
{
    if (cbtype > NAVBAR_CALLBACKS - 1)
        return;

    navbar_callbacks[cbtype] = cb;
}

void navbar_create(void)
{
    lv_obj_t *navbar = lv_obj_create(lv_screen_active());
    lv_obj_set_size(navbar, lv_pct(100), lv_pct(8));
    lv_obj_align(navbar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_layout(navbar, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(navbar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(navbar, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_radius(navbar, 0, 0);
    lv_obj_set_style_bg_color(navbar, lv_color_hex(0xEEEEEE), 0);
    lv_obj_set_style_bg_opa(navbar, LV_OPA_100, 0);
    lv_obj_set_style_border_width(navbar, 0, 0);
    lv_obj_clear_flag(navbar, LV_OBJ_FLAG_SCROLLABLE);
    
    navback = lv_button_create(navbar);
    lv_obj_center(navback);
    lv_obj_set_size(navback, NAVBAR_BTN_WIDTH, NAVBAR_BTN_HEIGHT);
    lv_obj_set_style_bg_opa(navback, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(navback, 0, 0);
    lv_obj_set_style_shadow_opa(navback, LV_OPA_TRANSP, 0);

    lv_obj_add_event_cb(navback, navbar_btn_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *navbacklbl = lv_label_create(navback);
    lv_label_set_text(navbacklbl, LV_SYMBOL_LEFT);
    lv_obj_set_style_text_color(navbacklbl, lv_color_black(), 0);
    lv_obj_center(navbacklbl);
    lv_obj_clear_flag(navbacklbl, LV_OBJ_FLAG_CLICKABLE);

    navhome = lv_button_create(navbar);
    lv_obj_center(navhome);
    lv_obj_set_size(navhome, NAVBAR_BTN_WIDTH, NAVBAR_BTN_HEIGHT);
    lv_obj_set_style_bg_opa(navhome, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(navhome, 0, 0);
    lv_obj_set_style_shadow_opa(navhome, LV_OPA_TRANSP, 0);

    lv_obj_add_event_cb(navhome, navbar_btn_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t *navhomelbl = lv_label_create(navhome);
    lv_label_set_text(navhomelbl, LV_SYMBOL_HOME);
    lv_obj_set_style_text_color(navhomelbl, lv_color_black(), 0);
    lv_obj_center(navhomelbl);
    lv_obj_clear_flag(navhomelbl, LV_OBJ_FLAG_CLICKABLE);

    memset(navbar_callbacks, 0, NAVBAR_CALLBACKS);
}