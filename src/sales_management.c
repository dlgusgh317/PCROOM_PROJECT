#include "sales_management.h"
#include "ui.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 매출 기록
int record_sale(int customer_id, int pc_number, int amount, const char* payment_type) {
    if (sale_count >= MAX_SALES) {
        show_error_message("매출 기록 개수가 최대 한도를 초과했습니다.");
        return 0;
    }
    
    if (!validate_amount(amount)) {
        show_error_message("잘못된 금액입니다.");
        return 0;
    }
    
    if (!validate_payment_type(payment_type)) {
        show_error_message("잘못된 결제 방법입니다.");
        return 0;
    }
    
    Sales new_sale;
    new_sale.sale_id = get_next_sale_id();
    new_sale.customer_id = customer_id;
    new_sale.pc_number = pc_number;
    new_sale.amount = amount;
    strcpy(new_sale.payment_type, payment_type);
    new_sale.sale_time = get_current_time();
    
    sales[sale_count] = new_sale;
    sale_count++;
    
    save_data_to_file();
    return 1;
}

// 일일 매출 표시
void display_daily_sales() {
    clear_screen();
    printf("============================================================\n");
    printf("                      일일 매출 조회                        \n");
    printf("============================================================\n");
    
    time_t current_date = get_current_time();
    struct tm* date_info = localtime(&current_date);
    
    printf("조회 날짜: %04d-%02d-%02d\n", 
           date_info->tm_year + 1900, 
           date_info->tm_mon + 1, 
           date_info->tm_mday);
    
    int daily_total = get_daily_total(current_date);
    
    printf("\n");
    printf("%-8s %-10s %-8s %-10s %-10s %-15s\n",
           "매출ID", "고객ID", "PC번호",    "금액",   "결제방법",  "시간");
    printf("------------------------------------------------------------\n");
    
    int daily_count = 0;
    for (int i = 0; i < sale_count; i++) {
        struct tm* sale_date = localtime(&sales[i].sale_time);
        if (sale_date->tm_year == date_info->tm_year &&
            sale_date->tm_mon == date_info->tm_mon &&
            sale_date->tm_mday == date_info->tm_mday) {
            
            char time_str[20];
            strftime(time_str, sizeof(time_str), "%H:%M:%S", sale_date);
            
            printf("%-8d %-10d %-8d %-10d원 %-10s %-15s\n",
                   sales[i].sale_id,
                   sales[i].customer_id,
                   sales[i].pc_number,
                   sales[i].amount,
                   sales[i].payment_type,
                   time_str);
            daily_count++;
        }
    }
    
    printf("------------------------------------------------------------\n");
    printf("총 매출: %d원 (총 %d건)\n", daily_total, daily_count);
    printf("\n");
    pause_for_user();
}

// 월간 매출 표시
void display_monthly_sales() {
    clear_screen();
    printf("============================================================\n");
    printf("                    월간 매출 조회                          \n");
    printf("============================================================\n");
    
    time_t current_time = get_current_time();
    struct tm* current_date = localtime(&current_time);
    int year = current_date->tm_year + 1900;
    int month = current_date->tm_mon + 1;
    
    printf("조회 기간: %04d년 %02d월\n", year, month);
    
    int monthly_total = get_monthly_total(year, month);
    
    printf("\n");
    printf("%-8s %-10s %-8s %-10s %-10s %-15s\n",
           "매출ID", "고객ID", "PC번호", "금액", "결제방법", "날짜");
    printf("------------------------------------------------------------\n");
    
    int monthly_count = 0;
    for (int i = 0; i < sale_count; i++) {
        struct tm* sale_date = localtime(&sales[i].sale_time);
        if (sale_date->tm_year + 1900 == year &&
            sale_date->tm_mon + 1 == month) {
            
            char date_str[20];
            strftime(date_str, sizeof(date_str), "%m-%d %H:%M", sale_date);
            
            printf("%-8d %-10d %-8d %-10d원 %-10s %-15s\n",
                   sales[i].sale_id,
                   sales[i].customer_id,
                   sales[i].pc_number,
                   sales[i].amount,
                   sales[i].payment_type,
                   date_str);
            monthly_count++;
        }
    }
    
    printf("------------------------------------------------------------\n");
    printf("총 매출: %d원 (총 %d건)\n", monthly_total, monthly_count);
    printf("\n");
    pause_for_user();
}

// PC별 매출 표시
void display_pc_sales() {
    clear_screen();
    printf("============================================================\n");
    printf("                    PC별 매출 조회                          \n");
    printf("============================================================\n");
    
    printf("\n");
    printf("%-8s %-10s %-15s %-10s %-10s\n",
           "PC번호", "매출건수", "총매출금액", "평균매출", "상태");
    printf("------------------------------------------------------------\n");
    
    int total_sales = 0;
    int total_count = 0;
    
    for (int i = 0; i < pc_count; i++) {
        int pc_number = pcs[i].pc_number;
        int pc_total = get_pc_total(pc_number);
        int pc_count_sales = 0;
        
        // PC별 매출 건수 계산
        for (int j = 0; j < sale_count; j++) {
            if (sales[j].pc_number == pc_number) {
                pc_count_sales++;
            }
        }
        
        int avg_sales = (pc_count_sales > 0) ? pc_total / pc_count_sales : 0;
        
        printf("%-8d %-10d %-15d원 %-10d원 %-10s\n",
               pc_number,
               pc_count_sales,
               pc_total,
               avg_sales,
               pcs[i].status);
        
        total_sales += pc_total;
        total_count += pc_count_sales;
    }
    
    printf("------------------------------------------------------------\n");
    printf("전체 총매출: %d원 (총 %d건)\n", total_sales, total_count);
    printf("\n");
    pause_for_user();
}

// 고객별 매출 표시
void display_customer_sales() {
    clear_screen();
    printf("============================================================\n");
    printf("                  고객별 매출 조회                          \n");
    printf("============================================================\n");
    
    printf("\n");
    printf("%-10s %-15s %-10s %-15s\n",
           "고객ID", "고객명", "매출건수", "총매출금액");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < customer_count; i++) {
        int customer_id = customers[i].customer_id;
        int customer_total = get_customer_total(customer_id);
        int customer_count_sales = 0;
        
        // 고객별 매출 건수 계산
        for (int j = 0; j < sale_count; j++) {
            if (sales[j].customer_id == customer_id) {
                customer_count_sales++;
            }
        }
        
        printf("%-10d %-15s %-10d %-15d원\n",
               customer_id,
               customers[i].name,
               customer_count_sales,
               customer_total);
    }
    
    printf("\n");
    pause_for_user();
}

// 매출 리포트 생성
void generate_sales_report() {
    clear_screen();
    printf("============================================================\n");
    printf("                    매출 통계 리포트                        \n");
    printf("============================================================\n");
    
    time_t current_time = get_current_time();
    struct tm* date_info = localtime(&current_time);
    
    printf("리포트 생성일: %s\n", format_time(current_time));
    printf("\n");
    
    // 전체 통계
    int total_sales = 0;
    int total_count = 0;
    int cash_sales = 0;
    int card_sales = 0;
    
    for (int i = 0; i < sale_count; i++) {
        total_sales += sales[i].amount;
        total_count++;
        
        if (strcmp(sales[i].payment_type, PAYMENT_CASH) == 0) {
            cash_sales += sales[i].amount;
        } else if (strcmp(sales[i].payment_type, PAYMENT_CARD) == 0) {
            card_sales += sales[i].amount;
        }
    }
    
    printf("=== 전체 매출 통계 ===\n");
    printf("총 매출액: %d원\n", total_sales);
    printf("총 거래건수: %d건\n", total_count);
    printf("평균 거래금액: %.0f원\n", total_count > 0 ? (double)total_sales / total_count : 0);
    printf("\n");
    
    printf("=== 결제 방법별 매출 ===\n");
    printf("현금: %d원 (%.1f%%)\n", cash_sales, total_sales > 0 ? (double)cash_sales / total_sales * 100 : 0);
    printf("카드: %d원 (%.1f%%)\n", card_sales, total_sales > 0 ? (double)card_sales / total_sales * 100 : 0);
    printf("\n");
    
    // PC별 상위 매출
    printf("=== PC별 매출 순위 (상위 5개) ===\n");
    int pc_sales[MAX_PCS];
    for (int i = 0; i < pc_count; i++) {
        pc_sales[i] = get_pc_total(pcs[i].pc_number);
    }
    
    // 간단한 정렬 (버블 정렬)
    for (int i = 0; i < pc_count - 1; i++) {
        for (int j = 0; j < pc_count - i - 1; j++) {
            if (pc_sales[j] < pc_sales[j + 1]) {
                int temp_sales = pc_sales[j];
                pc_sales[j] = pc_sales[j + 1];
                pc_sales[j + 1] = temp_sales;
                
                PC temp_pc = pcs[j];
                pcs[j] = pcs[j + 1];
                pcs[j + 1] = temp_pc;
            }
        }
    }
    
    int display_count = (pc_count > 5) ? 5 : pc_count;
    for (int i = 0; i < display_count; i++) {
        printf("%d위. PC %d번: %d원\n", i + 1, pcs[i].pc_number, pc_sales[i]);
    }
    printf("\n");
    
    // 고객별 상위 매출
    printf("=== 고객별 매출 순위 (상위 5명) ===\n");
    int customer_sales[MAX_CUSTOMERS];
    for (int i = 0; i < customer_count; i++) {
        customer_sales[i] = get_customer_total(customers[i].customer_id);
    }
    
    // 간단한 정렬
    for (int i = 0; i < customer_count - 1; i++) {
        for (int j = 0; j < customer_count - i - 1; j++) {
            if (customer_sales[j] < customer_sales[j + 1]) {
                int temp_sales = customer_sales[j];
                customer_sales[j] = customer_sales[j + 1];
                customer_sales[j + 1] = temp_sales;
                
                Customer temp_customer = customers[j];
                customers[j] = customers[j + 1];
                customers[j + 1] = temp_customer;
            }
        }
    }
    
    display_count = (customer_count > 5) ? 5 : customer_count;
    for (int i = 0; i < display_count; i++) {
        printf("%d위. %s (ID: %d): %d원\n", i + 1, customers[i].name, customers[i].customer_id, customer_sales[i]);
    }
    
    printf("\n");
    pause_for_user();
}

// 일일 총 매출 계산
int get_daily_total(time_t date) {
    struct tm* date_info = localtime(&date);
    int total = 0;
    
    for (int i = 0; i < sale_count; i++) {
        struct tm* sale_date = localtime(&sales[i].sale_time);
        if (sale_date->tm_year == date_info->tm_year &&
            sale_date->tm_mon == date_info->tm_mon &&
            sale_date->tm_mday == date_info->tm_mday) {
            total += sales[i].amount;
        }
    }
    
    return total;
}

// 월간 총 매출 계산
int get_monthly_total(int year, int month) {
    int total = 0;
    
    for (int i = 0; i < sale_count; i++) {
        struct tm* sale_date = localtime(&sales[i].sale_time);
        if (sale_date->tm_year + 1900 == year &&
            sale_date->tm_mon + 1 == month) {
            total += sales[i].amount;
        }
    }
    
    return total;
}

// PC별 총 매출 계산
int get_pc_total(int pc_number) {
    int total = 0;
    
    for (int i = 0; i < sale_count; i++) {
        if (sales[i].pc_number == pc_number) {
            total += sales[i].amount;
        }
    }
    
    return total;
}

// 고객별 총 매출 계산
int get_customer_total(int customer_id) {
    int total = 0;
    
    for (int i = 0; i < sale_count; i++) {
        if (sales[i].customer_id == customer_id) {
            total += sales[i].amount;
        }
    }
    
    return total;
}

// 금액 검증
int validate_amount(int amount) {
    return (amount >= -1000000 && amount <= 1000000); // 환불을 위한 음수 허용
}

// 결제 방법 검증
int validate_payment_type(const char* payment_type) {
    return (strcmp(payment_type, PAYMENT_CASH) == 0 ||
            strcmp(payment_type, PAYMENT_CARD) == 0);
}
