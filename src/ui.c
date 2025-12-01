#include "ui.h"
#include "customer_management.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// 콘솔 핸들
static HANDLE hConsole = NULL;

// 색상 설정 함수
void set_color(int color) {
    if (hConsole == NULL) {
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    }
    SetConsoleTextAttribute(hConsole, color);
}

// 색상 초기화
void reset_color() {
    set_color(COLOR_WHITE);
}

// 화면 지우기
void clear_screen() {
    system("cls");
}

// 가로선 그리기
void draw_horizontal_line(int width, char left, char middle, char right) {
    printf("%c", left);
    for (int i = 0; i < width - 2; i++) {
        printf("%c", middle);
    }
    printf("%c\n", right);
}

// 중앙 정렬 출력
void print_centered(const char* text, int width) {
    int text_len = strlen(text);
    int padding = (width - text_len - 2) / 2;
    
    printf("│");
    for (int i = 0; i < padding; i++) printf(" ");
    printf("%s", text);
    for (int i = 0; i < width - text_len - padding - 2; i++) printf(" ");
    printf("│\n");
}

// 헤더 출력
void print_header(const char* title) {
    int width = 80;
    
    set_color(COLOR_BRIGHT_CYAN);
    draw_horizontal_line(width, '╔', '═', '╗');
    
    set_color(COLOR_BRIGHT_YELLOW);
    print_centered(title, width);
    
    set_color(COLOR_BRIGHT_CYAN);
    draw_horizontal_line(width, '╚', '═', '╝');
    reset_color();
}

// 환영 메시지 표시
void show_welcome_message() {
    clear_screen();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("\n");
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    printf("  ║                                                                           ║\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║              ██████╗  ██████╗    ██████╗ █████╗ ███████╗███████╗          ║\n");
    printf("  ║              ██╔══██╗██╔════╝   ██╔════╝██╔══██╗██╔════╝██╔════╝          ║\n");
    printf("  ║              ██████╔╝██║        ██║     ███████║█████╗  █████╗            ║\n");
    printf("  ║              ██╔═══╝ ██║        ██║     ██╔══██║██╔══╝  ██╔══╝            ║\n");
    printf("  ║              ██║     ╚██████╗   ╚██████╗██║  ██║██║     ███████╗          ║\n");
    printf("  ║              ╚═╝      ╚═════╝    ╚═════╝╚═╝  ╚═╝╚═╝     ╚══════╝          ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║                            🎮 현호네 PC방 🎮                              ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    set_color(COLOR_WHITE);
    printf("  ║          PC방의 모든 업무를 효율적으로 관리하는 통합 솔루션               ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_WHITE);
    printf("            시스템을 시작합니다...\n");
    reset_color();
    
    pause_for_user();
}

// 로그인 메뉴 표시
void show_login_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                          🔐 로그인 메뉴 🔐                                ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     ➤  1. 관리자 로그인                                                   ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_BLUE);
    printf("  ║     ➤  2. 사용자 로그인                                                   ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_RED);
    printf("  ║     ➤  3. 프로그램 종료                                                   ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("선택 (1-3): ");
    reset_color();
}

// 관리자 로그인
int login_as_admin() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                       👨‍💼 관리자 로그인 👨‍💼                                 ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    char password[50];
    set_color(COLOR_WHITE);
    printf("  비밀번호: ");
    reset_color();
    
    int i = 0;
    char ch;
    while (1) {
        ch = _getch();
        if (ch == 13) { // Enter 키
            password[i] = '\0';
            break;
        } else if (ch == 8) { // Backspace
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < 49) {
            password[i++] = ch;
            set_color(COLOR_BRIGHT_YELLOW);
            printf("*");
            reset_color();
        }
    }
    printf("\n\n");
    
    if (strcmp(password, DEFAULT_ADMIN_PASSWORD) == 0) {
        show_success_message("관리자 로그인 성공!");
        pause_for_user();
        return 1;
    } else {
        show_error_message("비밀번호가 올바르지 않습니다.");
        pause_for_user();
        return 0;
    }
}

// 사용자 로그인
int login_as_customer() {
    while (1) {
        clear_screen();
        printf("\n");
        
        set_color(COLOR_BRIGHT_CYAN);
        printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
        set_color(COLOR_BRIGHT_YELLOW);
        printf("  ║                        👤 사용자 로그인 👤                                ║\n");
        set_color(COLOR_BRIGHT_CYAN);
        printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
        reset_color();
        printf("\n");
        
        char login_id[MAX_NAME_LENGTH];
        char password[MAX_NAME_LENGTH];
        
        set_color(COLOR_WHITE);
        printf("  아이디 : ");
        reset_color();
        
        // 아이디 입력 (_getch 사용하여 같은 줄에 입력)
        int i = 0;
        char ch;
        while (1) {
            ch = _getch();
            if (ch == 13) { // Enter 키
                login_id[i] = '\0';
                break;
            } else if (ch == 8) { // Backspace
                if (i > 0) {
                    i--;
                    printf("\b \b");
                }
            } else if (i < MAX_NAME_LENGTH - 1 && ch >= 32 && ch <= 126) {
                login_id[i++] = ch;
                printf("%c", ch);
            }
        }
        printf("\n");
        
        set_color(COLOR_WHITE);
        printf("  비밀번호 : ");
        reset_color();
        
        // 비밀번호 입력
        i = 0;
        while (1) {
            ch = _getch();
            if (ch == 13) { // Enter 키
                password[i] = '\0';
                break;
            } else if (ch == 8) { // Backspace
                if (i > 0) {
                    i--;
                    printf("\b \b");
                }
            } else if (i < MAX_NAME_LENGTH - 1 && ch >= 32 && ch <= 126) {
                password[i++] = ch;
                set_color(COLOR_BRIGHT_YELLOW);
                printf("*");
                reset_color();
            }
        }
        printf("\n");
        
        // 로그인 ID로 고객 검색
        int customer_index = search_customer_by_login_id(login_id);
        if (customer_index != -1) {
            // 비밀번호 확인
            if (strcmp(customers[customer_index].password, password) == 0) {
                printf("\n");
                set_color(COLOR_BRIGHT_GREEN);
                printf("  ✓ 환영합니다, %s님!\n", customers[customer_index].name);
                reset_color();
                pause_for_user();
                return customers[customer_index].customer_id;
            } else {
                show_error_message("비밀번호가 올바르지 않습니다.");
                printf("\n");
                set_color(COLOR_BRIGHT_CYAN);
                printf("  1. 다시 시도\n");
                printf("  2. 비밀번호 찾기\n");
                printf("  3. 뒤로 가기\n");
                reset_color();
                printf("\n  ");
                set_color(COLOR_BRIGHT_YELLOW);
                printf("선택 (1-3): ");
                reset_color();
                int choice = get_user_choice();
                while(getchar() != '\n'); // 버퍼 비우기
                
                if (choice == 2) {
                    find_password();
                } else if (choice == 3) {
                    return -1;
                }
                // choice == 1이면 while 루프로 다시 로그인 화면으로
                continue;
            }
        }
        
        // 등록되지 않은 사용자
        printf("\n");
        set_color(COLOR_YELLOW);
        printf("  ⚠ 등록되지 않은 아이디입니다.\n");
        reset_color();
        printf("\n");
        set_color(COLOR_BRIGHT_CYAN);
        printf("  1. 신규 회원 가입\n");
        printf("  2. 뒤로 가기\n");
        reset_color();
        printf("\n  ");
        set_color(COLOR_BRIGHT_YELLOW);
        printf("선택 (1-2): ");
        reset_color();
        
        int choice = get_user_choice();
        while(getchar() != '\n'); // 버퍼 비우기
        
        if (choice == 1) {
            return register_new_customer_for_login(login_id, password);
        } else if (choice == 2) {
            return -1;
        }
    }
}

// 관리자용 메인 메뉴
void show_admin_main_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                  👨‍💼 PC방 관리 시스템 [관리자] 👨‍💼                          ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     🖥️  1. PC 좌석 배치도 보기                                            ║\n");
    printf("  ║     👥  2. 고객 관리                                                      ║\n");
    printf("  ║     ⏰  3. 시간 관리                                                      ║\n");
    printf("  ║     💰  4. 매출 조회                                                      ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_RED);
    printf("  ║     🚪  5. 로그아웃                                                       ║\n");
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

// 사용자용 메인 메뉴
void show_customer_main_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                    👤 PC방 관리 시스템 [사용자] 👤                         ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     🎫  1. 이용권 구매                                                   ║\n");
    printf("  ║     ▶️  2. 좌석 선택 및 사용 시작                                       ║\n");
    printf("  ║     ⏹️  3. 좌석 사용 종료                                               ║\n");
    printf("  ║     ⏰  4. 내 좌석 및 남은 시간 확인                                    ║\n");
    printf("  ║     👤  5. 내 정보 관리                                                  ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_RED);
    printf("  ║     🚪  6. 로그아웃                                                      ║\n");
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

// PC 관리 메뉴

// 고객 관리 메뉴
void show_customer_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                         👥 고객 관리 👥                                   ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     📋  1. 고객 목록 조회                                                 ║\n");
    printf("  ║     ➕  2. 고객 등록                                                      ║\n");
    printf("  ║     ✏️  3. 고객 정보 수정                                                 ║\n");
    printf("  ║     ❌  4. 고객 삭제                                                      ║\n");
    printf("  ║     🔍  5. 고객 검색                                                      ║\n");
    printf("  ║     📊  6. 고객 통계 조회                                                 ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║     🔙  7. 메인 메뉴로 돌아가기                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("메뉴 선택 (1-7): ");
    reset_color();
}

// 시간 관리 메뉴
void show_time_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                         ⏰ 시간 관리 ⏰                                   ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     📋  1. 활성 이용권 조회                                               ║\n");
    printf("  ║     🎫  2. 이용권 구매                                                    ║\n");
    printf("  ║     ▶️  3. PC 사용 시작                                                   ║\n");
    printf("  ║     ⏹️  4. PC 사용 종료                                                   ║\n");
    printf("  ║     ⏱️  5. 시간 연장                                                      ║\n");
    printf("  ║     💸  6. 시간 환불                                                      ║\n");
    printf("  ║     📜  7. 이용권 이력 조회                                               ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║     🔙  8. 메인 메뉴로 돌아가기                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ║                                                                           ║\n");
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("메뉴 선택 (1-8): ");
    reset_color();
}

// 매출 조회 메뉴
void show_sales_menu() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                         💰 매출 조회 💰                                   ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╠═══════════════════════════════════════════════════════════════════════════╣\n");
    printf("  ║                                                                           ║\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ║     📅  1. 일일 매출 조회                                                 ║\n");
    printf("  ║     📆  2. 월간 매출 조회                                                 ║\n");
    printf("  ║     🖥️  3. PC별 매출 조회                                                 ║\n");
    printf("  ║     👥  4. 고객별 매출 조회                                               ║\n");
    printf("  ║     📊  5. 매출 통계 리포트                                               ║\n");
    reset_color();
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║     🔙  6. 메인 메뉴로 돌아가기                                           ║\n");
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

// 시스템 설정 메뉴

// PC 목록 표시
void display_pc_list() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                            📋 PC 목록 📋                                   ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ┌─────┬────────────┬──────────┬──────────┐\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  │ PC  │   상태     │ 사용자ID │ 남은시간 │\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ├─────┼────────────┼──────────┼──────────┤\n");
    reset_color();
    
    for (int i = 0; i < pc_count; i++) {
        // 상태에 따라 색상 변경
        if (strcmp(pcs[i].status, "Available") == 0) {
            set_color(COLOR_BRIGHT_GREEN);
        } else if (strcmp(pcs[i].status, "In Use") == 0) {
            set_color(COLOR_BRIGHT_RED);
        } else {
            set_color(COLOR_YELLOW);
        }
        
        // 사용자 ID 표시 (-1이면 "없음")
        char user_str[10];
        if (pcs[i].current_user_id == -1) {
            strcpy(user_str, "-");
        } else {
            sprintf(user_str, "%d", pcs[i].current_user_id);
        }
        
        // 남은 시간 표시 (분을 시:분 형식으로)
        char time_str[10];
        if (pcs[i].remaining_minutes == 0) {
            strcpy(time_str, "-");
        } else {
            int hours = pcs[i].remaining_minutes / 60;
            int minutes = pcs[i].remaining_minutes % 60;
            sprintf(time_str, "%d:%02d", hours, minutes);
        }
        
        printf("  │ %-3d │ %-10s │ %8s │ %8s │\n",
               pcs[i].pc_number,
               pcs[i].status,
               user_str,
               time_str);
    }
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  └─────┴────────────┴──────────┴──────────┘\n");
    reset_color();
    
    printf("\n");
    set_color(COLOR_BRIGHT_WHITE);
    printf("  총 PC 수: %d대\n", pc_count);
    reset_color();
    
    pause_for_user();
}

// 고객 목록 표시
void display_customer_list() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                           📋 고객 목록 📋                                  ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ┌─────┬─────────────┬─────────────┬────────────┐\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  │ ID  │    이름     │  전화번호   │ 총사용시간 │\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ├─────┼─────────────┼─────────────┼────────────┤\n");
    reset_color();
    
    for (int i = 0; i < customer_count; i++) {
        set_color(COLOR_BRIGHT_GREEN);
        
        printf("  │ %-3d │ %-11s │ %-11s │ %7d분 │\n",
               customers[i].customer_id,
               customers[i].name,
               customers[i].phone,
               customers[i].total_usage_time);
    }
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  └─────┴─────────────┴─────────────┴────────────┘\n");
    reset_color();
    
    printf("\n");
    set_color(COLOR_BRIGHT_WHITE);
    printf("  총 고객 수: %d명\n", customer_count);
    reset_color();
    
    pause_for_user();
}

// 메시지 표시 함수들
void show_message(const char* message) {
    printf("\n  ");
    set_color(COLOR_WHITE);
    printf("ℹ️  %s\n", message);
    reset_color();
}

void show_error_message(const char* error) {
    printf("\n  ");
    set_color(COLOR_BRIGHT_RED);
    printf("❌ 오류: %s\n", error);
    reset_color();
}

void show_success_message(const char* message) {
    printf("\n  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("✓ 성공: %s\n", message);
    reset_color();
}

void show_loading_message(const char* message) {
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("⏳ %s", message);
    reset_color();
    fflush(stdout);
}

void show_info_message(const char* message) {
    printf("\n  ");
    set_color(COLOR_BRIGHT_CYAN);
    printf("💡 %s\n", message);
    reset_color();
}

// 사용자 입력 대기
void pause_for_user() {
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("계속하려면 아무 키나 누르세요...");
    reset_color();
    _getch();
}

// 사용자 선택 입력
int get_user_choice() {
    int choice;
    scanf("%d", &choice);
    while(getchar() != '\n');  // 입력 버퍼 비우기
    return choice;
}

// 사용자 문자열 입력
char* get_user_input(const char* prompt) {
    static char input[256];
    set_color(COLOR_WHITE);
    printf("  %s: ", prompt);
    reset_color();
    fflush(stdin);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // 개행 문자 제거
    return input;
}

// 사용자 숫자 입력
int get_user_number(const char* prompt) {
    int number;
    set_color(COLOR_WHITE);
    printf("  %s: ", prompt);
    reset_color();
    scanf("%d", &number);
    while(getchar() != '\n');  // 입력 버퍼 비우기
    return number;
}

// Enter 키 대기
void wait_for_enter() {
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("Enter 키를 눌러 계속하세요...");
    reset_color();
    getchar();
    getchar();
}

// 로그인용 회원가입 함수
int register_new_customer_for_login(const char* login_id, const char* password) {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                         📝 회원가입 📝                                    ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    char name[MAX_NAME_LENGTH];
    char gender[10];
    char phone[MAX_PHONE_LENGTH];
    char buffer[MAX_NAME_LENGTH * 2];
    
    set_color(COLOR_WHITE);
    printf("  이름 : ");
    reset_color();
    scanf("%s", name);
    while(getchar() != '\n'); // 버퍼 비우기
    
    set_color(COLOR_WHITE);
    printf("  성별 (남성/여성) : ");
    reset_color();
    scanf("%s", gender);
    while(getchar() != '\n'); // 버퍼 비우기
    
    set_color(COLOR_WHITE);
    printf("  전화번호 : ");
    reset_color();
    scanf("%s", phone);
    while(getchar() != '\n'); // 버퍼 비우기
    
    if (register_customer_with_login(login_id, password, name, gender, phone)) {
        // 새로 등록된 고객의 ID 찾기
        int customer_index = search_customer_by_login_id(login_id);
        if (customer_index != -1) {
            printf("\n");
            show_success_message("회원가입이 완료되었습니다!");
            set_color(COLOR_BRIGHT_GREEN);
            printf("  환영합니다, %s님!\n", customers[customer_index].name);
            reset_color();
            pause_for_user();
            return customers[customer_index].customer_id;
        }
    }
    
    pause_for_user();
    return -1;
}

// PC 상태 표시
void display_pc_status() {
    display_pc_list();
}

// 비밀번호 찾기 함수
void find_password() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        🔑 비밀번호 찾기 🔑                                ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  본인 확인을 위해 정보를 입력해 주세요.\n");
    reset_color();
    printf("\n");
    
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    
    set_color(COLOR_WHITE);
    printf("  이름 : ");
    reset_color();
    scanf("%s", name);
    while(getchar() != '\n');
    
    set_color(COLOR_WHITE);
    printf("  전화번호 : ");
    reset_color();
    scanf("%s", phone);
    while(getchar() != '\n');
    
    // 이름과 전화번호로 고객 찾기
    int found_index = -1;
    for (int i = 0; i < customer_count; i++) {
        if (strcmp(customers[i].name, name) == 0 && 
            strcmp(customers[i].phone, phone) == 0) {
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) {
        printf("\n");
        show_error_message("일치하는 고객 정보를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    // 로그인 ID가 설정되지 않은 경우
    if (strlen(customers[found_index].login_id) == 0) {
        printf("\n");
        show_error_message("이 계정은 로그인 ID가 설정되지 않았습니다.");
        pause_for_user();
        return;
    }
    
    printf("\n");
    set_color(COLOR_BRIGHT_GREEN);
    printf("  ✓ 본인 확인이 완료되었습니다!\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ════════════════════════════════════════════════════════════\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  회원 정보\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ════════════════════════════════════════════════════════════\n");
    reset_color();
    printf("  아이디    : %s\n", customers[found_index].login_id);
    printf("  이름      : %s\n", customers[found_index].name);
    printf("  전화번호  : %s\n", customers[found_index].phone);
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ════════════════════════════════════════════════════════════\n");
    reset_color();
    printf("\n");
    
    // 비밀번호 재설정 옵션
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  1. 현재 비밀번호 확인\n");
    printf("  2. 비밀번호 재설정\n");
    printf("  3. 취소\n");
    reset_color();
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("선택 (1-3): ");
    reset_color();
    
    int choice = get_user_choice();
    
    switch (choice) {
        case 1:
            // 현재 비밀번호 확인
            printf("\n");
            set_color(COLOR_BRIGHT_CYAN);
            printf("  현재 비밀번호: ");
            set_color(COLOR_BRIGHT_YELLOW);
            printf("%s\n", customers[found_index].password);
            reset_color();
            break;
            
        case 2: {
            // 비밀번호 재설정
            char new_password[MAX_NAME_LENGTH];
            char confirm_password[MAX_NAME_LENGTH];
            
            printf("\n");
            set_color(COLOR_WHITE);
            printf("  새 비밀번호 : ");
            reset_color();
            
            // 새 비밀번호 입력 (_getch 사용)
            int i = 0;
            char ch;
            while (1) {
                ch = _getch();
                if (ch == 13) { // Enter 키
                    new_password[i] = '\0';
                    break;
                } else if (ch == 8) { // Backspace
                    if (i > 0) {
                        i--;
                        printf("\b \b");
                    }
                } else if (i < MAX_NAME_LENGTH - 1 && ch >= 32 && ch <= 126) {
                    new_password[i++] = ch;
                    set_color(COLOR_BRIGHT_YELLOW);
                    printf("*");
                    reset_color();
                }
            }
            printf("\n");
            
            set_color(COLOR_WHITE);
            printf("  비밀번호 확인 : ");
            reset_color();
            
            // 비밀번호 확인 입력
            i = 0;
            while (1) {
                ch = _getch();
                if (ch == 13) { // Enter 키
                    confirm_password[i] = '\0';
                    break;
                } else if (ch == 8) { // Backspace
                    if (i > 0) {
                        i--;
                        printf("\b \b");
                    }
                } else if (i < MAX_NAME_LENGTH - 1 && ch >= 32 && ch <= 126) {
                    confirm_password[i++] = ch;
                    set_color(COLOR_BRIGHT_YELLOW);
                    printf("*");
                    reset_color();
                }
            }
            printf("\n");
            
            // 비밀번호 일치 확인
            if (strcmp(new_password, confirm_password) != 0) {
                printf("\n");
                show_error_message("비밀번호가 일치하지 않습니다.");
            } else if (strlen(new_password) < 4) {
                printf("\n");
                show_error_message("비밀번호는 최소 4자 이상이어야 합니다.");
            } else {
                // 비밀번호 변경
                strcpy(customers[found_index].password, new_password);
                save_data_to_file();
                printf("\n");
                show_success_message("비밀번호가 성공적으로 변경되었습니다!");
            }
            break;
        }
        
        case 3:
            printf("\n");
            show_message("취소되었습니다.");
            break;
            
        default:
            printf("\n");
            show_error_message("잘못된 선택입니다.");
            break;
    }
    
    pause_for_user();
}

// 메인 메뉴 표시 (구형 - 호환성을 위해 유지)
void show_main_menu() {
    show_admin_main_menu();
}
