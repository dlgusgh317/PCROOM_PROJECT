#include "pc_management.h"
#include "ui.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// PC 추가
int add_pc(int pc_number) {
    if (pc_count >= MAX_PCS) {
        return 0; // 최대 PC 수 초과
    }
    
    // 중복 PC 번호 확인
    if (search_pc_by_number(pc_number) != -1) {
        return 0; // 이미 존재하는 PC 번호
    }
    
    pcs[pc_count].pc_number = pc_number;
    strcpy(pcs[pc_count].status, PC_STATUS_AVAILABLE);
    pcs[pc_count].current_user_id = -1;  // 사용 안함
    pcs[pc_count].remaining_minutes = 0;  // 남은 시간 없음
    
    pc_count++;
    save_data_to_file();
    
    return 1;
}

// PC 정보 업데이트
int update_pc(int pc_number) {
    int index = search_pc_by_number(pc_number);
    if (index == -1) {
        return 0; // PC를 찾을 수 없음
    }
    
    // PC 정보 업데이트 (현재는 번호만 확인)
    
    save_data_to_file();
    return 1;
}

// PC 삭제
int remove_pc(int pc_number) {
    int index = search_pc_by_number(pc_number);
    if (index == -1) {
        return 0; // PC를 찾을 수 없음
    }
    
    // PC 배열에서 삭제 (뒤의 항목들을 앞으로 이동)
    for (int i = index; i < pc_count - 1; i++) {
        pcs[i] = pcs[i + 1];
    }
    pc_count--;
    
    save_data_to_file();
    return 1;
}

// PC 찾기
PC* find_pc(int pc_number) {
    int index = search_pc_by_number(pc_number);
    if (index == -1) {
        return NULL;
    }
    return &pcs[index];
}

// PC 정보 가져오기 (find_pc의 별칭)
PC* get_pc_info(int pc_number) {
    return find_pc(pc_number);
}

// PC 목록 출력
void list_pcs() {
    display_pc_list();
}

// PC 상태 업데이트
int update_pc_status(int pc_number, const char* new_status) {
    int index = search_pc_by_number(pc_number);
    if (index == -1) {
        return 0;
    }
    
    strcpy(pcs[index].status, new_status);
    
    save_data_to_file();
    return 1;
}

// PC 수익 업데이트 (더 이상 사용되지 않음 - Sales 테이블에서 집계)
int update_pc_earnings(int pc_number, int additional_earnings) {
    // 이 함수는 하위 호환성을 위해 유지되지만, 실제로는 아무 작업도 하지 않습니다.
    // PC별 수익은 Sales 데이터를 집계하여 계산해야 합니다.
    return 1;
}

// PC 상태 검증
int validate_pc_status(const char* status) {
    return (strcmp(status, PC_STATUS_AVAILABLE) == 0 ||
            strcmp(status, PC_STATUS_IN_USE) == 0 ||
            strcmp(status, PC_STATUS_MAINTENANCE) == 0);
}

// PC 사용 가능 여부 확인
int is_pc_available(int pc_number) {
    PC* pc = find_pc(pc_number);
    if (pc == NULL) return 0;
    return strcmp(pc->status, PC_STATUS_AVAILABLE) == 0;
}

// PC 사용 중 여부 확인
int is_pc_in_use(int pc_number) {
    PC* pc = find_pc(pc_number);
    if (pc == NULL) return 0;
    return strcmp(pc->status, PC_STATUS_IN_USE) == 0;
}

// ============= UI 관련 함수 =============

// PC 상태 변경 UI
void change_pc_status() {
    clear_screen();
    printf("\n");
    
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╔═══════════════════════════════════════════════════════════════════════════╗\n");
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  ║                        🔄 PC 상태 변경 🔄                                  ║\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  ╚═══════════════════════════════════════════════════════════════════════════╝\n");
    reset_color();
    printf("\n");
    
    int pc_number = get_user_number("PC 번호");
    
    PC* pc = find_pc(pc_number);
    if (pc == NULL) {
        show_error_message("해당 PC를 찾을 수 없습니다.");
        pause_for_user();
        return;
    }
    
    printf("\n");
    set_color(COLOR_BRIGHT_CYAN);
    printf("  현재 상태: ");
    reset_color();
    printf("%s\n\n", pc->status);
    
    set_color(COLOR_BRIGHT_YELLOW);
    printf("  새로운 상태를 선택하세요:\n");
    reset_color();
    set_color(COLOR_BRIGHT_GREEN);
    printf("    1. Available (사용 가능)\n");
    set_color(COLOR_BRIGHT_RED);
    printf("    2. In Use (사용 중)\n");
    set_color(COLOR_YELLOW);
    printf("    3. Maintenance (점검 중)\n");
    reset_color();
    
    int choice = get_user_number("\n  선택");
    
    const char* new_status;
    switch (choice) {
        case 1:
            new_status = PC_STATUS_AVAILABLE;
            break;
        case 2:
            new_status = PC_STATUS_IN_USE;
            break;
        case 3:
            new_status = PC_STATUS_MAINTENANCE;
            break;
        default:
            show_error_message("잘못된 선택입니다.");
            pause_for_user();
            return;
    }
    
    if (update_pc_status(pc_number, new_status)) {
        show_success_message("PC 상태가 성공적으로 변경되었습니다.");
    } else {
        show_error_message("PC 상태 변경에 실패했습니다.");
    }
    
    pause_for_user();
}


