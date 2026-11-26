#include <lvgl.h>
#include "mda_ui.h"
#include "mda_theme.h"
#include "config/mda_config.h"
#include "screens/mda_screens.h"
#include "widgets/mda_statusbar.h"
#include "widgets/mda_menubar.h"
#include "widgets/mda_robots.h"
#include "assets/images/mda_images.h"

static mda_pages_t s_pages;

    mda_pages_e type;
    lv_obj_t *page;
    lv_obj_t *icon;
    void (*mda_screent_page_create)(mda_page_t *page);
void ui_init() {
    //
    s_pages.screen_pages[page_home]     = {page_home, NULL, NULL, mda_home_create};
    s_pages.screen_pages[page_smile]    = {page_smile, NULL, NULL, mda_smile_create};
    s_pages.screen_pages[page_chat]     = {page_chat, NULL, NULL, mda_chat_create};
    s_pages.screen_pages[page_settings] = {page_settings, NULL, NULL, mda_settings_create};

    // 1. 公共样式，必须最先初始化，后面创建的控件都会用到
    theme_init();
    mda_robot_initalize();

    // 2. 背景图铺满全屏
    lv_obj_t *bg = lv_image_create(lv_layer_bottom());
    lv_image_set_src(bg, &bg_main);
    lv_obj_set_pos(bg, 0, 0);

    // 3. 顶部状态栏：时间、电量、WiFi 等
    lv_obj_t *status_bar = mda_statusbar_create(&s_pages);
    s_pages.status_bar = status_bar;
    
    // 4. 创建页面
    for (int i = 0; i < MDA_ARRAY_LEN(s_pages.screen_pages); i++) {
        s_pages.screen_pages[i].mda_screent_page_create(&(s_pages.screen_pages[i]));
    }
    // 默认页面
    lv_screen_load(s_pages.screen_pages[0].page);
    s_pages.last_page = &(s_pages.screen_pages[0]); 

    // 5. 底部菜单栏：放在 lv_layer_top，所有根页面共用
    s_pages.menu_bar = mda_menubar_create(&s_pages);
}

