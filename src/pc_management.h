#ifndef PC_MANAGEMENT_H
#define PC_MANAGEMENT_H

#include "../include/common.h"

// PC 관리 함수 선언
int add_pc(int pc_number);
int update_pc(int pc_number);
int remove_pc(int pc_number);
PC* find_pc(int pc_number);
PC* get_pc_info(int pc_number);
void list_pcs();
int update_pc_status(int pc_number, const char* new_status);
int update_pc_earnings(int pc_number, int additional_earnings); // 더 이상 사용되지 않음 (하위 호환성)

// UI 관련 PC 관리 함수
void change_pc_status();

// PC 검증 함수
int validate_pc_status(const char* status);
int is_pc_available(int pc_number);
int is_pc_in_use(int pc_number);

#endif // PC_MANAGEMENT_H

