#include "../include/common.h"
#include "ui.h"
#include "kiosk_ui.h"
#include "utils.h"
#include "pc_management.h"
#include "customer_management.h"
#include "time_management.h"
#include "sales_management.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

// Function declarations
void handle_pc_management();
void handle_customer_management();
void handle_time_management();
void handle_sales_management();
void handle_admin_menu_choice(int choice);
void handle_customer_menu_choice(int choice);
void handle_my_info_menu();
void show_my_info();

// 메뉴 선택 처리 함수
void handle_menu_choice(int choice) {
    switch (choice) {
        case 1:
            handle_pc_management();
            break;
        case 2:
            handle_customer_management();
            break;
        case 3:
            handle_time_management();
            break;
        case 4:
            handle_sales_management();
            break;
        case 5:
            printf("Exiting program...\n");
            cleanup_system();
            exit(0);
            break;
        default:
            show_error_message("Invalid menu selection. Please enter a number between 1-5.");
            pause_for_user();
            break;
    }
}

// PC 관리 처리 (PC 좌석 배치도 및 상태 변경)
void handle_pc_management() {
    select_seat_for_admin();
}

// 고객 관리 처리
void handle_customer_management() {
    int choice;
    do {
        show_customer_menu();
        choice = get_user_choice();
        
        switch (choice) {
            case 1:
                list_customers();
                break;
            case 2:
                register_new_customer();
                break;
            case 3:
                edit_customer_info();
                break;
            case 4:
                delete_customer_ui();
                break;
            case 5:
                search_customer();
                break;
            case 6:
                show_customer_statistics();
                break;
            case 7:
                return; // 메인 메뉴로 돌아가기
            default:
                show_error_message("Invalid menu selection.");
                pause_for_user();
                break;
        }
    } while (choice != 7);
}

// 시간 관리 처리
void handle_time_management() {
    int choice;
    do {
        show_time_menu();
        choice = get_user_choice();
        
        switch (choice) {
            case 1:
                display_active_tickets();
                break;
            case 2:
                purchase_time_ticket_ui();
                break;
            case 3:
                start_pc_session_ui();
                break;
            case 4:
                end_pc_session_ui();
                break;
            case 5:
                extend_time_ui();
                break;
            case 6:
                refund_time_ui();
                break;
            case 7:
                display_ticket_history();
                break;
            case 8:
                return; // 메인 메뉴로 돌아가기
            default:
                show_error_message("Invalid menu selection.");
                pause_for_user();
                break;
        }
    } while (choice != 8);
}

// 매출 관리 처리
void handle_sales_management() {
    int choice;
    do {
        show_sales_menu();
        choice = get_user_choice();
        
        switch (choice) {
            case 1:
                display_daily_sales();
                break;
            case 2:
                display_monthly_sales();
                break;
            case 3:
                display_pc_sales();
                break;
            case 4:
                display_customer_sales();
                break;
            case 5:
                generate_sales_report();
                break;
            case 6:
                return; // 메인 메뉴로 돌아가기
            default:
                show_error_message("Invalid menu selection.");
                pause_for_user();
                break;
        }
    } while (choice != 6);
}


// 관리자 메뉴 선택 처리
void handle_admin_menu_choice(int choice) {
    switch (choice) {
        case 1:
            handle_pc_management();
            break;
        case 2:
            handle_customer_management();
            break;
        case 3:
            handle_time_management();
            break;
        case 4:
            handle_sales_management();
            break;
        case 5:
            current_user_type = 0;
            current_customer_id = -1;
            show_success_message("로그아웃 되었습니다.");
            pause_for_user();
            break;
        default:
            show_error_message("잘못된 메뉴 선택입니다.");
            pause_for_user();
            break;
    }
}

// 내 정보 관리 메뉴 처리
void handle_my_info_menu() {
    int choice;
    do {
        show_my_info_menu();
        choice = get_user_choice();
        
        switch (choice) {
            case 1: // 내 정보 조회
                view_my_info();
                break;
            case 2: // 내 정보 수정
                edit_my_info();
                break;
            case 3: // PC 사용 시간 조회
                view_my_usage_time();
                break;
            case 4: // 회원 탈퇴
                delete_my_account();
                if (current_user_type == 0) {
                    return; // 탈퇴 완료 시 로그아웃 상태가 되므로 메뉴 종료
                }
                break;
            case 5: // 뒤로 가기
                return;
            default:
                show_error_message("잘못된 메뉴 선택입니다.");
                pause_for_user();
                break;
        }
    } while (choice != 5);
}

// 사용자 메뉴 선택 처리 (키오스크 방식)
void handle_customer_menu_choice(int choice) {
    switch (choice) {
        case 1: // 이용권 구매
            purchase_time_ticket_kiosk();
            break;
        case 2: { // 좌석 선택 및 사용 시작
            int selected_seat = select_seat_interactive();
            if (selected_seat != -1) {
                start_pc_session_for_seat(selected_seat);
            }
            break;
        }
        case 3: // 좌석 사용 종료
            end_pc_session_for_customer();
            break;
        case 4: // 내 좌석 정보
            show_my_seat_info();
            break;
        case 5: // 내 정보 관리
            handle_my_info_menu();
            break;
        case 6: // 로그아웃
            current_user_type = 0;
            current_customer_id = -1;
            show_success_message("로그아웃 되었습니다.");
            pause_for_user();
            break;
        default:
            show_error_message("잘못된 메뉴 선택입니다.");
            pause_for_user();
            break;
    }
}

// 내 정보 보기
void show_my_info() {
    if (current_customer_id == -1) {
        show_error_message("로그인 정보가 없습니다.");
        pause_for_user();
        return;
    }
    get_customer_stats(current_customer_id);
}

// 메인 함수
int main() {
    // 콘솔 한글 지원 설정
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    // 프로그램 초기화
    initialize_system();
    
    // 환영 메시지 표시
    show_welcome_message();
    
    // 메인 루프
    int choice;
    while (1) {
        // 로그인 상태가 아니면 로그인 메뉴 표시
        if (current_user_type == 0) {
            show_login_menu();
            choice = get_user_choice();
            
            switch (choice) {
                case 1: // 관리자 로그인
                    if (login_as_admin()) {
                        current_user_type = USER_TYPE_ADMIN;
                    }
                    break;
                case 2: // 사용자 로그인
                    current_customer_id = login_as_customer();
                    if (current_customer_id != -1) {
                        current_user_type = USER_TYPE_CUSTOMER;
                    }
                    break;
                case 3: // 종료
                    printf("프로그램을 종료합니다...\n");
                    cleanup_system();
                    exit(0);
                    break;
                default:
                    show_error_message("잘못된 선택입니다.");
                    pause_for_user();
                    break;
            }
        }
        // 관리자로 로그인한 경우
        else if (current_user_type == USER_TYPE_ADMIN) {
            show_admin_main_menu();
            choice = get_user_choice();
            handle_admin_menu_choice(choice);
        }
        // 사용자로 로그인한 경우 (키오스크 모드)
        else if (current_user_type == USER_TYPE_CUSTOMER) {
            show_kiosk_main();
            choice = get_user_choice();
            handle_customer_menu_choice(choice);
        }
    }
    
    return 0;
}

