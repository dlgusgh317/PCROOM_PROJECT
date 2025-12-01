# GitHub 업로드 가이드

이 프로젝트를 GitHub에 업로드하는 방법입니다.

## 준비사항

1. **Git 설치 확인**
   - Git이 설치되어 있지 않다면: https://git-scm.com/download/win 에서 다운로드

2. **GitHub 계정 설정**
   - Personal Access Token 생성 (권장)
     - https://github.com/settings/tokens 에서 생성
     - `repo` 권한 필요

## 자동 업로드 (권장)

### 방법 1: 배치 파일 사용
프로젝트 폴더에서 `upload_to_github.bat` 파일을 더블클릭하여 실행하세요.

### 방법 2: PowerShell 스크립트 사용
PowerShell에서 다음 명령어를 실행하세요:
```powershell
.\upload_to_github.ps1
```

## 수동 업로드

명령 프롬프트(CMD) 또는 PowerShell에서 프로젝트 폴더로 이동한 후:

```bash
# 1. Git 리포지토리 초기화
git init

# 2. 리모트 리포지토리 추가
git remote add origin https://github.com/dlgusgh317/PCROOM_PROJECT.git

# 3. 모든 파일 추가
git add .

# 4. 커밋
git commit -m "Initial commit: PC방 관리 프로그램 전체 프로젝트"

# 5. 기본 브랜치를 main으로 설정
git branch -M main

# 6. GitHub에 푸시
git push -u origin main
```

## 인증

GitHub에 푸시할 때 인증이 필요합니다:
- 사용자 이름: GitHub 사용자 이름
- 비밀번호: Personal Access Token (일반 비밀번호가 아님)

Personal Access Token 생성 방법:
1. https://github.com/settings/tokens 접속
2. "Generate new token" 클릭
3. `repo` 권한 선택
4. 토큰 생성 후 복사하여 비밀번호 입력 시 사용

## 리포지토리 정보

- URL: https://github.com/dlgusgh317/PCROOM_PROJECT.git
- 웹 페이지: https://github.com/dlgusgh317/PCROOM_PROJECT

## 문제 해결

### Git이 설치되어 있지 않은 경우
- https://git-scm.com/download/win 에서 Git을 다운로드하고 설치
- 설치 후 컴퓨터를 재시작

### 인증 오류
- Personal Access Token을 사용하세요 (일반 비밀번호 아님)
- 토큰에 `repo` 권한이 있는지 확인

### 리포지토리가 이미 존재하는 경우
- GitHub 웹에서 리포지토리가 비어있으면 위 방법 사용 가능
- 이미 파일이 있다면 `git pull` 먼저 실행

