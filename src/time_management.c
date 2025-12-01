#include "time_management.h"
#include "ui.h"
#include "kiosk_ui.h"
#include "utils.h"
#include "pc_management.h"
#include "customer_management.h"
#include "sales_management.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 이용권 구매
int purchase_time_ticket(int customer_id, int pc_number, int hours) {
    // 고객 존재 확인
    if (find_customer(customer_id) == NULL) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        return 0;
    }
    
    // PC 번호가 지정된 경우에만 PC 검증
    if (pc_number > 0) {
        // PC 존재 확인
        PC* pc = get_pc_info(pc_number);
        if (pc == NULL) {
            show_error_message("존재하지 않는 PC 번호입니다.");
            return 0;
        }
        
        // PC 사용 가능 확인
        if (!is_pc_available(pc_number)) {
            show_error_message("사용할 수 없는 PC입니다.");
            return 0;
        }
    }
    
    // 시간 검증
    if (!validate_hours(hours)) {
        show_error_message("잘못된 시간입니다.");
        return 0;
    }
    
    if (ticket_count >= MAX_TIME_TICKETS) {
        show_error_message("이용권 개수가 최대 한도를 초과했습니다.");
        return 0;
    }
    
    // 이용권 생성
    Usage new_ticket;
    new_ticket.ticket_id = get_next_ticket_id();
    new_ticket.customer_id = customer_id;
    new_ticket.pc_number = pc_number;
    new_ticket.purchased_hours = hours;
    new_ticket.remaining_hours = hours;
    new_ticket.price = hours * 1000; // 시간당 1000원 고정
    new_ticket.start_time = 0;  // 아직 시작 안함
    strcpy(new_ticket.status, "구매완료");
    
    usages[ticket_count] = new_ticket;
    ticket_count++;
    
    // 매출 기록
    record_sale(customer_id, pc_number, new_ticket.price, PAYMENT_CASH);
    
    save_data_to_file();
    show_success_message("이용권이 성공적으로 구매되었습니다.");
    printf("이용권 ID: %d\n", new_ticket.ticket_id);
    printf("구매 시간: %d시간\n", hours);
    printf("금액: %d원\n", new_ticket.price);
    return 1;
}

// PC 사용 시작
int start_pc_session(int ticket_id) {
    int index = search_ticket_by_id(ticket_id);
    if (index == -1) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        return 0;
    }
    
    Usage* ticket = &usages[index];
    
    // 이용권 상태 확인
    if (strcmp(ticket->status, "구매완료") != 0) {
        show_error_message("사용할 수 없는 이용권입니다.");
        return 0;
    }
    
    // PC 번호 확인
    if (ticket->pc_number <= 0) {
        show_error_message("PC 번호가 지정되지 않았습니다.");
        return 0;
    }
    
    // PC 상태 확인
    if (!is_pc_available(ticket->pc_number)) {
        show_error_message("PC가 사용 불가능한 상태입니다.");
        return 0;
    }
    
    // 세션 시작
    ticket->start_time = get_current_time();
    strcpy(ticket->status, TICKET_STATUS_ACTIVE);
    
    // PC 상태 변경
    update_pc_status(ticket->pc_number, PC_STATUS_IN_USE);
    
    // PC에 사용자 정보 및 남은 시간 설정
    int pc_index = search_pc_by_number(ticket->pc_number);
    if (pc_index != -1) {
        pcs[pc_index].current_user_id = ticket->customer_id;
        pcs[pc_index].remaining_minutes = ticket->remaining_hours * 60;
    }
    
    save_data_to_file();
    show_success_message("PC 사용이 시작되었습니다.");
    printf("PC 번호: %d\n", ticket->pc_number);
    printf("남은 시간: %d시간\n", ticket->remaining_hours);
    return 1;
}

// PC 사용 종료
int end_pc_session(int ticket_id) {
    int index = search_ticket_by_id(ticket_id);
    if (index == -1) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        return 0;
    }
    
    Usage* ticket = &usages[index];
    
    // 이용권 상태 확인
    if (strcmp(ticket->status, TICKET_STATUS_ACTIVE) != 0) {
        show_error_message("활성화되지 않은 이용권입니다.");
        return 0;
    }
    
    // 사용 시간 계산
    time_t current_time = get_current_time();
    int used_minutes = (current_time - ticket->start_time) / 60;
    int used_hours = used_minutes / 60;
    if (used_minutes % 60 > 0) used_hours++; // 올림 처리
    
    // 남은 시간 계산
    int remaining_hours = ticket->remaining_hours - used_hours;
    if (remaining_hours < 0) remaining_hours = 0;
    
    // 세션 종료
    ticket->remaining_hours = remaining_hours;
    
    if (remaining_hours == 0) {
        strcpy(ticket->status, TICKET_STATUS_COMPLETED);
    } else {
        strcpy(ticket->status, "일시정지");
    }
    
    // PC 상태 변경
    update_pc_status(ticket->pc_number, PC_STATUS_AVAILABLE);
    
    // PC 사용자 정보 초기화
    int pc_index = search_pc_by_number(ticket->pc_number);
    if (pc_index != -1) {
        pcs[pc_index].current_user_id = -1;
        pcs[pc_index].remaining_minutes = 0;
    }
    
    // 고객 사용 정보 업데이트
    update_customer_usage(ticket->customer_id, used_minutes, 0);
    
    save_data_to_file();
    show_success_message("PC 사용이 종료되었습니다.");
    printf("사용 시간: %d분\n", used_minutes);
    printf("남은 시간: %d시간\n", remaining_hours);
    return 1;
}

// 시간 연장
int extend_time(int ticket_id, int additional_hours) {
    int index = search_ticket_by_id(ticket_id);
    if (index == -1) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        return 0;
    }
    
    Usage* ticket = &usages[index];
    PC* pc = get_pc_info(ticket->pc_number);
    
    if (pc == NULL) {
        show_error_message("PC 정보를 찾을 수 없습니다.");
        return 0;
    }
    
    // 시간 검증
    if (!validate_hours(additional_hours)) {
        show_error_message("잘못된 시간입니다.");
        return 0;
    }
    
    // 시간 연장
    ticket->remaining_hours += additional_hours;
    int additional_price = additional_hours * 1000; // 시간당 1000원 고정
    
    // PC 남은 시간 업데이트 (활성 상태인 경우)
    if (strcmp(ticket->status, TICKET_STATUS_ACTIVE) == 0) {
        int pc_index = search_pc_by_number(ticket->pc_number);
        if (pc_index != -1) {
            pcs[pc_index].remaining_minutes = ticket->remaining_hours * 60;
        }
    }
    
    // 매출 기록
    record_sale(ticket->customer_id, ticket->pc_number, additional_price, PAYMENT_CASH);
    
    save_data_to_file();
    show_success_message("시간이 연장되었습니다.");
    printf("추가 시간: %d시간\n", additional_hours);
    printf("추가 금액: %d원\n", additional_price);
    printf("총 남은 시간: %d시간\n", ticket->remaining_hours);
    return 1;
}

// 시간 환불
int refund_time(int ticket_id) {
    int index = search_ticket_by_id(ticket_id);
    if (index == -1) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        return 0;
    }
    
    Usage* ticket = &usages[index];
    
    // 환불 가능한 상태인지 확인
    if (strcmp(ticket->status, "구매완료") != 0 && strcmp(ticket->status, "일시정지") != 0) {
        show_error_message("환불할 수 없는 이용권입니다.");
        return 0;
    }
    
    // 환불 금액 계산 (사용한 시간 제외)
    int refund_amount = 0;
    if (ticket->remaining_hours > 0) {
        refund_amount = ticket->remaining_hours * 1000; // 시간당 1000원 고정
    }
    
    // 이용권 상태 변경
    strcpy(ticket->status, TICKET_STATUS_CANCELLED);
    ticket->remaining_hours = 0;
    
    if (refund_amount > 0) {
        // 환불 기록 (음수 금액으로 기록)
        record_sale(ticket->customer_id, ticket->pc_number, -refund_amount, PAYMENT_CASH);
    }
    
    save_data_to_file();
    show_success_message("시간이 환불되었습니다.");
    printf("환불 금액: %d원\n", refund_amount);
    return 1;
}

// 이용권 정보 조회
Usage* get_ticket_info(int ticket_id) {
    int index = search_ticket_by_id(ticket_id);
    if (index == -1) {
        return NULL;
    }
    return &usages[index];
}

// 활성 이용권 목록 표시
void display_active_tickets() {
    clear_screen();
    printf("============================================================\n");
    printf("                    활성 이용권 목록                        \n");
    printf("============================================================\n");
    printf("\n");
    printf("%-8s %-10s %-8s %-8s %-10s %-15s\n",
           "이용권ID", "고객ID", "PC번호", "남은시간", "상태", "시작시간");
    printf("------------------------------------------------------------\n");
    
    int active_count = 0;
    for (int i = 0; i < ticket_count; i++) {
        if (strcmp(usages[i].status, TICKET_STATUS_ACTIVE) == 0 ||
            strcmp(usages[i].status, "일시정지") == 0) {
            
            char start_time_str[50];
            if (usages[i].start_time > 0) {
                struct tm* time_info = localtime(&usages[i].start_time);
                strftime(start_time_str, sizeof(start_time_str), "%H:%M", time_info);
            } else {
                strcpy(start_time_str, "미시작");
            }
            
            printf("%-8d %-10d %-8d %-8d시간 %-10s %-15s\n",
                   usages[i].ticket_id,
                   usages[i].customer_id,
                   usages[i].pc_number,
                   usages[i].remaining_hours,
                   usages[i].status,
                   start_time_str);
            active_count++;
        }
    }
    
    if (active_count == 0) {
        printf("활성 이용권이 없습니다.\n");
    } else {
        printf("\n총 %d개의 활성 이용권이 있습니다.\n", active_count);
    }
    
    printf("\n");
    pause_for_user();
}

// 이용권 이력 표시
void display_ticket_history() {
    clear_screen();
    printf("============================================================\n");
    printf("                    이용권 이력                             \n");
    printf("============================================================\n");
    printf("\n");
    printf("%-8s %-10s %-8s %-8s %-8s %-10s %-15s\n",
           "이용권ID", "고객ID", "PC번호", "구매시간", "사용시간", "금액", "상태");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < ticket_count; i++) {
        int used_hours = usages[i].purchased_hours - usages[i].remaining_hours;
        
        printf("%-8d %-10d %-8d %-8d시간 %-8d시간 %-10d원 %-15s\n",
               usages[i].ticket_id,
               usages[i].customer_id,
               usages[i].pc_number,
               usages[i].purchased_hours,
               used_hours,
               usages[i].price,
               usages[i].status);
    }
    
    printf("\n총 %d개의 이용권이 있습니다.\n", ticket_count);
    printf("\n");
    pause_for_user();
}

// 남은 시간 계산
int calculate_remaining_time(int ticket_id) {
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) return -1;
    
    if (strcmp(ticket->status, TICKET_STATUS_ACTIVE) == 0) {
        time_t current_time = get_current_time();
        int used_minutes = (current_time - ticket->start_time) / 60;
        int used_hours = used_minutes / 60;
        if (used_minutes % 60 > 0) used_hours++;
        
        int remaining = ticket->remaining_hours - used_hours;
        return (remaining > 0) ? remaining : 0;
    }
    
    return ticket->remaining_hours;
}

// 사용한 시간 계산
int calculate_used_time(int ticket_id) {
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) return -1;
    
    return ticket->purchased_hours - ticket->remaining_hours;
}

// 시간 검증
int validate_hours(int hours) {
    return (hours > 0 && hours <= 24);
}

// 이용권 활성 상태 확인
int is_ticket_active(int ticket_id) {
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) return 0;
    return (strcmp(ticket->status, TICKET_STATUS_ACTIVE) == 0);
}

// 이용권 만료 확인
int is_ticket_expired(int ticket_id) {
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) return 0;
    return (strcmp(ticket->status, TICKET_STATUS_COMPLETED) == 0);
}

// UI 함수들
void purchase_time_ticket_ui() {
    clear_screen();
    printf("============================================================\n");
    printf("                      이용권 구매                           \n");
    printf("============================================================\n");
    
    int customer_id = get_user_number("고객 ID");
    if (find_customer(customer_id) == NULL) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        pause_for_user();
        return;
    }
    
    int pc_number = get_user_number("PC 번호");
    PC* pc = get_pc_info(pc_number);
    if (pc == NULL) {
        show_error_message("존재하지 않는 PC 번호입니다.");
        pause_for_user();
        return;
    }
    
    if (!is_pc_available(pc_number)) {
        show_error_message("사용할 수 없는 PC입니다.");
        pause_for_user();
        return;
    }
    
    printf("PC 정보:\n");
    printf("시간당 요금: 1000원\n");
    
    int hours = get_user_number("구매할 시간 (시간)");
    
    int total_price = hours * 1000;
    printf("\n총 금액: %d원\n", total_price);
    printf("정말 구매하시겠습니까? (y/n): ");
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    if (confirm == 'y' || confirm == 'Y') {
        // 결제 방법 선택
        printf("\n");
        printf("============================================================\n");
        printf("                   결제 방법 선택                           \n");
        printf("============================================================\n");
        printf("1. 현금 결제\n");
        printf("2. 카드 결제\n");
        printf("0. 취소\n");
        printf("------------------------------------------------------------\n");
        
        int payment_method = get_user_number("선택 (1=현금, 2=카드, 0=취소)");
        
        const char* payment_type_str = "";
        if (payment_method == 1) {
            payment_type_str = "현금";
        } else if (payment_method == 2) {
            payment_type_str = "카드";
        } else if (payment_method == 0) {
            show_message("이용권 구매가 취소되었습니다.");
            pause_for_user();
            return;
        } else {
            show_error_message("잘못된 선택입니다. 구매가 취소되었습니다.");
            pause_for_user();
            return;
        }
        
        if (purchase_time_ticket(customer_id, pc_number, hours)) {
            printf("\n결제 방법: %s\n", payment_type_str);
        }
    } else {
        show_message("구매가 취소되었습니다.");
    }
    pause_for_user();
}

void start_pc_session_ui() {
    clear_screen();
    printf("============================================================\n");
    printf("                      PC 사용 시작                          \n");
    printf("============================================================\n");
    
    int ticket_id = get_user_number("이용권 ID");
    
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        pause_for_user();
        return;
    }
    
    printf("이용권 정보:\n");
    printf("고객 ID: %d\n", ticket->customer_id);
    printf("PC 번호: %d\n", ticket->pc_number);
    printf("남은 시간: %d시간\n", ticket->remaining_hours);
    printf("상태: %s\n", ticket->status);
    
    if (strcmp(ticket->status, "구매완료") != 0) {
        show_error_message("사용할 수 없는 이용권입니다.");
        pause_for_user();
        return;
    }
    
    printf("\nPC 사용을 시작하시겠습니까? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    if (confirm == 'y' || confirm == 'Y') {
        start_pc_session(ticket_id);
    } else {
        show_message("PC 사용 시작이 취소되었습니다.");
    }
    pause_for_user();
}

// 관리자용 - 이용권 ID 직접 입력
void end_pc_session_ui() {
    clear_screen();
    printf("============================================================\n");
    printf("                      PC 사용 종료                          \n");
    printf("============================================================\n");
    
    int ticket_id = get_user_number("이용권 ID");
    
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        pause_for_user();
        return;
    }
    
    printf("이용권 정보:\n");
    printf("고객 ID: %d\n", ticket->customer_id);
    printf("PC 번호: %d\n", ticket->pc_number);
    printf("남은 시간: %d시간\n", ticket->remaining_hours);
    printf("상태: %s\n", ticket->status);
    
    if (strcmp(ticket->status, TICKET_STATUS_ACTIVE) != 0) {
        show_error_message("활성화되지 않은 이용권입니다.");
        pause_for_user();
        return;
    }
    
    printf("\nPC 사용을 종료하시겠습니까? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    if (confirm == 'y' || confirm == 'Y') {
        end_pc_session(ticket_id);
    } else {
        show_message("PC 사용 종료가 취소되었습니다.");
    }
    pause_for_user();
}

// 사용자용 - 자동으로 활성 이용권 찾기
void end_pc_session_for_customer() {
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
    printf("  ║                        🛑 좌석 사용 종료 🛑                               ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    // 현재 사용자의 활성 이용권 찾기
    int active_tickets[MAX_TIME_TICKETS];
    int active_count = 0;
    
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].customer_id == current_customer_id &&
            strcmp(usages[i].status, TICKET_STATUS_ACTIVE) == 0) {
            active_tickets[active_count++] = i;
        }
    }
    
    if (active_count == 0) {
        show_error_message("현재 사용 중인 좌석이 없습니다.");
        pause_for_user();
        return;
    }
    
    int selected_index = -1;
    
    // 활성 이용권이 하나면 자동 선택
    if (active_count == 1) {
        selected_index = active_tickets[0];
        Usage* ticket = &usages[selected_index];
        
        set_color(COLOR_BRIGHT_WHITE);
        printf("  [ 사용 중인 좌석 정보 ]\n\n");
        printf("  좌석 번호: %d번\n", ticket->pc_number);
        printf("  남은 시간: %d시간\n", ticket->remaining_hours);
        reset_color();
        printf("\n");
    }
    // 활성 이용권이 여러 개면 선택
    else {
        set_color(COLOR_BRIGHT_WHITE);
        printf("  [ 사용 중인 좌석 목록 ]\n\n");
        reset_color();
        
        set_color(COLOR_BRIGHT_CYAN);
        printf("  ┌─────────────────────────────────────────────────────────┐\n");
        reset_color();
        
        for (int i = 0; i < active_count; i++) {
            Usage* ticket = &usages[active_tickets[i]];
            printf("  │      ");
            set_color(COLOR_BRIGHT_GREEN);
            printf("%d. ", i + 1);
            reset_color();
            printf("좌석 %d번 - 남은 시간: %d시간", ticket->pc_number, ticket->remaining_hours);
            
            // 공백 추가 (정렬을 위해)
            int spaces = 32 - (9 + (ticket->pc_number >= 10 ? 2 : 1) + (ticket->remaining_hours >= 10 ? 2 : 1));
            for (int j = 0; j < spaces; j++) printf(" ");
            printf("│\n");
        }
        
        set_color(COLOR_BRIGHT_CYAN);
        printf("  └─────────────────────────────────────────────────────────┘\n");
        reset_color();
        
        printf("\n  ");
        printf("종료할 좌석 선택 (1-%d, 0=취소): ", active_count);
        int choice;
        scanf("%d", &choice);
        while(getchar() != '\n');
        
        if (choice == 0) {
            show_message("좌석 사용 종료가 취소되었습니다.");
            pause_for_user();
            return;
        }
        
        if (choice < 1 || choice > active_count) {
            show_error_message("잘못된 선택입니다.");
            pause_for_user();
            return;
        }
        
        selected_index = active_tickets[choice - 1];
    }
    
    Usage* ticket = &usages[selected_index];
    
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("좌석 %d번 사용을 종료하시겠습니까? (y/n): ", ticket->pc_number);
    reset_color();
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    
    if (confirm == 'y' || confirm == 'Y') {
        if (end_pc_session(ticket->ticket_id)) {
            printf("\n");
            show_success_message("좌석 사용이 종료되었습니다!");
        }
    } else {
        show_message("좌석 사용 종료가 취소되었습니다.");
    }
    
    pause_for_user();
}

void extend_time_ui() {
    clear_screen();
    printf("============================================================\n");
    printf("                      시간 연장                             \n");
    printf("============================================================\n");
    
    int ticket_id = get_user_number("이용권 ID");
    
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        pause_for_user();
        return;
    }
    
    PC* pc = get_pc_info(ticket->pc_number);
    if (pc == NULL) {
        show_error_message("PC 정보를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    printf("이용권 정보:\n");
    printf("고객 ID: %d\n", ticket->customer_id);
    printf("PC 번호: %d\n", ticket->pc_number);
    printf("현재 남은 시간: %d시간\n", ticket->remaining_hours);
    printf("시간당 요금: 1000원\n");
    
    int additional_hours = get_user_number("연장할 시간 (시간)");
    int additional_price = additional_hours * 1000;
    
    printf("\n추가 금액: %d원\n", additional_price);
    printf("정말 연장하시겠습니까? (y/n): ");
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    if (confirm == 'y' || confirm == 'Y') {
        extend_time(ticket_id, additional_hours);
    } else {
        show_message("시간 연장이 취소되었습니다.");
    }
    pause_for_user();
}

void refund_time_ui() {
    clear_screen();
    printf("============================================================\n");
    printf("                      시간 환불                             \n");
    printf("============================================================\n");
    
    int ticket_id = get_user_number("이용권 ID");
    
    Usage* ticket = get_ticket_info(ticket_id);
    if (ticket == NULL) {
        show_error_message("존재하지 않는 이용권 ID입니다.");
        pause_for_user();
        return;
    }
    
    printf("이용권 정보:\n");
    printf("고객 ID: %d\n", ticket->customer_id);
    printf("PC 번호: %d\n", ticket->pc_number);
    printf("구매 시간: %d시간\n", ticket->purchased_hours);
    printf("남은 시간: %d시간\n", ticket->remaining_hours);
    printf("상태: %s\n", ticket->status);
    
    int refund_amount = 0;
    if (ticket->remaining_hours > 0) {
        refund_amount = ticket->remaining_hours * 1000;
    }
    
    printf("환불 가능 금액: %d원\n", refund_amount);
    
    if (refund_amount == 0) {
        show_error_message("환불할 시간이 없습니다.");
        pause_for_user();
        return;
    }
    
    printf("\n정말 환불하시겠습니까? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    if (confirm == 'y' || confirm == 'Y') {
        refund_time(ticket_id);
    } else {
        show_message("시간 환불이 취소되었습니다.");
    }
    pause_for_user();
}

// ============= 키오스크 전용 함수 =============

// 키오스크 이용권 구매 (PC 번호 없이)
void purchase_time_ticket_kiosk() {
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
    printf("  ║                        🎫 이용권 구매 🎫                                  ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    int hourly_rate = 1000; // 기본 요금
    
    set_color(COLOR_BRIGHT_WHITE);
    printf("  시간당 요금: %d원\n\n", hourly_rate);
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ┌─────────────────────────────────────────────────────────┐\n");
    printf("  │              이용권 패키지 선택                         │\n");
    printf("  ├─────────────────────────────────────────────────────────┤\n");
    reset_color();
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("1. 1시간  - %5d원", hourly_rate);
    reset_color();
    printf("                                    │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("2. 2시간  - %5d원", hourly_rate * 2);
    reset_color();
    printf("                                    │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("3. 3시간  - %5d원", hourly_rate * 3);
    reset_color();
    printf("                                    │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("4. 5시간  - %5d원 (10%% 할인)", (int)(hourly_rate * 5 * 0.9));
    reset_color();
    printf("                         │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("5. 10시간 - %5d원 (20%% 할인)", (int)(hourly_rate * 10 * 0.8));
    reset_color();
    printf("                         │\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  └─────────────────────────────────────────────────────────┘\n");
    reset_color();
    
    printf("\n  ");
    int choice = get_user_number("선택 (1-5, 0=취소)");
    
    int hours = 0;
    int price = 0;
    
    switch (choice) {
        case 1:
            hours = 1;
            price = 1000;
            break;
        case 2:
            hours = 2;
            price = 2000;
            break;
        case 3:
            hours = 3;
            price = 3000;
            break;
        case 4:
            hours = 5;
            price = 4500;
            break;
        case 5:
            hours = 10;
            price = 8000;
            break;
        case 0:
            show_message("이용권 구매가 취소되었습니다.");
            pause_for_user();
            return;
        default:
            show_error_message("잘못된 선택입니다.");
            pause_for_user();
            return;
    }
    
    printf("\n");
    set_color(COLOR_BRIGHT_WHITE);
    printf("  선택: %d시간\n", hours);
    printf("  금액: %d원\n", price);
    reset_color();
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("구매하시겠습니까? (y/n): ");
    reset_color();
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    
    if (confirm == 'y' || confirm == 'Y') {
        // 결제 방법 선택
        printf("\n");
        set_color(COLOR_BRIGHT_CYAN);
        printf("  ┌─────────────────────────────────────────────────────────┐\n");
        printf("  │              💳 결제 방법을 선택하세요 💳               │\n");
        printf("  ├─────────────────────────────────────────────────────────┤\n");
        reset_color();
        
        printf("  │  ");
        set_color(COLOR_BRIGHT_GREEN);
        printf("1. 현금 결제");
        reset_color();
        printf("                                           │\n");
        
        printf("  │  ");
        set_color(COLOR_BRIGHT_GREEN);
        printf("2. 카드 결제");
        reset_color();
        printf("                                           │\n");
        
        set_color(COLOR_BRIGHT_CYAN);
        printf("  └─────────────────────────────────────────────────────────┘\n");
        reset_color();
        
        printf("\n  ");
        int payment_method = get_user_number("선택 (1=현금, 2=카드, 0=취소)");
        
        const char* payment_type_str = "";
        if (payment_method == 1) {
            payment_type_str = "현금";
        } else if (payment_method == 2) {
            payment_type_str = "카드";
        } else if (payment_method == 0) {
            show_message("이용권 구매가 취소되었습니다.");
            pause_for_user();
            return;
        } else {
            show_error_message("잘못된 선택입니다. 구매가 취소되었습니다.");
            pause_for_user();
            return;
        }
        
        // PC 번호는 0으로 설정 (나중에 좌석 사용 시작할 때 할당)
        if (purchase_time_ticket(current_customer_id, 0, hours)) {
            printf("\n");
            show_success_message("이용권 구매가 완료되었습니다!");
            printf("  결제 방법: %s\n", payment_type_str);
            printf("  좌석 사용 시작 메뉴에서 좌석을 선택하세요.\n");
        }
    } else {
        show_message("이용권 구매가 취소되었습니다.");
    }
    
    pause_for_user();
}

// 좌석 선택하여 이용권 구매
void purchase_time_ticket_for_seat(int pc_number) {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        🎫 이용권 구매 🎫                              ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    set_color(COLOR_BRIGHT_WHITE);
    printf("  선택한 좌석: %d번\n", pc_number);
    printf("  시간당 요금: 1000원\n\n");
    reset_color();
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ┌─────────────────────────────────────────────────────────┐\n");
    printf("  │              이용권 패키지 선택                         │\n");
    printf("  ├─────────────────────────────────────────────────────────┤\n");
    reset_color();
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("1. 1시간  - %5d원", 1000);
    reset_color();
    printf("                                │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("2. 2시간  - %5d원", 2000);
    reset_color();
    printf("                                │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("3. 3시간  - %5d원", 3000);
    reset_color();
    printf("                                │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("4. 5시간  - %5d원 (10%% 할인)", 4500);
    reset_color();
    printf("                     │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("5. 10시간 - %5d원 (20%% 할인)", 8000);
    reset_color();
    printf("                     │\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  └─────────────────────────────────────────────────────────┘\n");
    reset_color();
    
    printf("\n  ");
    int choice = get_user_number("선택 (1-5, 0=취소)");
    
    int hours = 0;
    int price = 0;
    
    switch (choice) {
        case 1:
            hours = 1;
            price = 1000;
            break;
        case 2:
            hours = 2;
            price = 2000;
            break;
        case 3:
            hours = 3;
            price = 3000;
            break;
        case 4:
            hours = 5;
            price = 4500;
            break;
        case 5:
            hours = 10;
            price = 8000;
            break;
        case 0:
            show_message("이용권 구매가 취소되었습니다.");
            pause_for_user();
            return;
        default:
            show_error_message("잘못된 선택입니다.");
            pause_for_user();
            return;
    }
    
    printf("\n");
    set_color(COLOR_BRIGHT_WHITE);
    printf("  선택: %d시간\n", hours);
    printf("  금액: %d원\n", price);
    reset_color();
    printf("\n  ");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("구매하시겠습니까? (y/n): ");
    reset_color();
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    
    if (confirm != 'y' && confirm != 'Y') {
        show_message("이용권 구매가 취소되었습니다.");
        pause_for_user();
        return;
    }
    
    // 결제 방법 선택
    printf("\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ┌─────────────────────────────────────────────────────────┐\n");
    printf("  │              💳 결제 방법을 선택하세요 💳              │\n");
    printf("  ├─────────────────────────────────────────────────────────┤\n");
    reset_color();
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("1. 현금 결제");
    reset_color();
    printf("                                            │\n");
    
    printf("  │  ");
    set_color(COLOR_BRIGHT_GREEN);
    printf("2. 카드 결제");
    reset_color();
    printf("                                            │\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  └─────────────────────────────────────────────────────────┘\n");
    reset_color();
    
    printf("\n  ");
    int payment_method = get_user_number("선택 (1=현금, 2=카드, 0=취소)");
    
    const char* payment_type_str = "";
    if (payment_method == 1) {
        payment_type_str = "현금";
    } else if (payment_method == 2) {
        payment_type_str = "카드";
    } else if (payment_method == 0) {
        show_message("이용권 구매가 취소되었습니다.");
        pause_for_user();
        return;
    } else {
        show_error_message("잘못된 선택입니다. 구매가 취소되었습니다.");
        pause_for_user();
        return;
    }
    
    // 이용권 구매
    int ticket_id = purchase_time_ticket(current_customer_id, pc_number, hours);
    if (ticket_id > 0) {
        printf("\n");
        set_color(COLOR_BRIGHT_GREEN);
        printf("  ╔═══════════════════════════════════════════════════════════════╗\n");
        printf("  ║                    ✓ 구매 완료!                              ║\n");
        printf("  ╠═══════════════════════════════════════════════════════════════╣\n");
        reset_color();
        printf("  ║  좌석: %d번                                                   ║\n", pc_number);
        printf("  ║  시간: %d시간                                                  ║\n", hours);
        printf("  ║  금액: %d원                                                    ║\n", price);
        printf("  ║  결제방법: %s                                                  ║\n", payment_type_str);
        set_color(COLOR_BRIGHT_GREEN);
        printf("  ╚═══════════════════════════════════════════════════════════════╝\n");
        reset_color();
    }
    
    pause_for_user();
}

// 좌석 선택하여 사용 시작
void start_pc_session_for_seat(int pc_number) {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        ▶️  좌석 사용 시작 ▶️                              ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    int index = search_pc_by_number(pc_number);
    if (index == -1) {
        show_error_message("해당 좌석을 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    set_color(COLOR_BRIGHT_WHITE);
    printf("  선택한 좌석: %d번\n", pc_number);
    reset_color();
    
    // 사용 가능한 이용권 찾기 (구매완료 또는 PC 번호가 0인 것)
    int ticket_id = -1;
    int ticket_index = -1;
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].customer_id == current_customer_id &&
            (strcmp(usages[i].status, "구매완료") == 0 || 
             (usages[i].pc_number == 0 && strcmp(usages[i].status, TICKET_STATUS_ACTIVE) == 0)) &&
            usages[i].remaining_hours > 0) {
            ticket_id = usages[i].ticket_id;
            ticket_index = i;
            break;
        }
    }
    
    if (ticket_id == -1) {
        show_error_message("사용 가능한 이용권이 없습니다. 먼저 이용권을 구매하세요.");
        pause_for_user();
        return;
    }
    
    // 사용 확인
    printf("\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  선택하신 %d번 좌석을 사용하시겠습니까? (y/n): ", pc_number);
    reset_color();
    
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    
    if (confirm != 'y' && confirm != 'Y') {
        show_message("좌석 사용이 취소되었습니다.");
        pause_for_user();
        return;
    }
    
    // 좌석 번호를 티켓에 할당
    usages[ticket_index].pc_number = pc_number;
    save_data_to_file();
    
    if (start_pc_session(ticket_id)) {
        printf("\n");
        set_color(COLOR_BRIGHT_GREEN);
        printf("  ╔═══════════════════════════════════════════════════════════════╗\n");
        printf("  ║                 ✓ 좌석 사용을 시작합니다!                     ║\n");
        printf("  ╠═══════════════════════════════════════════════════════════════╣\n");
        reset_color();
        printf("  ║  좌석: %d번                                                    ║\n", pc_number);
        printf("  ║  남은 시간: %d시간                                             ║\n", 
               usages[ticket_id - 1].remaining_hours);
        set_color(COLOR_BRIGHT_GREEN);
        printf("  ╚═══════════════════════════════════════════════════════════════╝\n");
        reset_color();
        
        show_info_message("즐거운 시간 되세요! 😊");
    }
    
    pause_for_user();
}