#include "lvgl/lvgl.h"
#include "app.h"
#include "statusbar.h"
#include "navbar.h"
#include "posix.h"

#define OPERATOR_SUB 0
#define OPERATOR_ADD 1
#define OPERATOR_MUL 2
#define OPERATOR_DIV 3
#define OPERATOR_NONE -1

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 480

char buffer[256];
int n1e = 0, n2e = 0, num1, num2, res, operator = OPERATOR_NONE;

static const char *btnmp[] =
{
    "CE", "AC", "\n",
    "7", "8", "9", "/", "\n",
    "4", "5", "6", "*", "\n",
    "1", "2", "3", "-", "\n",
    "0", "sqrt", "mod", "+", "\n",
    "=", "" 
};

int calc_calculate(int num1, int num2, int operator)
{
    int result = -1;

    switch(operator)
    {
        case OPERATOR_DIV:
            result = num1 / num2;
            break;
        case OPERATOR_MUL:
            result = num1 * num2;
            break;            
        case OPERATOR_SUB:
            result = num1 - num2;
            break;
        case OPERATOR_ADD:
            result = num1 + num2;
            break;
    }

    return result;
}

static void calc_btn_cb(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_target(e);
    int id = lv_buttonmatrix_get_selected_button(btn);
    const char *text = lv_buttonmatrix_get_button_text(btn, id);

    if (text[0] >= 0x2A && text[0] <= 0x2F)
    {
        if (operator != OPERATOR_NONE && n1e && n2e)
        {
            res = calc_calculate(num1, num2, operator);
            n2e = 0;
            num1 = res;
        }

        switch(text[0])
        {
            case '/':
                operator = OPERATOR_DIV;
                break;
            case '*':
                operator = OPERATOR_MUL;
                break;            
            case '-':
                operator = OPERATOR_SUB;
                break;
            case '+':
                operator = OPERATOR_ADD;
                break;
        }

        return;
    }
    else
    {
        if (n1e)
        {
            n2e = 1;
            num2 = 
        }
    }
}

int lxmain(lv_obj_t *bg, int argc, char *argv[])
{
    lv_obj_t *btnmt = lv_buttonmatrix_create(bg);
    lv_buttonmatrix_set_map(btnmt, btnmp);
    lv_obj_align(btnmt, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_size(btnmt, lv_pct(100), lv_pct(65));
    lv_obj_set_style_radius(btnmt, 0, 0);
    lv_obj_set_style_shadow_opa(btnmt, 0, 0);
    lv_obj_set_style_border_width(btnmt, 0, 0);
    lv_obj_add_event_cb(btnmt, calc_btn_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t *textbox = lv_textarea_create(bg);
    lv_obj_align(textbox, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_size(textbox, lv_pct(100), lv_pct(36));
    lv_obj_set_style_radius(textbox, 0, 0);
    lv_obj_set_style_shadow_opa(textbox, 0, 0);
    lv_obj_set_style_border_width(textbox, 0, 0);

    while(1)
    {
        uint32_t time_t_n = lv_timer_handler();
        usleep(time_t_n * 1000);
    }
    
}
