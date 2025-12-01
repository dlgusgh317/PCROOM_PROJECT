#ifndef CUSTOMER_MANAGEMENT_H
#define CUSTOMER_MANAGEMENT_H

#include "../include/common.h"

// 고객 관리 함수 선언
int register_customer(const char* name, const char* phone);
int register_customer_with_login(const char* login_id, const char* password, const char* name, const char* gender, const char* phone);
int update_customer(int customer_id, const char* name, const char* phone);
int delete_customer(int customer_id);
Customer* find_customer(int customer_id);
Customer* find_customer_by_phone(const char* phone);
void list_customers();
void get_customer_stats(int customer_id);
int update_customer_usage(int customer_id, int usage_time, int payment);

// UI 관련 고객 관리 함수
void register_new_customer();
void edit_customer_info();
void delete_customer_ui();
void search_customer();
void show_customer_statistics();

// 고객 검증 함수
int validate_customer_name(const char* name);

#endif // CUSTOMER_MANAGEMENT_H
