
#include <lvgl.h>
#include "config/mda_config.h"
#include "ui/mda_theme.h"
#include "ui/mda_ui.h"
#include "assets/fonts/mda_fonts.h"
#include "ui/widgets/mda_robots.h"

//订阅，回调函数
static void mda_robot_observer_cb(lv_observer_t * observer, lv_subject_t * subject) {
    // 机器人
    lv_obj_t *robot = (lv_obj_t *)lv_observer_get_user_data(observer);
    int32_t active_id = lv_subject_get_int(subject);
    const mda_robot_image_info_t *actived_robot = mda_get_robot(active_id);
    lv_image_set_src(robot, actived_robot->image_l);
}

/**
 * 左列：问候气泡 + 机器人，竖向排列、水平居中（设计稿 .home-l：x6，宽 146）
 */
static void create_left(lv_obj_t *scr) {
    lv_obj_t *col = lv_obj_create(scr);
    lv_obj_remove_style_all(col);    // 透明容器，不要默认的白底和边框
    lv_obj_set_pos(col, 6, 26);
    lv_obj_set_size(col, 146, 172);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(col, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(col, 2, 0);
    lv_obj_remove_flag(col, LV_OBJ_FLAG_SCROLLABLE);

    // 气泡：宽度跟着文字走，最大 142
    lv_obj_t *bubble = lv_obj_create(col);
    lv_obj_add_style(bubble, &st_card_strong, 0);
    lv_obj_set_size(bubble, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_max_width(bubble, 142, 0);
    lv_obj_set_style_pad_hor(bubble, 10, 0);
    lv_obj_set_style_pad_ver(bubble, 6, 0);
    lv_obj_remove_flag(col, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *greet = lv_label_create(bubble);
    lv_obj_add_style(greet, &st_text2, 0);
    lv_obj_set_style_text_font(greet, &font_cn_11b, 0);
    lv_obj_set_style_text_align(greet, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_line_space(greet, 3, 0);
    lv_label_set_text(greet, "有什么问题\n都可以问我哦～");

    // 机器人
    lv_obj_t *robot = lv_image_create(col);
    const mda_robot_image_info_t *actived_robot = mda_get_actived_robot();
    lv_image_set_src(robot, actived_robot->image_l);
    mda_robot_subscriber(mda_robot_observer_cb, robot);  //订阅样式
}

/**
 * 左列：问候气泡 + 机器人，竖向排列、水平居中（设计稿 .home-l：x6，宽 146）
 */
static void create_right(lv_obj_t *chat) {
    lv_obj_t *chat_list = lv_obj_create(chat);
    lv_obj_remove_style_all(chat_list);
    lv_obj_set_scrollbar_mode(chat_list, LV_SCROLLBAR_MODE_OFF); //具备滚动功能，但是不要显示滚动条
    lv_obj_set_scroll_dir(chat_list, LV_DIR_VER); //滑动方向
    //lv_obj_set_flex_flow(chat_list, LV_FLEX_FLOW_ROW_WRAP); //flex格式，自动换行
    lv_obj_set_pos(chat_list, 124, 26);
    lv_obj_set_size(chat_list, 312, 190);
    lv_obj_get_style_pad_column(chat_list, 6);
    lv_obj_scroll_to_view(chat_list, LV_ANIM_ON); //新消息动画效果

    lv_obj_t *flex = lv_obj_create(chat_list);
    lv_obj_remove_style_all(flex);
    lv_obj_set_flex_flow(flex, LV_FLEX_FLOW_COLUMN_WRAP);
    //lv_obj_set_style_pad_column(flex, 6, 0);
    lv_obj_set_style_pad_row(flex, 6, 0);
    //lv_obj_align(flex, LV_ALIGN_TOP_MID, 0, 20);

    lv_obj_t *wheather_label = lv_label_create(flex);
    lv_obj_remove_style_all(wheather_label);
    lv_obj_set_style_bg_opa(wheather_label, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(wheather_label, lv_color_hex(MDA_COLOR_WHITE), 0);
    lv_obj_set_style_border_width(wheather_label, 2, 0);
    lv_obj_set_style_border_color(wheather_label, lv_color_hex(MDA_COLOR_BLUE), 0);
    lv_label_set_text(wheather_label, "hello");

    lv_obj_t *wheather_label2 = lv_label_create(flex);
    lv_obj_remove_style_all(wheather_label2);
    lv_obj_set_style_bg_opa(wheather_label2, LV_OPA_COVER, 0);
    lv_label_set_text(wheather_label2, "hello");
    lv_obj_set_style_bg_color(wheather_label2, lv_color_hex(MDA_COLOR_WHITE), 0);
    lv_obj_set_style_border_width(wheather_label2, 2, 0);
    lv_obj_set_style_border_color(wheather_label2, lv_color_hex(MDA_COLOR_BLUE), 0);

}

void mda_chat_create(mda_page_t* chats) {
    lv_obj_t *chat = lv_obj_create(NULL); //表示一个屏幕
    lv_obj_remove_flag(chat, LV_OBJ_FLAG_SCROLLABLE); //屏幕去掉滚动
    lv_obj_set_style_bg_opa(chat, LV_OPA_TRANSP, 0); //全透明

    create_left(chat);
    create_right(chat);

    chats->page = chat;
    chats->type = page_chat;
    return;
}

