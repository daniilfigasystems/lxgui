#include "statusbar.h"
#include "lvgl/lvgl.h"
#include "posix.h"

static lv_obj_t *time_label;
static lv_obj_t *status_bar;

static void rtc_timer_cb(lv_timer_t *timer)
{
    struct tm *tm_info;

    if ((tm_info = posix_acquire_time()) != NULL)
    {
        lv_label_set_text_fmt(time_label, "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);        
    }
}

void statusbar_create(void)
{
    struct utsname utsname;

    status_bar = lv_obj_create(lv_screen_active());
    lv_obj_set_size(status_bar, lv_pct(100), 30);
    lv_obj_align(status_bar, LV_ALIGN_TOP_MID, 0, 0);
    
    lv_obj_set_style_pad_all(status_bar, 5, 0);
    lv_obj_set_style_pad_top(status_bar, 2, 0);
    lv_obj_set_style_pad_bottom(status_bar, 2, 0);
    lv_obj_set_style_radius(status_bar, 0, 0);
    lv_obj_set_style_bg_color(status_bar, lv_color_hex(0xEEEEEE), 0);
    lv_obj_set_style_shadow_width(status_bar, 12, 0);
    lv_obj_set_style_shadow_ofs_y(status_bar, 4, 0);
    lv_obj_set_style_shadow_opa(status_bar, LV_OPA_50, 0);

    lv_obj_set_layout(status_bar, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(status_bar, LV_FLEX_FLOW_ROW);

    lv_obj_set_flex_align(status_bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_timer_t *clock_timer = lv_timer_create(rtc_timer_cb, 5000, NULL);

    time_label = lv_label_create(status_bar);
    lv_label_set_text(time_label, "13:25");
    lv_timer_ready(clock_timer);

    posix_acquire_kern_ver(&utsname);

    lv_obj_t *label_scr = lv_label_create(status_bar);
    lv_label_set_text_fmt(label_scr, "%s", utsname.release);
    lv_obj_add_flag(label_scr, LV_OBJ_FLAG_FLOATING);
    lv_obj_center(label_scr);

    lv_obj_t *icons = lv_obj_create(status_bar);
    lv_obj_set_size(icons, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_layout(icons, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(icons, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_all(icons, 0, 0);
    lv_obj_set_style_bg_opa(icons, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(icons, 0, 0);
    lv_obj_set_style_pad_column(icons, 8, 0);

    lv_obj_t *sd_icn = lv_label_create(icons);
    lv_label_set_text(sd_icn, LV_SYMBOL_SD_CARD);

    lv_obj_t *wifi_icn = lv_label_create(icons);
    lv_label_set_text(wifi_icn, LV_SYMBOL_WIFI);

    lv_obj_t *battery_icn = lv_label_create(icons);
    lv_label_set_text(battery_icn, LV_SYMBOL_BATTERY_FULL);
}