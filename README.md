# PC방 관리 프로그램

Visual Studio 2022와 C언어로 개발된 PC방 관리 시스템입니다.

## 주요 기능

- **PC 관리**: PC 등록/수정/삭제, 상태 관리, 사양 정보 관리
- **고객 관리**: 회원/비회원 관리, 고객 검색, 통계 조회
- **시간 관리**: 시간권 구매, PC 사용 시작/종료, 시간 연장/환불
- **매출 관리**: 자동 매출 기록, 일일/월간 매출 조회, 통계 리포트
- **시스템 관리**: 데이터 백업/복원, 시스템 초기화

## 시스템 요구사항

- **OS**: Windows 10/11 (x64)
- **IDE**: Visual Studio 2022
- **언어**: C언어 (ANSI C 표준)
- **컴파일러**: MSVC (Microsoft Visual C++)

## 프로젝트 구조

```
PC_Cafe_Manager/
├── include/
│   └── common.h              # 공통 헤더
├── src/
│   ├── main.c                # 메인 프로그램
│   ├── pc_management.c/h     # PC 관리 모듈
│   ├── customer_management.c/h # 고객 관리 모듈
│   ├── time_management.c/h   # 시간 관리 모듈
│   ├── sales_management.c/h  # 매출 관리 모듈
│   ├── utils.c/h             # 유틸리티 함수
│   ├── ui.c/h                # 사용자 인터페이스
│   └── kiosk_ui.c/h          # 키오스크 UI
├── data/                      # 데이터 파일
│   ├── pc_info.txt
│   ├── customer_info.txt
│   ├── usages.txt
│   └── sales.txt
├── PC_Cafe_Manager.sln       # Visual Studio 솔루션
└── PC_Cafe_Manager.vcxproj   # Visual Studio 프로젝트
```

## 빌드 및 실행

### Visual Studio에서 실행
1. `PC_Cafe_Manager.sln` 파일을 Visual Studio 2022에서 엽니다.
2. 빌드 (F7) 또는 `Ctrl+Shift+B`
3. 실행 (F5) 또는 `Ctrl+F5`

### 배치 파일로 빌드 및 실행
- `build.bat` 또는 `build.ps1`: 프로젝트 빌드
- `run.bat` 또는 `run_program.bat`: 프로그램 실행
- `quick_build_and_run.ps1`: 빌드 후 즉시 실행

## 데이터 관리

프로그램은 다음 파일에 데이터를 저장합니다:
- `data/pc_info.txt`: PC 정보
- `data/customer_info.txt`: 고객 정보
- `data/usages.txt`: 시간권 정보
- `data/sales.txt`: 매출 로그

## 라이선스

이 프로젝트는 교육 목적으로 개발되었습니다.

## 개발자

- 개발일: 2025년
- 버전: 1.0

## 관련 문서

- [프로젝트 완료 보고서](프로젝트_완료_보고서.md)
- [빌드 가이드](빌드가이드.md)
- [GitHub 업로드 가이드](GitHub_업로드_가이드.md)

