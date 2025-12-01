#ifndef SALES_MANAGEMENT_H
#define SALES_MANAGEMENT_H

#include "../include/common.h"

// 매출 관리 함수 선언
int record_sale(int customer_id, int pc_number, int amount, const char* payment_type);
void display_daily_sales();
void display_monthly_sales();
void display_pc_sales();
void display_customer_sales();
void generate_sales_report();
int get_daily_total(time_t date);
int get_monthly_total(int year, int month);
int get_pc_total(int pc_number);
int get_customer_total(int customer_id);

// UI 관련 매출 관리 함수
void display_daily_sales_ui();
void display_monthly_sales_ui();
void display_pc_sales_ui();
void display_customer_sales_ui();
void generate_sales_report_ui();

// 매출 검증 함수
int validate_amount(int amount);
int validate_payment_type(const char* payment_type);

#endif // SALES_MANAGEMENT_H
