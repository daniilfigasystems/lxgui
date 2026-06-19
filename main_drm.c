#include "lvgl/lvgl.h"
#include "lvgl/src/drivers/display/drm/lv_linux_drm.h"
#include <time.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <fcntl.h>

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 480

static lv_obj_t *time_label;

static void rtc_timer_cb(lv_timer_t *timer)
{
    struct timespec ts;
    struct tm *tm_info;

    if (clock_gettime(CLOCK_REALTIME, &ts) == 0)
    {
        tm_info = localtime(&ts.tv_sec);

        if (tm_info != NULL)
        {
            lv_label_set_text_fmt(time_label, "%02d:%02d", tm_info->tm_hour, tm_info->tm_min);        
        }
    }
}

static void txt_done_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *kb = lv_event_get_target(e);
   
    if (code == LV_EVENT_VALUE_CHANGED)
    {
        uint32_t btn_id = lv_keyboard_get_selected_btn(kb);
        lv_obj_t *ta = lv_keyboard_get_textarea(kb);

        if (ta != NULL && btn_id != LV_BUTTONMATRIX_BUTTON_NONE)
        {
            const char *ktext = lv_keyboard_get_btn_text(kb, btn_id);
            
            if (strcmp(ktext, LV_SYMBOL_NEW_LINE) == 0)
            {
                const char *text = lv_textarea_get_text(ta);
                char buffer[256];
                char *args[2];

                args[0] = (char *)buffer;
                args[1] = NULL;
                strncpy(buffer, text, sizeof(buffer) - 1);
                buffer[strlen(buffer) - 1] = '\0';
                printf("%s\n", buffer);
                lv_textarea_set_text(ta, "");

                if (fork() == 0)
                {
                    if (execv(buffer, args) < 0)
                        perror("execv");
                    
                    exit(-1);
                }
                wait(NULL);
            }
        }
    }
}

void lv_keyboard_show(void)
{
    lv_obj_t *kb = lv_keyboard_create(lv_screen_active());
    lv_keyboard_set_popovers(kb, true);
    lv_obj_add_event_cb(kb, txt_done_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *ta;
    ta = lv_textarea_create(lv_screen_active());
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 50);
    lv_obj_set_size(ta, lv_pct(90), 80);
    lv_obj_add_state(ta, LV_STATE_FOCUSED);

    lv_keyboard_set_textarea(kb, ta);
}

int main(void)
{
    struct utsname utsver;

    lv_init();

    lv_display_t *disp = lv_linux_drm_create();
    lv_linux_drm_set_file(disp, "/dev/dri/card0");

    lv_display_set_resolution(disp, SCREEN_WIDTH, SCREEN_HEIGHT);

    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x4287F5), LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_indev_t *mouse_indev = lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event1");
    
    lv_indev_set_display(mouse_indev, disp);

    lv_group_t *g = lv_group_create();
    lv_group_set_default(g);
    lv_indev_set_group(mouse_indev, g);

    // lv_indev_set_read_cb(mouse_indev, evdev_handler);
    lv_obj_t *cursor_obj = lv_image_create(lv_screen_active());
    lv_image_set_src(cursor_obj, LV_SYMBOL_GPS);
    lv_indev_set_cursor(mouse_indev, cursor_obj);

    lv_obj_t *status_bar = lv_obj_create(lv_screen_active());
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

    uname(&utsver);

    lv_obj_t *label_scr = lv_label_create(status_bar);
    lv_label_set_text_fmt(label_scr, "%s", utsver.release);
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

    lv_keyboard_show();

    while(1)
    {
        uint32_t time_t_n = lv_timer_handler();
        usleep(time_t_n * 1000);
    }
    
}
