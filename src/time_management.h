#ifndef TIME_MANAGEMENT_H
#define TIME_MANAGEMENT_H

#include "../include/common.h"

// 시간 관리 함수 선언
int purchase_time_ticket(int customer_id, int pc_number, int hours);
int start_pc_session(int ticket_id);
int end_pc_session(int ticket_id);
int extend_time(int ticket_id, int additional_hours);
int refund_time(int ticket_id);
Usage* get_ticket_info(int ticket_id);
void display_active_tickets();
void display_ticket_history();
int calculate_remaining_time(int ticket_id);
int calculate_used_time(int ticket_id);

// UI 관련 시간 관리 함수
void purchase_time_ticket_ui();
void start_pc_session_ui();
void end_pc_session_ui();
void extend_time_ui();
void refund_time_ui();
void display_active_tickets_ui();
void display_ticket_history_ui();

// 키오스크 전용 함수
void purchase_time_ticket_kiosk();
void purchase_time_ticket_for_seat(int pc_number);
void start_pc_session_for_seat(int pc_number);
void end_pc_session_for_customer();

// 이용권 검증 함수
int validate_hours(int hours);
int is_ticket_active(int ticket_id);
int is_ticket_expired(int ticket_id);

#endif // TIME_MANAGEMENT_H
