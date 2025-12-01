#ifndef UI_H
#define UI_H

#include "../include/common.h"

// 색상 코드 정의
#define COLOR_RESET         7
#define COLOR_BLACK         0
#define COLOR_BLUE          1
#define COLOR_GREEN         2
#define COLOR_CYAN          3
#define COLOR_RED           4
#define COLOR_MAGENTA       5
#define COLOR_YELLOW        6
#define COLOR_WHITE         7
#define COLOR_GRAY          8
#define COLOR_BRIGHT_BLUE   9
#define COLOR_BRIGHT_GREEN  10
#define COLOR_BRIGHT_CYAN   11
#define COLOR_BRIGHT_RED    12
#define COLOR_BRIGHT_MAGENTA 13
#define COLOR_BRIGHT_YELLOW 14
#define COLOR_BRIGHT_WHITE  15

// 색상 설정 함수
void set_color(int color);
void reset_color();

// UI 관련 함수 선언
void clear_screen();
void show_welcome_message();
void show_login_menu();
int login_as_admin();
int login_as_customer();
int register_new_customer_for_login(const char* login_id, const char* password);
void find_password();
void show_admin_main_menu();
void show_customer_main_menu();
void show_main_menu();
void show_customer_menu();
void show_time_menu();
void show_sales_menu();

// PC 관련 UI 함수
void display_pc_status();
void display_pc_list();

// 고객 관련 UI 함수
void display_customer_list();

// 이용권 관련 UI 함수
void display_active_tickets();
void display_ticket_history();

// 매출 관련 UI 함수
void display_daily_sales();
void display_monthly_sales();
void display_pc_sales();
void show_sales_report();

// 유틸리티 UI 함수
void show_message(const char* message);
void show_error_message(const char* error);
void show_success_message(const char* message);
void show_loading_message(const char* message);
void show_info_message(const char* message);
void pause_for_user();

// 입력 관련 함수
int get_user_choice();
char* get_user_input(const char* prompt);
int get_user_number(const char* prompt);
void wait_for_enter();

#endif // UI_H
