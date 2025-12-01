#include "kiosk_ui.h"
#include "ui.h"
#include "utils.h"
#include "pc_management.h"
#include "customer_management.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

// PC 번호를 행으로 변환 (1-9 -> A, 10-18 -> B, 19-27 -> C)
int pc_number_to_row(int pc_number) {
    return (pc_number - 1) / SEAT_COLS;
}

// PC 번호를 열로 변환
int pc_number_to_col(int pc_number) {
    return (pc_number - 1) % SEAT_COLS;
}

// PC 번호를 행 문자로 변환
char pc_number_to_row_letter(int pc_number) {
    return 'A' + pc_number_to_row(pc_number);
}

// 좌석 상태에 따른 색상 가져오기
int get_seat_color(int pc_number) {
    PC* pc = find_pc(pc_number);
    if (pc == NULL) {
        return COLOR_GRAY;
    }
    
    if (strcmp(pc->status, PC_STATUS_AVAILABLE) == 0) {
        return SEAT_COLOR_AVAILABLE;
    } else if (strcmp(pc->status, PC_STATUS_IN_USE) == 0) {
        return SEAT_COLOR_IN_USE;
    } else {
        return SEAT_COLOR_MAINTENANCE;
    }
}

// 좌석 그리기 (선으로 그린 PC 박스)
void draw_seat(int pc_number, int is_selected, int line) {
    int index = search_pc_by_number(pc_number);
    int color;
    
    if (is_selected) {
        color = SEAT_COLOR_SELECTED;
    } else if (index == -1) {
        color = COLOR_GRAY;
    } else {
        color = get_seat_color(pc_number);
    }
    
    set_color(color);
    
    // 3줄로 PC 박스 그리기
    if (line == 0) {
        printf("┌────┐");
    } else if (line == 1) {
        printf("│%3d │", pc_number);
    } else if (line == 2) {
        printf("└────┘");
    }
    
    reset_color();
}

// 좌석 범례 표시
void show_seat_legend() {
    printf("\n  ");
    set_color(COLOR_BRIGHT_CYAN);
    printf("┌───────────────────────────────────────────────────────────┐\n");
    printf("  │                      [ 좌석 상태 ]                        │\n");
    printf("  ├───────────────────────────────────────────────────────────┤\n");
    printf("  │  ");
    reset_color();
    
    set_color(SEAT_COLOR_AVAILABLE);
    printf("■ 사용 가능  ");
    reset_color();
    
    set_color(SEAT_COLOR_IN_USE);
    printf("■ 사용 중  ");
    reset_color();
    
    set_color(SEAT_COLOR_MAINTENANCE);
    printf("■ 점검 중  ");
    reset_color();
    
    set_color(SEAT_COLOR_SELECTED);
    printf("■ 선택됨  ");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("            │\n");
    printf("  └───────────────────────────────────────────────────────────┘\n");
    reset_color();
}

// 좌석 배치도 표시
void show_seat_map() {
    show_seat_map_with_selection(-1);
}

// 선택된 좌석 강조하여 배치도 표시
void show_seat_map_with_selection(int selected_pc) {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        🖥️  PC 좌석 배치도 🖥️                              ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    // 좌석 배치도 그리기 (선으로 그린 PC 박스)
    for (int row = 0; row < SEAT_ROWS; row++) {
        // 각 행을 3줄로 나누어 그리기
        for (int line = 0; line < 3; line++) {
            printf("      ");
            for (int col = 0; col < SEAT_COLS; col++) {
                int pc_num = row * SEAT_COLS + col + 1;
                draw_seat(pc_num, pc_num == selected_pc, line);
                printf("  ");
            }
            printf("\n");
        }
        printf("\n");
    }
    
    // 범례 표시
    show_seat_legend();
}


// 대화형 좌석 선택
int select_seat_interactive() {
    int selected_pc = 1;
    int confirmed = 0;
    
    while (!confirmed) {
        show_seat_map_with_selection(selected_pc);
        
        printf("\n");
        set_color(COLOR_BRIGHT_YELLOW);
        printf("  ┌─────────────────────────────────────────────────────────────────┐\n");
        printf("  │  ← → ↑ ↓ : 좌석 이동  │  Enter : 선택  │  ESC : 취소            │\n");
        printf("  └─────────────────────────────────────────────────────────────────┘\n");
        reset_color();
        
        int key = _getch();
        
        if (key == 224 || key == 0) { // 방향키
            key = _getch();
            switch (key) {
                case 72: // 위쪽 화살표
                    if (selected_pc > SEAT_COLS) {
                        selected_pc -= SEAT_COLS;
                    }
                    break;
                case 80: // 아래쪽 화살표
                    if (selected_pc <= (SEAT_ROWS - 1) * SEAT_COLS) {
                        selected_pc += SEAT_COLS;
                    }
                    break;
                case 75: // 왼쪽 화살표
                    if (selected_pc > 1) {
                        selected_pc--;
                    }
                    break;
                case 77: // 오른쪽 화살표
                    if (selected_pc < TOTAL_SEATS) {
                        selected_pc++;
                    }
                    break;
            }
        } else if (key == 13) { // Enter
            return selected_pc;
        } else if (key == 27) { // ESC
            return -1;
        } else if (key >= '1' && key <= '9') {
            // 숫자 직접 입력으로 열 선택
            int col = key - '0';
            int row = pc_number_to_row(selected_pc);
            int new_pc = row * SEAT_COLS + col;
            if (new_pc >= 1 && new_pc <= TOTAL_SEATS) {
                selected_pc = new_pc;
            }
        } else if (key == 'a' || key == 'A') {
            selected_pc = 1 + pc_number_to_col(selected_pc);
        } else if (key == 'b' || key == 'B') {
            selected_pc = 10 + pc_number_to_col(selected_pc);
        } else if (key == 'c' || key == 'C') {
            selected_pc = 19 + pc_number_to_col(selected_pc);
        }
    }
    
    return -1;
}

// 사용 가능한 좌석만 표시
void show_available_seats_only() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                      🟢 사용 가능한 좌석 🟢                           ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    int available_count = 0;
    printf("  ");
    
    for (int i = 0; i < pc_count; i++) {
        if (strcmp(pcs[i].status, PC_STATUS_AVAILABLE) == 0) {
            set_color(SEAT_COLOR_AVAILABLE);
            printf("[ %2d ] ", pcs[i].pc_number);
            reset_color();
            
            available_count++;
            if (available_count % 8 == 0) {
                printf("\n  ");
            }
        }
    }
    
    printf("\n\n");
    set_color(COLOR_BRIGHT_WHITE);
    printf("  총 사용 가능한 좌석: %d개\n", available_count);
    reset_color();
}

// 관리자용 좌석 선택 및 상태 변경
int select_seat_for_admin() {
    int selected_pc = 1;
    
    while (1) {
        show_seat_map_with_selection(selected_pc);
        
        printf("\n");
        set_color(COLOR_BRIGHT_YELLOW);
        printf("  ┌─────────────────────────────────────────────────────────────────┐\n");
        printf("  │  ← → ↑ ↓ : 좌석 이동  │  Enter : 상태 변경  │  ESC : 종료       │\n");
        printf("  └─────────────────────────────────────────────────────────────────┘\n");
        reset_color();
        
        int key = _getch();
        
        if (key == 224 || key == 0) { // 방향키
            key = _getch();
            switch (key) {
                case 72: // 위쪽 화살표
                    if (selected_pc > SEAT_COLS) {
                        selected_pc -= SEAT_COLS;
                    }
                    break;
                case 80: // 아래쪽 화살표
                    if (selected_pc <= (SEAT_ROWS - 1) * SEAT_COLS) {
                        selected_pc += SEAT_COLS;
                    }
                    break;
                case 75: // 왼쪽 화살표
                    if (selected_pc > 1) {
                        selected_pc--;
                    }
                    break;
                case 77: // 오른쪽 화살표
                    if (selected_pc < TOTAL_SEATS) {
                        selected_pc++;
                    }
                    break;
            }
        } else if (key == 13) { // Enter - 상태 변경 메뉴 표시
            show_pc_status_change_menu(selected_pc);
        } else if (key == 27) { // ESC - 종료
            return -1;
        } else if (key >= '1' && key <= '9') {
            // 숫자 직접 입력으로 열 선택
            int col = key - '0';
            int row = pc_number_to_row(selected_pc);
            int new_pc = row * SEAT_COLS + col;
            if (new_pc >= 1 && new_pc <= TOTAL_SEATS) {
                selected_pc = new_pc;
            }
        } else if (key == 'a' || key == 'A') {
            selected_pc = 1 + pc_number_to_col(selected_pc);
        } else if (key == 'b' || key == 'B') {
            selected_pc = 10 + pc_number_to_col(selected_pc);
        } else if (key == 'c' || key == 'C') {
            selected_pc = 19 + pc_number_to_col(selected_pc);
        }
    }
    
    return -1;
}

// PC 상태 변경 메뉴
void show_pc_status_change_menu(int pc_number) {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        🔄 PC %d 상태 변경 🔄                               ║\n", pc_number);
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    PC* pc = find_pc(pc_number);
    if (pc == NULL) {
        show_error_message("해당 PC를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    printf("  ");
    set_color(COLOR_BRIGHT_CYAN);
    printf("현재 상태: ");
    int color = get_seat_color(pc_number);
    set_color(color);
    printf("%s\n\n", pc->status);
    reset_color();
    
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  새로운 상태를 선택하세요:\n");
    reset_color();
    set_color(COLOR_BRIGHT_GREEN);
    printf("    1. Available (사용 가능)\n");
    set_color(COLOR_BRIGHT_RED);
    printf("    2. In Use (사용 중)\n");
    set_color(COLOR_YELLOW);
    printf("    3. Maintenance (점검 중)\n");
    reset_color();
    set_color(COLOR_BRIGHT_CYAN);
    printf("    4. 취소\n");
    reset_color();
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("선택 (1-4): ");
    reset_color();
    
    int choice;
    scanf("%d", &choice);
    while(getchar() != '\n');
    
    const char* new_status;
    switch (choice) {
        case 1:
            new_status = PC_STATUS_AVAILABLE;
            break;
        case 2:
            new_status = PC_STATUS_IN_USE;
            break;
        case 3:
            new_status = PC_STATUS_MAINTENANCE;
            break;
        case 4:
            return;
        default:
            show_error_message("잘못된 선택입니다.");
            pause_for_user();
            return;
    }
    
    if (update_pc_status(pc_number, new_status)) {
        show_success_message("PC 상태가 성공적으로 변경되었습니다.");
    } else {
        show_error_message("PC 상태 변경에 실패했습니다.");
    }
    pause_for_user();
}

// 내 좌석 정보 보기
void show_my_seat_info() {
    if (current_customer_id == -1) {
        show_error_message("로그인이 필요합니다.");
        pause_for_user();
        return;
    }
    
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        ⏰ 내 좌석 및 시간 정보 ⏰                         ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    // 현재 사용 중인 이용권 찾기
    int found = 0;
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].customer_id == current_customer_id &&
            strcmp(usages[i].status, TICKET_STATUS_ACTIVE) == 0 &&
            usages[i].pc_number > 0) {
            
            int pc_num = usages[i].pc_number;
            
            int index = search_pc_by_number(pc_num);
            if (index != -1) {
                PC* pc = &pcs[index];
                
                // 좌석 정보 박스
                set_color(COLOR_BRIGHT_CYAN);
                printf("  ┌─────────────────────────────────────────────────────────────┐\n");
                printf("  │                      💺 좌석 정보                           │\n");
                printf("  ├─────────────────────────────────────────────────────────────┤\n");
                reset_color();
                
                set_color(COLOR_BRIGHT_GREEN);
                printf("  │  좌석 번호: %d번                                            │\n", pc_num);
                reset_color();
                printf("  │  좌석 상태: ");
                set_color(COLOR_BRIGHT_GREEN);
                printf("사용 중                                         │\n");
                reset_color();
                
                set_color(COLOR_BRIGHT_CYAN);
                printf("  └─────────────────────────────────────────────────────────────┘\n");
                reset_color();
                
                printf("\n");
                
                // 시간 정보 박스
                set_color(COLOR_BRIGHT_CYAN);
                printf("  ┌─────────────────────────────────────────────────────────────┐\n");
                printf("  │                      ⏰ 시간 정보                           │\n");
                printf("  ├─────────────────────────────────────────────────────────────┤\n");
                reset_color();
                
                printf("  │  구매 시간: %d시간                                           │\n", 
                       usages[i].purchased_hours);
                
                // 남은 시간 강조 표시
                printf("  │  ");
                if (usages[i].remaining_hours <= 1) {
                    set_color(COLOR_BRIGHT_RED);
                    printf("남은 시간: %d시간 ⚠️  (시간이 부족합니다!)", usages[i].remaining_hours);
                } else if (usages[i].remaining_hours <= 2) {
                    set_color(COLOR_BRIGHT_YELLOW);
                    printf("남은 시간: %d시간 ⚠️  (곧 종료됩니다)", usages[i].remaining_hours);
                } else {
                    set_color(COLOR_BRIGHT_GREEN);
                    printf("남은 시간: %d시간 ✓", usages[i].remaining_hours);
                }
                reset_color();
                
                // 남은 시간을 분 단위로도 표시
                int remaining_minutes = pcs[index].remaining_minutes;
                if (remaining_minutes > 0) {
                    int hours = remaining_minutes / 60;
                    int minutes = remaining_minutes % 60;
                    printf("                       │\n  │           (%d시간 %d분)", hours, minutes);
                }
                
                printf("                                       │\n");
                printf("  │  결제 금액: %d원                                          │\n", 
                       usages[i].price);
                
                set_color(COLOR_BRIGHT_CYAN);
                printf("  └─────────────────────────────────────────────────────────────┘\n");
                reset_color();
                
                // 추가 안내
                printf("\n");
                set_color(COLOR_BRIGHT_CYAN);
                printf("  ℹ️  ");
                reset_color();
                printf("시간이 부족하면 ");
                set_color(COLOR_BRIGHT_YELLOW);
                printf("'시간 관리 → 시간 연장'");
                reset_color();
                printf(" 메뉴를 이용하세요.\n");
                
                found = 1;
                break;
            }
        }
    }
    
    if (!found) {
        set_color(COLOR_YELLOW);
        printf("  ⚠ 현재 사용 중인 좌석이 없습니다.\n");
        reset_color();
        printf("\n");
        set_color(COLOR_BRIGHT_CYAN);
        printf("  💡 ");
        reset_color();
        printf("좌석을 사용하려면:\n");
        printf("     1. '이용권 구매' 메뉴에서 이용권을 구매하세요\n");
        printf("     2. 'PC 사용 시작' 메뉴에서 좌석을 선택하세요\n");
    }
    
    printf("\n");
    pause_for_user();
}

// 키오스크 메인 화면
void show_kiosk_main() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                       🎮 PC방 키오스크 시스템 🎮                          ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     🎫  1. 이용권 구매                                                    ║\n");
    printf("  ║     ▶️  2. 좌석 선택 및 사용 시작                                         ║\n");
    printf("  ║     ⏹️  3. 좌석 사용 종료                                                 ║\n");
    printf("  ║     🖥️  4. 내 좌석 정보                                                   ║\n");
    printf("  ║     👤  5. 내 정보 관리                                                   ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_RED);
    printf("  ║     🚪  6. 로그아웃                                                       ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("메뉴 선택 (1-6): ");
    reset_color();
}

// 내 정보 관리 메뉴
void show_my_info_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                         👤 내 정보 관리 👤                                ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     📋  1. 내 정보 조회                                                   ║\n");
    printf("  ║     ✏️  2. 내 정보 수정                                                   ║\n");
    printf("  ║     ⏱️  3. PC 사용 시간 조회                                              ║\n");
    printf("  ║     ❌  4. 회원 탈퇴                                                      ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║     🔙  5. 뒤로 가기                                                      ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("메뉴 선택 (1-5): ");
    reset_color();
}

// 내 정보 조회 (키오스크용)
void view_my_info() {
    if (current_customer_id == -1) {
        show_error_message("로그인이 필요합니다.");
        pause_for_user();
        return;
    }
    
    get_customer_stats(current_customer_id);
}

// 내 정보 수정 (키오스크용)
void edit_my_info() {
    if (current_customer_id == -1) {
        show_error_message("로그인이 필요합니다.");
        pause_for_user();
        return;
    }
    
    Customer* customer = find_customer(current_customer_id);
    if (customer == NULL) {
        show_error_message("고객 정보를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        ✏️  내 정보 수정 ✏️                                ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  현재 정보:\n");
    reset_color();
    printf("  이름: %s\n", customer->name);
    printf("  전화번호: %s\n", customer->phone);
    
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    
    printf("\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  새로운 정보를 입력하세요:\n");
    reset_color();
    
    set_color(COLOR_WHITE);
    printf("  이름 [%s] : ", customer->name);
    reset_color();
    if (scanf("%s", name) != 1) {
        strcpy(name, customer->name);
    }
    while(getchar() != '\n');
    
    set_color(COLOR_WHITE);
    printf("  전화번호 [%s] : ", customer->phone);
    reset_color();
    if (scanf("%s", phone) != 1) {
        strcpy(phone, customer->phone);
    }
    while(getchar() != '\n');
    
    update_customer(current_customer_id, name, phone);
    pause_for_user();
}

// PC 사용 시간 조회
void view_my_usage_time() {
    if (current_customer_id == -1) {
        show_error_message("로그인이 필요합니다.");
        pause_for_user();
        return;
    }
    
    Customer* customer = find_customer(current_customer_id);
    if (customer == NULL) {
        show_error_message("고객 정보를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                      ⏱️  PC 사용 시간 조회 ⏱️                             ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    printf("  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("[ %s님의 사용 시간 정보 ]\n", customer->name);
    reset_color();
    printf("\n");
    
    int total_minutes = customer->total_usage_time;
    int hours = total_minutes / 60;
    int minutes = total_minutes % 60;
    
    printf("  총 사용 시간: %d시간 %d분 (%d분)\n", hours, minutes, total_minutes);
    
    printf("\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ════════════════════════════════════════════════════════════\n");
    reset_color();
    
    // 현재 활성 이용권 조회
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("[ 현재 활성 이용권 ]\n");
    reset_color();
    printf("\n");
    
    int active_found = 0;
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].customer_id == current_customer_id &&
            strcmp(usages[i].status, TICKET_STATUS_ACTIVE) == 0) {
            
            printf("  이용권 ID: %d\n", usages[i].ticket_id);
            printf("  PC 번호: %d번\n", usages[i].pc_number);
            printf("  구매 시간: %d시간\n", usages[i].purchased_hours);
            printf("  남은 시간: %d시간\n", usages[i].remaining_hours);
            printf("  결제 금액: %d원\n", usages[i].price);
            printf("\n");
            active_found = 1;
        }
    }
    
    if (!active_found) {
        set_color(COLOR_YELLOW);
        printf("  ⚠ 현재 활성 이용권이 없습니다.\n");
        reset_color();
    }
    
    printf("\n");
    pause_for_user();
}

// 회원 탈퇴 (키오스크용)
void delete_my_account() {
    if (current_customer_id == -1) {
        show_error_message("로그인이 필요합니다.");
        pause_for_user();
        return;
    }
    
    Customer* customer = find_customer(current_customer_id);
    if (customer == NULL) {
        show_error_message("고객 정보를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_RED);
    printf("  ║                          ❌ 회원 탈퇴 ❌                                  ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ⚠️  경고: 회원 탈퇴 시 모든 정보가 삭제됩니다!\n");
    reset_color();
    printf("\n");
    
    printf("  탈퇴할 회원 정보:\n");
    printf("  이름: %s\n", customer->name);
    printf("  전화번호: %s\n", customer->phone);
    printf("  총 사용시간: %d분\n", customer->total_usage_time);
    printf("\n");
    
    set_color(COLOR_BRIGHT_RED);
    printf("  정말로 회원 탈퇴하시겠습니까? (y/n): ");
    reset_color();
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    
    if (confirm == 'y' || confirm == 'Y') {
        int customer_id = current_customer_id;
        current_user_type = 0;
        current_customer_id = -1;
        
        if (delete_customer(customer_id)) {
            show_success_message("회원 탈퇴가 완료되었습니다.");
        }
    } else {
        show_message("회원 탈퇴가 취소되었습니다.");
    }
    pause_for_user();
}

