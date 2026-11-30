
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

static void on_prompt_clicked(lv_event_t *e) {
    const char *prompt = (const char *)lv_event_get_user_data(e);
    if (prompt) {
        // TODO: 触发发送预设问题逻辑，例如 mda_chat_send_prompt(prompt);
    }
}


static lv_obj_t *create_prompt_card(lv_obj_t *parent,
                                    const char *text,
                                    int32_t width,
                                    bool is_title) {

    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_remove_style_all(card);
    lv_obj_set_size(card, width, is_title ? 24 : 36);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    if (is_title) {
        // 标题行：透明底，仅放提示文字
        lv_obj_set_style_bg_opa(card, LV_OPA_TRANSP, 0);
        lv_obj_remove_flag(card, LV_OBJ_FLAG_CLICKABLE);
    } else {
        // 问法卡片：白底半透明、胶囊/大圆角、浅蓝描边
        lv_obj_set_style_radius(card, 12, 0);
        lv_obj_set_style_bg_color(card, lv_color_hex(MDA_COLOR_WHITE), 0);
        lv_obj_set_style_bg_opa(card, 210, 0);
        lv_obj_set_style_border_width(card, 1, 0);
        lv_obj_set_style_border_color(card, lv_color_hex(MDA_COLOR_WHITE), 0);
        lv_obj_set_style_bg_color(card, lv_color_hex(0xE0F2FE), LV_STATE_PRESSED);
        lv_obj_add_flag(card, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(card, on_prompt_clicked, LV_EVENT_CLICKED, (void *)text);
    }

    lv_obj_t *lbl = lv_label_create(card);
    lv_obj_add_style(lbl, &st_text2, 0);
    lv_obj_set_style_text_font(lbl, &font_cn_11b, 0);
    lv_obj_set_style_text_color(lbl, lv_color_hex(MDA_COLOR_INK2), 0);
    lv_label_set_text(lbl, text);
    lv_obj_center(lbl); 

    return card;
}

/**
 * 左列：问候气泡 + 机器人，竖向排列、水平居中（设计稿 .home-l：x6，宽 146）
 */
static void create_right(lv_obj_t *chat) {
    const int32_t right_x = 156;
    const int32_t right_w = MDA_SCREEN_WIDTH - right_x - 8; // 320 - 156 - 8 = 156

    lv_obj_t *chat_list = lv_obj_create(chat);
    lv_obj_remove_style_all(chat_list);
    lv_obj_set_pos(chat_list, right_x, 26);
    lv_obj_set_size(chat_list, right_w, 160);
    lv_obj_set_scroll_dir(chat_list, LV_DIR_VER); //滑动方向
    lv_obj_set_scrollbar_mode(chat_list, LV_SCROLLBAR_MODE_OFF); //具备滚动功能，但是不要显示滚动条
    // lv_obj_set_style_bg_opa(chat_list, LV_OPA_COVER, 0);
    // lv_obj_set_style_bg_color(chat_list, lv_color_hex(MDA_COLOR_RED), 0);
    

    //lv_obj_get_style_pad_column(chat_list, 6);
    //lv_obj_scroll_to_view(chat_list, LV_ANIM_ON); //新消息动画效果

    lv_obj_t *flex = lv_obj_create(chat_list);
    lv_obj_remove_style_all(flex);
    lv_obj_set_size(flex, right_w, LV_SIZE_CONTENT);
    lv_obj_remove_flag(flex, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_flex_flow(flex, LV_FLEX_FLOW_COLUMN_WRAP);
    lv_obj_set_flex_align(flex,
                          LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(flex, 8, 0);

    
    create_prompt_card(flex, "试试这样问问我:", right_w, true);
    create_prompt_card(flex, "今天天气怎么样？", right_w, false);
    create_prompt_card(flex, "讲个故事！", right_w, false);
    create_prompt_card(flex, "你是谁？", right_w, false);
}

static void create_speak_btn(lv_obj_t *chat) {
    lv_obj_t *speaker = lv_obj_create(chat);
    lv_obj_remove_style_all(speaker);
    lv_obj_remove_flag(speaker, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_align(speaker, LV_ALIGN_BOTTOM_MID, 0, -8); 
    lv_obj_set_size(speaker, 304, 40);
    lv_obj_set_style_radius(speaker, 10, 0);
    lv_obj_set_style_bg_opa(speaker, LV_OPA_90, 0);
    lv_obj_set_style_bg_color(speaker, lv_color_hex(MDA_COLOR_WHITE), 0);

    lv_obj_t *btn = lv_obj_create(speaker);
    lv_obj_remove_style_all(btn);
    lv_obj_remove_flag(btn, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(btn, 40, 40); // 宽高相等
    lv_obj_set_style_radius(btn, LV_RADIUS_CIRCLE, LV_PART_MAIN);    
    lv_obj_set_style_bg_opa(btn, LV_OPA_100, 0);
    lv_obj_set_style_bg_color(btn, lv_color_hex(MDA_COLOR_BLUE), 0);
    lv_obj_center(btn);
    lv_obj_t *icon = lv_label_create(btn); 
    lv_label_set_text(icon, ICON_CHAT);
    lv_obj_center(icon);

    lv_obj_t *text = lv_label_create(speaker); 
    lv_label_set_text(text, "按住说话");
    lv_obj_center(text);

}

void mda_chat_create(mda_page_t* chats) {
    lv_obj_t *chat = lv_obj_create(NULL); //表示一个屏幕
    lv_obj_remove_flag(chat, LV_OBJ_FLAG_SCROLLABLE); //屏幕去掉滚动
    lv_obj_set_style_bg_opa(chat, LV_OPA_TRANSP, 0); //全透明

    create_left(chat);
    create_right(chat);
    create_speak_btn(chat);

    chats->page = chat;
    chats->type = page_chat;
    return;
}

