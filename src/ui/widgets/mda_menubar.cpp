#include <stdio.h>
#include <mda_logger.h>
#include "mda_menubar.h"
#include "config/mda_config.h"
#include "../mda_theme.h"
#include "assets/fonts/mda_fonts.h"
#include "mda_statusbar.h"

static mda_pages_t *mda_pages_ptr;
static lv_obj_t *icon_actived;

/**
 * 创建一个菜单图标。位置由父容器的 flex 布局决定，这里不用 lv_obj_align
 */
static lv_obj_t *mda_menubar_icon_create(lv_obj_t *parent, const char *icon) {
    lv_obj_t *label = lv_label_create(parent);
    lv_obj_add_flag(label, LV_OBJ_FLAG_CLICKABLE); // label默认不支持click事件
    lv_obj_set_ext_click_area(label, 8); //图标太小，扩大click区域
    lv_label_set_text(label, icon); // 设置icon
    // 纯图标字体：行高等于字号，没有中文字体基线下方的空白，flex 居中后图标就在正中间
    lv_obj_set_style_text_font(label, &font_icon_24, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(MDA_COLOR_NAV_OFF), 0);
    return label;
}

#define MENUBAR_X_CENTER 12

static void menubar_anim_x_cb(void *var, int32_t val) {
    lv_obj_set_x((lv_obj_t *)var, val);
}

static void menubar_hide_anim_ready_cb(lv_anim_t *a) {
    lv_obj_t *obj = (lv_obj_t *)a->var;
    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_x(obj, MENUBAR_X_CENTER);
}

void mda_switch_page(mda_page_t *next_page) {
    if (!next_page || !mda_pages_ptr) return;
    lv_obj_t *icon = next_page->icon;

    // 1. 查找当前页面与目标页面的状态
    mda_page_t *cur_page = nullptr;
    for (int i = 0; i < page_max; i++) {
        if (mda_pages_ptr->screen_pages[i].icon == icon_actived) {
            cur_page = &(mda_pages_ptr->screen_pages[i]);
            break;
        }
    }
    if (cur_page && cur_page != next_page) {
        mda_pages_ptr->last_page = cur_page;
    }
    bool was_chat = (cur_page && cur_page->type == page_chat);
    bool is_chat = (next_page->type == page_chat);

    // 2. 菜单栏图标高亮状态切换
    if (icon_actived) {
        lv_obj_set_style_text_color(icon_actived, lv_color_hex(MDA_COLOR_NAV_OFF), 0);
    }
    if (icon) {
        lv_obj_set_style_text_color(icon, lv_color_hex(MDA_COLOR_PINK), 0);
    }

    // 3. 计算页面滑动方向
    lv_screen_load_anim_t anim = LV_SCR_LOAD_ANIM_MOVE_LEFT;
    if (icon_actived && icon) {
        anim = (lv_obj_get_index(icon) > lv_obj_get_index(icon_actived))
                   ? LV_SCR_LOAD_ANIM_MOVE_LEFT
                   : LV_SCR_LOAD_ANIM_MOVE_RIGHT;
    }

    // 4. 触发屏幕滑动加载动画
    lv_screen_load_anim(next_page->page, anim, 300, 0, false);

    // 5. 菜单栏伴随屏幕同向滑动出入
    lv_obj_t *menubar = mda_pages_ptr->menu_bar;
    if (menubar) {
        lv_anim_delete(menubar, menubar_anim_x_cb);

        if (!was_chat && is_chat) {
            // 进入 Chat：menubar 与屏幕同向滑出（300ms 移出屏幕并隐藏）
            int32_t end_x = (anim == LV_SCR_LOAD_ANIM_MOVE_LEFT) ? -320 : 340;
            lv_anim_t a;
            lv_anim_init(&a);
            lv_anim_set_var(&a, menubar);
            lv_anim_set_values(&a, MENUBAR_X_CENTER, end_x);
            lv_anim_set_duration(&a, 300);
            lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
            lv_anim_set_exec_cb(&a, menubar_anim_x_cb);
            lv_anim_set_completed_cb(&a, menubar_hide_anim_ready_cb);
            lv_anim_start(&a);
        } else if (was_chat && !is_chat) {
            // 退出 Chat：menubar 与屏幕同向滑入居中
            int32_t start_x = (anim == LV_SCR_LOAD_ANIM_MOVE_RIGHT) ? -320 : 340;
            lv_obj_set_x(menubar, start_x);
            lv_obj_remove_flag(menubar, LV_OBJ_FLAG_HIDDEN);

            lv_anim_t a;
            lv_anim_init(&a);
            lv_anim_set_var(&a, menubar);
            lv_anim_set_values(&a, start_x, MENUBAR_X_CENTER);
            lv_anim_set_duration(&a, 300);
            lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
            lv_anim_set_exec_cb(&a, menubar_anim_x_cb);
            lv_anim_start(&a);
        } else if (!is_chat) {
            // 普通页面间切换：保证 menubar 可见并居中
            lv_obj_remove_flag(menubar, LV_OBJ_FLAG_HIDDEN);
            lv_obj_set_x(menubar, MENUBAR_X_CENTER);
        }
    }

    icon_actived = icon;
}

static void mda_menubar_common_actived(lv_event_t *e) {
    lv_obj_t *icon = lv_event_get_current_target_obj(e);
    if (icon == icon_actived) {
        return;    // 就在当前页，忽略
    }
    mda_page_t *active_page = (mda_page_t *)lv_event_get_user_data(e);
    mda_switch_page(active_page);
}

void mda_screen_smooth_gesture_cb(lv_event_t *e) {
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_event_get_indev(e));
    mda_page_t* cur_page = (mda_page_t*)lv_event_get_user_data(e);

    int index = cur_page->type;
    if (dir == LV_DIR_RIGHT) {
        if (index == 0) {
            index = page_max - 1;
        } else {
            index--;
        }
    } else if (dir == LV_DIR_LEFT) {
        if (index == page_max - 1) {
            index = 0;
        } else {
            index++;
        }
    }
    mda_switch_page(&(mda_pages_ptr->screen_pages[index]));
}

// 绑定手势切换
void mda_screen_smooth() {
    lv_obj_add_event(mda_pages_ptr->screen_pages[page_home].page, mda_screen_smooth_gesture_cb, LV_EVENT_GESTURE, &(mda_pages_ptr->screen_pages[page_home]));
    lv_obj_add_event(mda_pages_ptr->screen_pages[page_smile].page, mda_screen_smooth_gesture_cb, LV_EVENT_GESTURE, &(mda_pages_ptr->screen_pages[page_smile]));
    lv_obj_add_event(mda_pages_ptr->screen_pages[page_chat].page, mda_screen_smooth_gesture_cb, LV_EVENT_GESTURE, &(mda_pages_ptr->screen_pages[page_chat]));
    lv_obj_add_event(mda_pages_ptr->screen_pages[page_settings].page, mda_screen_smooth_gesture_cb, LV_EVENT_GESTURE, &(mda_pages_ptr->screen_pages[page_settings]));
}

lv_obj_t *mda_menubar_create(mda_pages_t *pages) {
    mda_pages_ptr = pages;
    // 放在 top 层：盖在所有页面上面，切页面不用重建；放 bottom 层会被页面挡住，点击也收不到
    lv_obj_t *menubar = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(menubar);                        // 去掉默认主题的白底、边框、内边距
    lv_obj_add_style(menubar, &st_card_strong, 0);
    lv_obj_set_style_bg_opa(menubar, LV_OPA_40, 0);          // 背景不透明度 40%（0~255，可用 LV_OPA_0..LV_OPA_100）
    lv_obj_set_size(menubar, 296, 40);
    lv_obj_set_style_radius(menubar, 20, 0);
    lv_obj_remove_flag(menubar, LV_OBJ_FLAG_SCROLLABLE);     // 不可拖动
    lv_obj_align(menubar, LV_ALIGN_BOTTOM_MID, 0, -8);       // 底部居中，向上偏移 8px

    // flex 横向排列：图标之间、两端留出相同的间距；交叉轴（竖直）居中
    lv_obj_set_flex_flow(menubar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(menubar, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *icon_home = mda_menubar_icon_create(menubar, ICON_HOME);
    lv_obj_set_style_text_color(icon_home, lv_color_hex(MDA_COLOR_PINK), 0);  // 当前页高亮
    lv_obj_add_event_cb(icon_home, mda_menubar_common_actived, LV_EVENT_CLICKED, &(mda_pages_ptr->screen_pages[page_home]));
    mda_pages_ptr->screen_pages[page_home].icon = icon_home;
    icon_actived = icon_home;

    lv_obj_t *icon_smile = mda_menubar_icon_create(menubar, ICON_SMILE);
    lv_obj_add_event_cb(icon_smile, mda_menubar_common_actived, LV_EVENT_CLICKED, &(mda_pages_ptr->screen_pages[page_smile]));
    mda_pages_ptr->screen_pages[page_smile].icon = icon_smile;

    lv_obj_t *icon_chat = mda_menubar_icon_create(menubar, ICON_MIC);
    lv_obj_add_event_cb(icon_chat, mda_menubar_common_actived, LV_EVENT_CLICKED, &(mda_pages_ptr->screen_pages[page_chat]));
    mda_pages_ptr->screen_pages[page_chat].icon = icon_chat;

    lv_obj_t *icon_settings = mda_menubar_icon_create(menubar, ICON_SETTINGS);
    lv_obj_add_event_cb(icon_settings, mda_menubar_common_actived, LV_EVENT_CLICKED, &(mda_pages_ptr->screen_pages[page_settings]));
    mda_pages_ptr->screen_pages[page_settings].icon = icon_settings;

    //滑动设置
    mda_screen_smooth();
    return menubar;
}



