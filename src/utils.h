#ifndef UTILS_H
#define UTILS_H

#include "../include/common.h"

// 파일 관련 함수
int load_data_from_file();
int save_data_to_file();
int create_default_files();
int backup_data();
int restore_data();

// 데이터 검증 함수
int validate_pc_number(int pc_number);
int validate_customer_id(int customer_id);
int validate_ticket_id(int ticket_id);
int validate_input_string(const char* input, int max_length);
int validate_phone_number(const char* phone);

// 시간 관련 함수
time_t get_current_time();
char* format_time(time_t time);
char* format_date(time_t time);

// 문자열 관련 함수
void trim_string(char* str);
char* format_currency(int amount);

// 검색 함수
int search_pc_by_number(int pc_number);
int search_customer_by_id(int customer_id);
int search_customer_by_phone(const char* phone);
int search_customer_by_login_id(const char* login_id);
int search_ticket_by_id(int ticket_id);

// 메모리 관리 함수
void initialize_arrays();

// 시스템 관련 함수
void initialize_system();
void cleanup_system();
void initialize_pcs();
int get_next_pc_number();
int get_next_customer_id();
int get_next_ticket_id();
int get_next_sale_id();

#endif // UTILS_H
