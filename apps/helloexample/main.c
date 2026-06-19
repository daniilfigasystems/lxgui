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

int lxmain(lv_obj_t *bg, int argc, char *argv[])
{
    lv_obj_t *lbl = lv_label_create(bg);
    lv_label_set_text(lbl, "Hello, world!");
    lv_obj_center(lbl);

    while(1)
    {
        uint32_t time_t_n = lv_timer_handler();
        usleep(time_t_n * 1000);
    }
    
}
