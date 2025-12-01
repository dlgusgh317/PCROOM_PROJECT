#ifndef KIOSK_UI_H
#define KIOSK_UI_H

#include "../include/common.h"

// 좌석 배치 상수
#define SEAT_ROWS 3          // A, B, C 행
#define SEAT_COLS 9          // 1-9 열
#define TOTAL_SEATS 27       // 총 27개 좌석

// 좌석 상태 색상
#define SEAT_COLOR_AVAILABLE    COLOR_BRIGHT_GREEN   // 사용 가능 - 초록색
#define SEAT_COLOR_IN_USE       COLOR_BRIGHT_RED     // 사용 중 - 빨간색
#define SEAT_COLOR_MAINTENANCE  COLOR_YELLOW         // 점검 중 - 노란색
#define SEAT_COLOR_SELECTED     COLOR_BRIGHT_CYAN    // 선택됨 - 청록색

// 키오스크 UI 함수
void show_kiosk_main();
void show_seat_map();
void show_seat_map_with_selection(int selected_pc);
int select_seat_interactive();
int select_seat_for_admin();
void show_pc_status_change_menu(int pc_number);
void draw_seat(int pc_number, int is_selected, int line);
void show_seat_legend();

// 좌석 관련 함수
int pc_number_to_row(int pc_number);
int pc_number_to_col(int pc_number);
char pc_number_to_row_letter(int pc_number);
int get_seat_color(int pc_number);
void show_available_seats_only();
void show_my_seat_info();

// 내 정보 관리 함수
void show_my_info_menu();
void view_my_info();
void edit_my_info();
void view_my_usage_time();
void delete_my_account();

#endif // KIOSK_UI_H




