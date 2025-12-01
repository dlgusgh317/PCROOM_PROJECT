#include "utils.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// 전역 변수 정의
PC pcs[MAX_PCS];
Customer customers[MAX_CUSTOMERS];
Usage usages[MAX_TIME_TICKETS];
Sales sales[MAX_SALES];

int pc_count = 0;
int customer_count = 0;
int ticket_count = 0;
int sale_count = 0;

char pc_file_path[MAX_PATH_LENGTH] = "data/pc_info.txt";
char customer_file_path[MAX_PATH_LENGTH] = "data/customer_info.txt";
char ticket_file_path[MAX_PATH_LENGTH] = "data/usages.txt";
char sales_file_path[MAX_PATH_LENGTH] = "data/sales.txt";

// 로그인 정보
int current_user_type = 0;
int current_customer_id = -1;

// 파일에서 데이터 로드
int load_data_from_file() {
    FILE* file;
    
    // PC 정보 로드
    file = fopen(pc_file_path, "r");
    if (file != NULL) {
        pc_count = 0;
        while (fscanf(file, "%d,%[^,],%d,%d\n",
                     &pcs[pc_count].pc_number,
                     pcs[pc_count].status,
                     &pcs[pc_count].current_user_id,
                     &pcs[pc_count].remaining_minutes) == 4) {
            pc_count++;
            if (pc_count >= MAX_PCS) break;
        }
        fclose(file);
    }
    
    // 고객 정보 로드
    file = fopen(customer_file_path, "r");
    if (file != NULL) {
        customer_count = 0;
        while (fscanf(file, "%d,%[^,],%[^,],%[^,],%[^,],%[^,],%d\n",
                     &customers[customer_count].customer_id,
                     customers[customer_count].login_id,
                     customers[customer_count].password,
                     customers[customer_count].name,
                     customers[customer_count].gender,
                     customers[customer_count].phone,
                     &customers[customer_count].total_usage_time) == 7) {
            customer_count++;
            if (customer_count >= MAX_CUSTOMERS) break;
        }
        fclose(file);
    }
    
    // 이용권 정보 로드
    file = fopen(ticket_file_path, "r");
    if (file != NULL) {
        ticket_count = 0;
        while (fscanf(file, "%d,%d,%d,%d,%d,%d,%ld,%[^,\n]\n",
                     &usages[ticket_count].ticket_id,
                     &usages[ticket_count].customer_id,
                     &usages[ticket_count].pc_number,
                     &usages[ticket_count].purchased_hours,
                     &usages[ticket_count].remaining_hours,
                     &usages[ticket_count].price,
                     &usages[ticket_count].start_time,
                     usages[ticket_count].status) == 8) {
            ticket_count++;
            if (ticket_count >= MAX_TIME_TICKETS) break;
        }
        fclose(file);
    }
    
    // 매출 정보 로드
    file = fopen(sales_file_path, "r");
    if (file != NULL) {
        sale_count = 0;
        while (fscanf(file, "%d,%d,%d,%d,%[^,],%ld\n",
                     &sales[sale_count].sale_id,
                     &sales[sale_count].customer_id,
                     &sales[sale_count].pc_number,
                     &sales[sale_count].amount,
                     sales[sale_count].payment_type,
                     &sales[sale_count].sale_time) == 6) {
            sale_count++;
            if (sale_count >= MAX_SALES) break;
        }
        fclose(file);
    }
    
    return 1;
}

// 데이터를 파일에 저장
int save_data_to_file() {
    FILE* file;
    
    // PC 정보 저장
    file = fopen(pc_file_path, "w");
    if (file != NULL) {
        for (int i = 0; i < pc_count; i++) {
            fprintf(file, "%d,%s,%d,%d\n",
                   pcs[i].pc_number,
                   pcs[i].status,
                   pcs[i].current_user_id,
                   pcs[i].remaining_minutes);
        }
        fclose(file);
    }
    
    // 고객 정보 저장
    file = fopen(customer_file_path, "w");
    if (file != NULL) {
        for (int i = 0; i < customer_count; i++) {
            fprintf(file, "%d,%s,%s,%s,%s,%s,%d\n",
                   customers[i].customer_id,
                   customers[i].login_id,
                   customers[i].password,
                   customers[i].name,
                   customers[i].gender,
                   customers[i].phone,
                   customers[i].total_usage_time);
        }
        fclose(file);
    }
    
    // 이용권 정보 저장
    file = fopen(ticket_file_path, "w");
    if (file != NULL) {
        for (int i = 0; i < ticket_count; i++) {
            fprintf(file, "%d,%d,%d,%d,%d,%d,%ld,%s\n",
                   usages[i].ticket_id,
                   usages[i].customer_id,
                   usages[i].pc_number,
                   usages[i].purchased_hours,
                   usages[i].remaining_hours,
                   usages[i].price,
                   usages[i].start_time,
                   usages[i].status);
        }
        fclose(file);
    }
    
    // 매출 정보 저장
    file = fopen(sales_file_path, "w");
    if (file != NULL) {
        for (int i = 0; i < sale_count; i++) {
            fprintf(file, "%d,%d,%d,%d,%s,%ld\n",
                   sales[i].sale_id,
                   sales[i].customer_id,
                   sales[i].pc_number,
                   sales[i].amount,
                   sales[i].payment_type,
                   sales[i].sale_time);
        }
        fclose(file);
    }
    
    return 1;
}

// PC 초기화 (메모리에만 생성)
void initialize_pcs() {
    pc_count = 0;
    // 27개 PC 좌석 기본 데이터 생성
    for (int i = 1; i <= 27; i++) {
        pcs[pc_count].pc_number = i;
        strcpy(pcs[pc_count].status, "Available");
        pcs[pc_count].current_user_id = -1;  // 사용 안함
        pcs[pc_count].remaining_minutes = 0;  // 남은 시간 없음
        pc_count++;
    }
}

// 기본 파일 생성
int create_default_files() {
    FILE* file;
    
    // PC 정보 파일 생성
    file = fopen(pc_file_path, "w");
    if (file != NULL) {
        fclose(file);
    }
    
    // 고객 정보 파일 생성
    file = fopen(customer_file_path, "w");
    if (file != NULL) {
        fclose(file);
    }
    
    // 이용권 정보 파일 생성
    file = fopen(ticket_file_path, "w");
    if (file != NULL) {
        fclose(file);
    }
    
    // 매출 정보 파일 생성
    file = fopen(sales_file_path, "w");
    if (file != NULL) {
        fclose(file);
    }
    
    return 1;
}

// 현재 시간 가져오기
time_t get_current_time() {
    return time(NULL);
}

// 시간 포맷팅
char* format_time(time_t time) {
    static char time_str[50];
    struct tm* time_info = localtime(&time);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", time_info);
    return time_str;
}

// 날짜 포맷팅
char* format_date(time_t time) {
    static char date_str[20];
    struct tm* time_info = localtime(&time);
    strftime(date_str, sizeof(date_str), "%Y-%m-%d", time_info);
    return date_str;
}

// 통화 포맷팅
char* format_currency(int amount) {
    static char currency_str[20];
    sprintf(currency_str, "%d원", amount);
    return currency_str;
}

// 문자열 공백 제거
void trim_string(char* str) {
    char* start = str;
    char* end = start + strlen(str) - 1;
    
    while (isspace(*start)) start++;
    while (end > start && isspace(*end)) end--;
    
    *(end + 1) = '\0';
    memmove(str, start, end - start + 1);
}

// PC 번호로 검색
int search_pc_by_number(int pc_number) {
    for (int i = 0; i < pc_count; i++) {
        if (pcs[i].pc_number == pc_number) {
            return i;
        }
    }
    return -1;
}

// 고객 ID로 검색
int search_customer_by_id(int customer_id) {
    for (int i = 0; i < customer_count; i++) {
        if (customers[i].customer_id == customer_id) {
            return i;
        }
    }
    return -1;
}

// 전화번호로 고객 검색
int search_customer_by_phone(const char* phone) {
    for (int i = 0; i < customer_count; i++) {
        if (strcmp(customers[i].phone, phone) == 0) {
            return i;
        }
    }
    return -1;
}

// 로그인 ID로 고객 검색
int search_customer_by_login_id(const char* login_id) {
    for (int i = 0; i < customer_count; i++) {
        if (strcmp(customers[i].login_id, login_id) == 0) {
            return i;
        }
    }
    return -1;
}

// 이용권 ID로 검색
int search_ticket_by_id(int ticket_id) {
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].ticket_id == ticket_id) {
            return i;
        }
    }
    return -1;
}

// 다음 PC 번호 생성
int get_next_pc_number() {
    int max_number = 0;
    for (int i = 0; i < pc_count; i++) {
        if (pcs[i].pc_number > max_number) {
            max_number = pcs[i].pc_number;
        }
    }
    return max_number + 1;
}

// 다음 고객 ID 생성
int get_next_customer_id() {
    int max_id = 0;
    for (int i = 0; i < customer_count; i++) {
        if (customers[i].customer_id > max_id) {
            max_id = customers[i].customer_id;
        }
    }
    return max_id + 1;
}

// 다음 이용권 ID 생성
int get_next_ticket_id() {
    int max_id = 0;
    for (int i = 0; i < ticket_count; i++) {
        if (usages[i].ticket_id > max_id) {
            max_id = usages[i].ticket_id;
        }
    }
    return max_id + 1;
}

// 다음 매출 ID 생성
int get_next_sale_id() {
    int max_id = 0;
    for (int i = 0; i < sale_count; i++) {
        if (sales[i].sale_id > max_id) {
            max_id = sales[i].sale_id;
        }
    }
    return max_id + 1;
}

// 시스템 초기화
void initialize_system() {
    // 배열 초기화
    pc_count = 0;
    customer_count = 0;
    ticket_count = 0;
    sale_count = 0;
    
    // data 폴더 생성 (없으면)
    CreateDirectoryA("data", NULL);
    
    // 각 데이터 파일이 없으면 개별적으로 생성
    FILE* check_file;
    
    // PC 정보 파일 확인 및 생성
    check_file = fopen(pc_file_path, "r");
    if (check_file == NULL) {
        check_file = fopen(pc_file_path, "w");
        if (check_file != NULL) {
            fclose(check_file);
        }
    } else {
        fclose(check_file);
    }
    
    // 고객 정보 파일 확인 및 생성
    check_file = fopen(customer_file_path, "r");
    if (check_file == NULL) {
        check_file = fopen(customer_file_path, "w");
        if (check_file != NULL) {
            fclose(check_file);
        }
    } else {
        fclose(check_file);
    }
    
    // 이용권 정보 파일 확인 및 생성
    check_file = fopen(ticket_file_path, "r");
    if (check_file == NULL) {
        check_file = fopen(ticket_file_path, "w");
        if (check_file != NULL) {
            fclose(check_file);
        }
    } else {
        fclose(check_file);
    }
    
    // 매출 정보 파일 확인 및 생성
    check_file = fopen(sales_file_path, "r");
    if (check_file == NULL) {
        check_file = fopen(sales_file_path, "w");
        if (check_file != NULL) {
            fclose(check_file);
        }
    } else {
        fclose(check_file);
    }
    
    load_data_from_file();
    
    // PC 정보가 로드되지 않았으면 초기화
    if (pc_count == 0) {
        printf("PC 데이터가 없습니다. 초기화 중...\n");
        initialize_pcs();
        save_data_to_file();  // 초기 PC 정보 저장
        printf("PC %d개가 생성되었습니다.\n", pc_count);
    } else {
        printf("PC %d개가 로드되었습니다.\n", pc_count);
    }
}

// 시스템 정리
void cleanup_system() {
    save_data_to_file();
}

// 배열 초기화
void initialize_arrays() {
    pc_count = 0;
    customer_count = 0;
    ticket_count = 0;
    sale_count = 0;
}

// 입력 검증
int validate_pc_number(int pc_number) {
    return (pc_number > 0 && pc_number <= 999);
}

int validate_customer_id(int customer_id) {
    return (customer_id > 0);
}

int validate_ticket_id(int ticket_id) {
    return (ticket_id > 0);
}

int validate_input_string(const char* input, int max_length) {
    return (strlen(input) > 0 && strlen(input) <= max_length);
}

int validate_phone_number(const char* phone) {
    int len = strlen(phone);
    if (len < 10 || len > 15) return 0;
    
    for (int i = 0; i < len; i++) {
        if (!isdigit(phone[i]) && phone[i] != '-' && phone[i] != ' ') {
            return 0;
        }
    }
    return 1;
}
