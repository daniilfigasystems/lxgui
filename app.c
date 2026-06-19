#include "app.h"
#include "lvgl/lvgl.h"
#include "posix.h"

LV_FONT_DECLARE(lv_font_montserrat_12);

static lv_obj_t *app_grid;
static struct app *apps[MAX_APPS];
static int app_count;
static const char *app_symbols[] =
{
    "lx_power", LV_SYMBOL_POWER,
    "lx_audio", LV_SYMBOL_AUDIO,
    "lx_video", LV_SYMBOL_VIDEO,
    "lx_warning", LV_SYMBOL_WARNING,
    "lx_gps", LV_SYMBOL_GPS
};

void app_start(struct app *app)
{
    int pid;

    char *args[2];

    args[0] = app->app_path;
    args[1] = NULL;

    if ((pid = fork()) == 0)
    {
        printf("starting %s\n", app->app_path);
        if (execv(app->app_path, args) < 0)
            perror("execv");

        _exit(-1);
    }
    waitpid(pid, NULL, 0);
}

struct app *app_find_from_obj(lv_obj_t *app_btn)
{
    for (int i = 0; i < MAX_APPS; i++)
    {
        if (apps[i] == NULL) continue;
        
        if (app_btn == apps[i]->app_btn)
            return apps[i];
    }

    return NULL;
}

struct app *app_find_from_path(const char *path)
{
    for (int i = 0; i < MAX_APPS; i++)
    {
        if (strcmp(path, apps[i]->app_path) == 0)
            return apps[i];
    }

    return NULL;
}

void app_add(struct app *app)
{
    apps[app_count] = app;
    app_count++;
}

static void app_start_cb(lv_event_t *e)
{
    lv_obj_t *app_btn = lv_event_get_target(e);
    struct app *app = app_find_from_obj(app_btn);

    app_start(app);
}   

void app_create(struct app *app)
{
    if (app_count >= MAX_APPS)
    {
        printf("max apps reached\n");
        return;
    }

    if (app->app_hide)
        return;

    lv_obj_t *app_cntr = lv_obj_create(app_grid);
    lv_obj_set_size(app_cntr, 75, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(app_cntr, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(app_cntr, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    
    lv_obj_set_style_bg_opa(app_cntr, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(app_cntr, 0, 0);
    lv_obj_set_style_shadow_width(app_cntr, 0, 0);
    lv_obj_set_style_pad_all(app_cntr, 0, 0);
    lv_obj_remove_flag(app_cntr, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *app_btn = lv_button_create(app_cntr);
    lv_obj_set_size(app_btn, 60, 60);
    lv_obj_set_style_radius(app_btn, 15, 0);
    app->app_btn = app_btn;
    lv_color_t *app_clr, temp_clr;
    if (app->app_clr == NULL)
    {
        temp_clr = lv_color_make(0xff, 0xff, 0xff);
        app_clr = &temp_clr;
    }
    else
        app_clr = app->app_clr;

    lv_obj_set_style_bg_color(app_btn, *app_clr , 0);
    lv_obj_set_style_bg_opa(app_btn, LV_OPA_COVER, 0);

    lv_obj_add_event_cb(app_btn, app_start_cb, LV_EVENT_CLICKED, NULL);

    if (app->app_img != NULL)
    {
        lv_obj_t *app_img = lv_label_create(app_btn);
        lv_label_set_text(app_img, app->app_img);
        lv_obj_center(app_img);
    }

    lv_obj_t *app_lbl = lv_label_create(app_cntr);
    lv_label_set_text(app_lbl, app->app_name);
    lv_obj_set_style_text_color(app_lbl, lv_color_white(), 0);
    lv_obj_set_style_margin_top(app_lbl, 4, 0);
    lv_obj_set_style_text_font(app_lbl, &lv_font_montserrat_12, 0);
    lv_label_set_long_mode(app_lbl, LV_LABEL_LONG_WRAP);

    lv_obj_set_style_text_align(app_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_width(app_lbl, lv_pct(100));

    struct app *newapp;

    newapp = (struct app *)malloc(sizeof(struct app));
    if (newapp == NULL)
        return;

    memcpy(newapp, app, sizeof(struct app));

    app_add(newapp);
}

void app_create_grid(void)
{
    app_grid = lv_obj_create(lv_screen_active());
    lv_obj_set_size(app_grid, LV_HOR_RES, lv_pct(87));
    lv_obj_set_y(app_grid, lv_pct(5));
    lv_obj_set_style_border_width(app_grid, 0, 0);
    lv_obj_set_style_bg_opa(app_grid, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_left(app_grid, 36, 0);
    lv_obj_set_style_pad_top(app_grid, 20, 0);
    
    lv_obj_set_flex_flow(app_grid, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(app_grid, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    memset(apps, 0, sizeof(struct app *) * MAX_APPS);
}

lv_obj_t *app_create_background(void)
{
    lv_obj_set_style_pad_all(lv_screen_active(), 0, 0);
    lv_obj_t *background = lv_obj_create(lv_screen_active());
    lv_obj_set_size(background, LV_HOR_RES, lv_pct(88));
    lv_obj_set_y(background, lv_pct(5));
    lv_obj_set_style_pad_all(background, 0, 0); 
    lv_obj_set_style_border_width(background, 0, 0);
    lv_obj_set_style_bg_opa(background, LV_OPA_TRANSP, 0);
    lv_obj_set_style_radius(background, 0, 0);

    return background;
}

int app_filter_dots(const struct dirent *dir)
{
    if (strcmp(dir->d_name, ".") == 0 || strcmp(dir->d_name, "..") == 0)
        return 0;

    return 1;
}

void app_parse_token(struct app *app, const char *confpath, struct app_conf_token *token)
{
    if (strcmp(token->key, "appname") == 0)
        strcpy(app->app_name, token->value);
    else if (strcmp(token->key, "appcolor") == 0)
    {
        lv_color_t tmpcolor, *color;
        unsigned int r, g, b;

        if (strlen(token->value) < 6)
            return;

        sscanf(token->value, "%2x%2x%2x", &r, &g, &b);
        tmpcolor = lv_color_make(r, g, b);
        color = (lv_color_t *)malloc(sizeof(lv_color_t));
        memcpy(color, &tmpcolor, sizeof(lv_color_t));
        app->app_clr = color;
    }
    else if (strcmp(token->key, "appexe") == 0)
    {
        char appexe[256];

        snprintf(appexe, sizeof(appexe), "%s/%s", dirname((char *)confpath), token->value);

        if (access(appexe, X_OK) != 0)
        {
            perror("access");
            return;
        }

        strcpy(app->app_path, appexe);
    }
    else if (strcmp(token->key, "appicon") == 0)
    {
        unsigned int symcount;

        symcount = sizeof(app_symbols) / sizeof(const char *);
        for (int i = 0; i < symcount; i += 2)
        {
            if (strcmp(app_symbols[i], token->value) == 0)
            {
                strcpy(app->app_img, app_symbols[i + 1]);
                
                break;
            }
        }
    }
    else if (strcmp(token->key, "apphide") == 0)
    {
        if (strcmp(token->value, "true") == 0 || strcmp(token->value, "1") == 0)
            app->app_hide = 1;
        else if (strcmp(token->value, "false") == 0 || strcmp(token->value, "0") == 0)
            app->app_hide = 0;
    }
    else
        printf("app.conf: invalid key: %s\n", token->key);
}

void app_parse_tokens(struct app *app, const char *confpath, char **tokens, int line_count)
{
    char *eqchar, *key, *value;
    for (int i = 0; i < line_count; i++)
    {
        struct app_conf_token *token;
        int len;

        eqchar = strchr(tokens[i], '=');
        if (eqchar == NULL)
            continue;

        *eqchar = '\0';
        key = tokens[i];
        value = eqchar + 1;

        if (value[0] == '"')
        {
            value++;
            len = strlen(value);
            if (len > 0 && value[len - 1] == '"')
                value[len - 1] = '\0';
            else
            {
                printf("syntax error\n");
                continue;
            }
        }
        if (value[0] == '#')
        {
            value++;
        }

        token = malloc(sizeof(struct app_conf_token));
        if (token == NULL)
            continue;

        token->key = key;
        token->value = value;
        app_parse_token(app, confpath, token);

        free(token);
    }
}

struct app *app_parse_conf(const char *path)
{
    struct app *app;
    struct stat st;
    int conffd, line_count = 0, current_alloc = 4;
    char buffer[256], *line, **lines, **temp;
    
    conffd = open(path, O_RDONLY);
    if (conffd < 0)
    {
        perror("open");
        return NULL;
    }

    if (fstat(conffd, &st) != 0)
    {
        perror("fstat");
        close(conffd);
        return NULL;
    }

    app = (struct app *)malloc(sizeof(struct app));
    if (app == NULL)
    {
        perror("malloc");
        close(conffd);
        return NULL;
    }

    read(conffd, buffer, st.st_size > 256 ? 256 : st.st_size);
    buffer[st.st_size] = '\0';

    line = strtok(buffer, "\n");
    if (line != NULL)
    {
        printf("reading configuration from %s\n", path);
        lines = malloc(current_alloc * sizeof(char *));
        while (line != NULL)
        {
            if (line_count >= current_alloc)
            {
                current_alloc += 4;
                temp = realloc(lines, current_alloc * sizeof(char *));
                if (temp == NULL)
                    break;

                lines = temp;
            }
            lines[line_count] = (char *)malloc(strlen(line) + 1);
            if (lines[line_count] != NULL)
            {
                strcpy(lines[line_count], line);
                printf("%s\n", lines[line_count]);
                line_count++;
            }

            line = strtok(NULL, "\n");
        }   
    }

    app_parse_tokens(app, path, lines, line_count);

    for (int i = 0; i < line_count; i++)
    {
        free(lines[i]);
    }
    
    free(lines);
    close(conffd);
    return app;
}

void app_scan_and_add(void)
{
    struct dirent **subdirs;
    int numdirs, numfiles;

    numdirs = scandir(APPS_DIR, &subdirs, app_filter_dots, alphasort);
    if (numdirs < 0)
    {
        return;
    }

    for (int i = 0; i < numdirs; i++)
    {
        struct app *app;
        struct stat st;
        char fpath[256];

        snprintf(fpath, sizeof(fpath), "%s/%s", APPS_DIR, subdirs[i]->d_name);

        if (stat(fpath, &st) != 0 || !S_ISDIR(st.st_mode))
        {
            free(subdirs[i]);
            continue;
        }

        struct dirent **files;

        numfiles = scandir(fpath, &files, app_filter_dots, alphasort);
        if (numfiles >= 0)
        {
            int exefound = 0, conffound = 0;
            char exepath[256], confpath[256];

            for (int j = 0; j < numfiles; j++)
            {
                struct stat fst;
                char fullpath[256];

                snprintf(fullpath, sizeof(exepath), "%s/%s", fpath, files[j]->d_name);   

                if (stat(fullpath, &fst) == 0 && S_ISREG(fst.st_mode))
                {
                    if (access(fullpath, X_OK) == 0 && strcmp(basename(fpath), basename(fullpath)) == 0 && !exefound)
                    {
                        exefound = 1;
                        strcpy(exepath, fullpath);
                        printf("found program %s\n", files[j]->d_name);
                    }
                    else if (access(fullpath, F_OK) == 0)
                    {
                        if (strcmp("app.conf", files[j]->d_name) == 0)
                        {
                            conffound = 1;
                            strcpy(confpath, fullpath);
                            printf("found app.conf\n");
                        }
                    }
                }

                free(files[j]);
            }

            if (conffound)
            {
                app = app_parse_conf(confpath);
                if (!exefound && app->app_path[0] == '\0')
                    printf("executable not found: not an app\n");
                else
                {
                    if (app->app_path[0] == '\0')
                        strcpy(app->app_path, exepath);

                    app_create(app);
                }
                
                free(app);
            }
            else
                printf("configuration not found: not an app\n");

            free(files);
        }

        free(subdirs[i]);
    }

    free(subdirs);
}