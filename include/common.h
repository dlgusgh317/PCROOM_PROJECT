#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

// 상수 정의
#define MAX_PCS 50
#define MAX_CUSTOMERS 1000
#define MAX_TIME_TICKETS 2000
#define MAX_SALES 5000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 20
#define MAX_STATUS_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PATH_LENGTH 256

// PC Status Constants
#define PC_STATUS_AVAILABLE "Available"
#define PC_STATUS_IN_USE "In Use"
#define PC_STATUS_MAINTENANCE "Maintenance"

// Time Ticket Status Constants
#define TICKET_STATUS_ACTIVE "Active"
#define TICKET_STATUS_COMPLETED "Completed"
#define TICKET_STATUS_CANCELLED "Cancelled"

// Payment Method Constants
#define PAYMENT_CASH "Cash"
#define PAYMENT_CARD "Card"

// User Type Constants
#define USER_TYPE_ADMIN 1
#define USER_TYPE_CUSTOMER 2

// Default Admin Password
#define DEFAULT_ADMIN_PASSWORD "admin1234"

// PC 정보 구조체
typedef struct {
    int pc_number;              // PC 번호
    char status[MAX_STATUS_LENGTH];  // 상태
    int current_user_id;        // 현재 사용 중인 사용자 ID (-1: 미사용)
    int remaining_minutes;      // 남은 사용 시간 (분)
} PC;

// 고객 정보 구조체
typedef struct {
    int customer_id;            // 고객 ID
    char login_id[MAX_NAME_LENGTH]; // 로그인 ID
    char password[MAX_NAME_LENGTH]; // 비밀번호
    char name[MAX_NAME_LENGTH]; // 고객명
    char gender[10];            // 성별 (남성/여성)
    char phone[MAX_PHONE_LENGTH]; // 전화번호
    int total_usage_time;       // 총 사용 시간
} Customer;

// 이용권 정보 구조체
typedef struct {
    int ticket_id;              // 이용권 ID
    int customer_id;            // 고객 ID
    int pc_number;              // PC 번호
    int purchased_hours;        // 구매한 시간
    int remaining_hours;        // 남은 시간
    int price;                  // 가격
    time_t start_time;          // 사용 시작 시간 (사용 시간 계산용)
    char status[MAX_STATUS_LENGTH]; // 상태 (구매완료/Active/Completed/Cancelled)
} Usage;

// 매출 정보 구조체
typedef struct {
    int sale_id;                // 매출 ID
    int customer_id;            // 고객 ID
    int pc_number;              // PC 번호
    int amount;                 // 금액
    char payment_type[MAX_STATUS_LENGTH]; // 결제 방법
    time_t sale_time;           // 판매 시간 (매출 집계 및 분석에 필수)
} Sales;

// 전역 변수
extern PC pcs[MAX_PCS];
extern Customer customers[MAX_CUSTOMERS];
extern Usage usages[MAX_TIME_TICKETS];
extern Sales sales[MAX_SALES];

extern int pc_count;
extern int customer_count;
extern int ticket_count;
extern int sale_count;

// 파일 경로
extern char pc_file_path[MAX_PATH_LENGTH];
extern char customer_file_path[MAX_PATH_LENGTH];
extern char ticket_file_path[MAX_PATH_LENGTH];
extern char sales_file_path[MAX_PATH_LENGTH];

// 로그인 정보
extern int current_user_type;
extern int current_customer_id;

// 함수 선언
void initialize_system();
void cleanup_system();
void show_welcome_message();
void show_main_menu();
void handle_menu_choice(int choice);

#endif // COMMON_H
