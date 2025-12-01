#include "customer_management.h"
#include "ui.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 고객 등록 (기존 방식 - 호환성 유지)
int register_customer(const char* name, const char* phone) {
    if (customer_count >= MAX_CUSTOMERS) {
        show_error_message("고객 수가 최대 한도를 초과했습니다.");
        return 0;
    }
    
    // 전화번호 중복 확인
    if (search_customer_by_phone(phone) != -1) {
        show_error_message("이미 등록된 전화번호입니다.");
        return 0;
    }
    
    if (!validate_customer_name(name)) {
        show_error_message("잘못된 고객명입니다.");
        return 0;
    }
    
    if (!validate_phone_number(phone)) {
        show_error_message("잘못된 전화번호 형식입니다.");
        return 0;
    }
    
    Customer new_customer;
    new_customer.customer_id = get_next_customer_id();
    strcpy(new_customer.login_id, "");  // 빈 문자열
    strcpy(new_customer.password, "");  // 빈 문자열
    strcpy(new_customer.name, name);
    strcpy(new_customer.gender, "미지정");
    strcpy(new_customer.phone, phone);
    new_customer.total_usage_time = 0;
    
    customers[customer_count] = new_customer;
    customer_count++;
    
    save_data_to_file();
    show_success_message("고객이 성공적으로 등록되었습니다.");
    printf("고객 ID: %d\n", new_customer.customer_id);
    return 1;
}

// 로그인 정보를 포함한 고객 등록
int register_customer_with_login(const char* login_id, const char* password, const char* name, const char* gender, const char* phone) {
    if (customer_count >= MAX_CUSTOMERS) {
        show_error_message("고객 수가 최대 한도를 초과했습니다.");
        return 0;
    }
    
    // 로그인 ID 중복 확인
    if (search_customer_by_login_id(login_id) != -1) {
        show_error_message("이미 사용 중인 아이디입니다.");
        return 0;
    }
    
    // 전화번호 중복 확인
    if (search_customer_by_phone(phone) != -1) {
        show_error_message("이미 등록된 전화번호입니다.");
        return 0;
    }
    
    if (!validate_customer_name(name)) {
        show_error_message("잘못된 고객명입니다.");
        return 0;
    }
    
    if (!validate_phone_number(phone)) {
        show_error_message("잘못된 전화번호 형식입니다.");
        return 0;
    }
    
    Customer new_customer;
    new_customer.customer_id = get_next_customer_id();
    strcpy(new_customer.login_id, login_id);
    strcpy(new_customer.password, password);
    strcpy(new_customer.name, name);
    strcpy(new_customer.gender, gender);
    strcpy(new_customer.phone, phone);
    new_customer.total_usage_time = 0;
    
    customers[customer_count] = new_customer;
    customer_count++;
    
    save_data_to_file();
    show_success_message("고객이 성공적으로 등록되었습니다.");
    printf("고객 ID: %d\n", new_customer.customer_id);
    return 1;
}

// 고객 정보 업데이트
int update_customer(int customer_id, const char* name, const char* phone) {
    int index = search_customer_by_id(customer_id);
    if (index == -1) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        return 0;
    }
    
    // 전화번호 중복 확인 (자신 제외)
    int phone_index = search_customer_by_phone(phone);
    if (phone_index != -1 && phone_index != index) {
        show_error_message("이미 사용 중인 전화번호입니다.");
        return 0;
    }
    
    if (!validate_customer_name(name)) {
        show_error_message("잘못된 고객명입니다.");
        return 0;
    }
    
    if (!validate_phone_number(phone)) {
        show_error_message("잘못된 전화번호 형식입니다.");
        return 0;
    }
    
    strcpy(customers[index].name, name);
    strcpy(customers[index].phone, phone);
    
    save_data_to_file();
    show_success_message("고객 정보가 성공적으로 업데이트되었습니다.");
    return 1;
}

// 고객 삭제
int delete_customer(int customer_id) {
    int index = search_customer_by_id(customer_id);
    if (index == -1) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        return 0;
    }
    
    // 활성 이용권이 있는지 확인
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].customer_id == customer_id && 
            strcmp(usages[i].status, TICKET_STATUS_ACTIVE) == 0) {
            show_error_message("활성 이용권이 있는 고객은 삭제할 수 없습니다.");
            return 0;
        }
    }
    
    // 배열에서 고객 제거
    for (int i = index; i < customer_count - 1; i++) {
        customers[i] = customers[i + 1];
    }
    customer_count--;
    
    save_data_to_file();
    show_success_message("고객이 성공적으로 삭제되었습니다.");
    return 1;
}

// 고객 조회 (ID)
Customer* find_customer(int customer_id) {
    int index = search_customer_by_id(customer_id);
    if (index == -1) {
        return NULL;
    }
    return &customers[index];
}

// 고객 조회 (전화번호)
Customer* find_customer_by_phone(const char* phone) {
    int index = search_customer_by_phone(phone);
    if (index == -1) {
        return NULL;
    }
    return &customers[index];
}

// 전체 고객 목록 출력
void list_customers() {
    if (customer_count == 0) {
        show_message("등록된 고객이 없습니다.");
        return;
    }
    
    clear_screen();
    printf("============================================================\n");
    printf("                    전체 고객 목록                          \n");
    printf("============================================================\n");
    printf("\n");
    printf("%-5s %-12s %-10s %-8s %-12s %-10s\n",
           "ID", "아이디", "이름", "성별", "전화번호", "사용시간");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < customer_count; i++) {
        // 로그인 ID가 없는 경우 "-"로 표시
        const char* display_id = (strlen(customers[i].login_id) > 0) ? customers[i].login_id : "-";
        
        printf("%-5d %-12s %-10s %-8s %-12s %-10d분\n",
               customers[i].customer_id,
               display_id,
               customers[i].name,
               customers[i].gender,
               customers[i].phone,
               customers[i].total_usage_time);
    }
    
    printf("\n총 %d명의 고객이 등록되어 있습니다.\n", customer_count);
    pause_for_user();
}

// 고객 통계 조회
void get_customer_stats(int customer_id) {
    Customer* customer = find_customer(customer_id);
    if (customer == NULL) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        return;
    }
    
    clear_screen();
    printf("============================================================\n");
    printf("                    고객 상세 정보                          \n");
    printf("============================================================\n");
    
    printf("\n고객 ID: %d\n", customer->customer_id);
    if (strlen(customer->login_id) > 0) {
        printf("로그인 ID: %s\n", customer->login_id);
    }
    printf("이름: %s\n", customer->name);
    printf("성별: %s\n", customer->gender);
    printf("전화번호: %s\n", customer->phone);
    printf("총 사용시간: %d분\n", customer->total_usage_time);
    
    printf("\n");
    pause_for_user();
}

// 고객 사용 정보 업데이트
int update_customer_usage(int customer_id, int usage_time, int payment) {
    int index = search_customer_by_id(customer_id);
    if (index == -1) {
        return 0;
    }
    
    customers[index].total_usage_time += usage_time;
    // payment 파라미터는 하위 호환성을 위해 유지하지만 사용하지 않음
    
    save_data_to_file();
    return 1;
}

// 고객명 검증
int validate_customer_name(const char* name) {
    int len = strlen(name);
    if (len < 2 || len > MAX_NAME_LENGTH) {
        return 0;
    }
    
    // 빈 문자열이거나 공백만 있는지 확인
    int has_non_space = 0;
    for (int i = 0; i < len; i++) {
        if (name[i] != ' ' && name[i] != '\t' && name[i] != '\n' && name[i] != '\r') {
            has_non_space = 1;
            break;
        }
    }
    
    return has_non_space;
}

// UI 함수들
void register_new_customer() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                          ➕ 고객 등록 ➕                                  ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    
    set_color(COLOR_WHITE);
    printf("  고객명 : ");
    reset_color();
    scanf("%s", name);
    while(getchar() != '\n');
    
    set_color(COLOR_WHITE);
    printf("  전화번호 : ");
    reset_color();
    scanf("%s", phone);
    while(getchar() != '\n');
    
    register_customer(name, phone);
    pause_for_user();
}

void edit_customer_info() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        ✏️  고객 정보 수정 ✏️                              ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    printf("  ");
    int customer_id = get_user_number("수정할 고객 ID");
    Customer* customer = find_customer(customer_id);
    if (customer == NULL) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        pause_for_user();
        return;
    }
    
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
    printf("  고객명 [%s] : ", customer->name);
    reset_color();
    scanf("%s", name);
    while(getchar() != '\n');
    if (strlen(name) == 0) strcpy(name, customer->name);
    
    set_color(COLOR_WHITE);
    printf("  전화번호 [%s] : ", customer->phone);
    reset_color();
    scanf("%s", phone);
    while(getchar() != '\n');
    if (strlen(phone) == 0) strcpy(phone, customer->phone);
    
    update_customer(customer_id, name, phone);
    pause_for_user();
}

void delete_customer_ui() {
    clear_screen();
    printf("============================================================\n");
    printf("                      고객 삭제                             \n");
    printf("============================================================\n");
    
    int customer_id = get_user_number("삭제할 고객 ID");
    Customer* customer = find_customer(customer_id);
    if (customer == NULL) {
        show_error_message("존재하지 않는 고객 ID입니다.");
        pause_for_user();
        return;
    }
    
    printf("\n삭제할 고객 정보:\n");
    printf("ID: %d\n", customer->customer_id);
    printf("이름: %s\n", customer->name);
    printf("전화번호: %s\n", customer->phone);
    printf("총 사용시간: %d분\n", customer->total_usage_time);
    
    printf("\n정말로 이 고객을 삭제하시겠습니까? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    while(getchar() != '\n');
    
    if (confirm == 'y' || confirm == 'Y') {
        delete_customer(customer_id);
    } else {
        show_message("삭제가 취소되었습니다.");
    }
    pause_for_user();
}

void search_customer() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                           🔍 고객 검색 🔍                                 ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    printf("  검색 방법을 선택하세요:\n");
    printf("    1. 고객 ID로 검색\n");
    printf("    2. 전화번호로 검색\n");
    printf("    3. 이름으로 검색\n");
    printf("  선택 (1-3): ");
    
    int choice = get_user_choice();
    Customer* customer = NULL;
    
    switch (choice) {
        case 1: {
            printf("  ");
            int customer_id = get_user_number("고객 ID");
            customer = find_customer(customer_id);
            break;
        }
        case 2: {
            char phone[MAX_PHONE_LENGTH];
            set_color(COLOR_WHITE);
            printf("  전화번호 : ");
            reset_color();
            scanf("%s", phone);
            while(getchar() != '\n');
            customer = find_customer_by_phone(phone);
            break;
        }
        case 3: {
            char name[MAX_NAME_LENGTH];
            set_color(COLOR_WHITE);
            printf("  고객명 : ");
            reset_color();
            scanf("%s", name);
            while(getchar() != '\n');
            
            // 이름으로 검색
            for (int i = 0; i < customer_count; i++) {
                if (strstr(customers[i].name, name) != NULL) {
                    customer = &customers[i];
                    break;
                }
            }
            break;
        }
        default:
            show_error_message("잘못된 선택입니다.");
            pause_for_user();
            return;
    }
    
    if (customer == NULL) {
        show_error_message("검색 결과가 없습니다.");
    } else {
        get_customer_stats(customer->customer_id);
    }
    pause_for_user();
}

void show_customer_statistics() {
    clear_screen();
    printf("============================================================\n");
    printf("                    고객 통계 조회                          \n");
    printf("============================================================\n");
    
    if (customer_count == 0) {
        show_message("등록된 고객이 없습니다.");
        pause_for_user();
        return;
    }
    
    int total_usage_time = 0;
    
    for (int i = 0; i < customer_count; i++) {
        total_usage_time += customers[i].total_usage_time;
    }
    
    printf("\n총 회원 수: %d명\n", customer_count);
    printf("총 사용시간: %d분\n", total_usage_time);
    
    if (customer_count > 0) {
        printf("평균 사용시간: %.1f분\n", (double)total_usage_time / customer_count);
    }
    
    printf("\n");
    pause_for_user();
}
