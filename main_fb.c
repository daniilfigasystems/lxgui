#include "lvgl/lvgl.h"
#include "app.h"
#include "statusbar.h"
#include "navbar.h"
#include "posix.h"

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 480

static void navbar_home_cb(lv_event_t *e)
{
    printf("you are already at home!\n");
}

void lvgl_setup(void)
{
    srand(time(NULL));

    lv_init();

    lv_display_t *disp = lv_linux_fbdev_create();
    lv_linux_fbdev_set_file(disp, "/dev/fb0");

    lv_display_set_resolution(disp, SCREEN_WIDTH, SCREEN_HEIGHT);

    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x4287F5), LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_indev_t *mouse_indev = lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event1");
    
    lv_indev_set_display(mouse_indev, disp);

    lv_group_t *g = lv_group_create();
    lv_group_set_default(g);
    lv_indev_set_group(mouse_indev, g);

    lv_obj_t *cursor_obj = lv_image_create(lv_screen_active());
    lv_image_set_src(cursor_obj, LV_SYMBOL_GPS);
    lv_indev_set_cursor(mouse_indev, cursor_obj);
}

int main(void)
{
    lvgl_setup();
    statusbar_create();
    navbar_create();
    navbar_add_callback(navbar_home_cb, NAVBAR_CALLBACK_HOME);
    app_create_grid();
    app_scan_and_add();

    while(1)
    {
        uint32_t time_t_n = lv_timer_handler();
        usleep(time_t_n * 1000);
    }
    
}
