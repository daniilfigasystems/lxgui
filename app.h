#ifndef _APP_H_
#define _APP_H_

#include "lvgl/lvgl.h"

#define MAX_APPS 12
#define APPS_DIR "/var/applications"

struct app_conf_token
{
    char *key;
    char *value;
};

struct app
{
    lv_obj_t *app_btn;
    lv_obj_t *app_lbl;
    lv_color_t *app_clr;
    char app_img[256];
    char app_path[256];
    char app_name[256];
    int app_hide;
};

void app_start(struct app *app);
struct app *app_find_from_obj(lv_obj_t *app_btn);
struct app *app_find_from_path(const char *path);
void app_add(struct app *app);
void app_create(struct app *app);
void app_create_grid(void);
lv_obj_t *app_create_background(void);
void app_scan_and_add(void);

#endif