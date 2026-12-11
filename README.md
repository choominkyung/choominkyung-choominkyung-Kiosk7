# 알레르기 맞춤형 메뉴 추천 키오스크 (7조 C언어 팀 프로젝트)

알레르기 성분을 고르면 그 성분이 들어간 메뉴를 빼고 안전한 메뉴만 보여 주고,
장바구니에 담아 영수증까지 출력하는 프로그램입니다.

## 담당자별 파일

| 담당 | 파일 | 기능 (제안서 기능 번호) |
|---|---|---|
| 김준서 | allergy.c | F1 알레르기 성분 선택 |
| 윤완 | menu_data.c, menu.txt | F2 메뉴 데이터 관리 |
| 추민경 | filter.c | F3 알레르기 메뉴 필터링 |
| 한찬승 | cart.c | F4 메뉴 선택 및 장바구니 |
| 추민경 | payment.c | F5 결제 및 영수증 출력 |
| 팀원 전원 | sort.c | F6 메뉴 정렬 (가격순 정렬, 카테고리별 분류) |
| 팀원 전원 | main.c, util.c, kiosk.h | 전체 흐름, 공통 함수, 상수·구조체 정의 |

### 사람별 함수

**김준서 - allergy.c**
- select_allergies() : 성분 목록을 보여 주고 여러 개를 한 줄로 입력받음 (예: 1 3)
- print_selected_allergies() : 고른 성분 출력 (▶ 선택한 알레르기 성분: 우유, 땅콩)
- find_allergy() : 성분 이름으로 번호 찾기 (menu.txt를 읽을 때 사용)

**윤완 - menu_data.c, menu.txt**
- load_menus() : menu.txt를 한 줄씩 읽어 Menu 구조체 배열에 저장, 파일이 없으면 기본 메뉴 사용
- parse_menu_line() : "카테고리|이름|가격|성분" 한 줄을 나누고 형식 검사

**추민경 - filter.c**
- is_safe_menu() : 고른 성분이 하나라도 들어 있으면 0, 없으면 1
- filter_safe_menus() : 안전한 메뉴의 주소만 포인터 배열 safe[]에 모음
- print_menu_list() : "1. 아메리카노 ...... 3,000원" 형태로 출력 (카테고리별 보기면 제목 표시)

**한찬승 - cart.c**
- cart_add() : 장바구니에 담기 (항목 수만큼 realloc, 같은 메뉴면 포인터로 수량만 늘림)
- cart_print() : 장바구니 목록과 합계 확인
- take_orders() : 메뉴 번호·수량 입력, 더 주문하면 반복
- cart_init(), cart_free() : 장바구니 시작, 메모리 해제

**추민경 - payment.c**
- calc_total() : 가격 x 수량의 합
- write_receipt() : 영수증 출력 (화면과 파일에 같은 함수를 씀)
- save_receipt() : 영수증을 receipt.txt로 저장

**팀원 전원 - sort.c, main.c, util.c, kiosk.h**
- choose_view(), sort_by_price(), sort_by_category() : 보기 방식 선택과 정렬 (버블 정렬, 포인터 교환)
- main() : STEP 1~4 전체 흐름
- read_int(), read_line(), display_width(), format_price() : 입력 검사, 한글 칸 맞춤, 가격 쉼표 표시

## 팀 작업 방법 (Git 브랜치로 작업하기)

이 섹션은 **처음 프로젝트에 참여하는 사람도 그대로 따라 할 수 있도록** 순서대로 적었습니다.
핵심은 하나입니다. **main 브랜치에는 직접 올리지 않고, 각자 자기 브랜치에서 작업한 뒤 PR(Pull Request)로 합칩니다.**

### 0. 준비물
- GitHub 계정 (팀 저장소에 초대받은 상태)
- Git 설치 (확인: 터미널에 `git --version` 입력)
- 팀 저장소 주소 (예: `https://github.com/팀장아이디/저장소이름.git`)

### 1. 저장소 처음 받기 (처음 한 번만)
```
git clone 저장소주소
cd 저장소이름
```

### 2. 작업 시작 전에 항상 main 최신으로 맞추기
작업을 시작하기 전에 매번 아래를 실행합니다. 다른 사람이 올린 내용을 먼저 받아 와야 충돌이 줄어듭니다.
```
git checkout main
git pull origin main
```

### 3. 내 브랜치 만들기
브랜치 이름은 아래 표를 그대로 씁니다.

| 담당 | 파일 | 브랜치 이름 |
|---|---|---|
| 김준서 | allergy.c | feature/allergy |
| 윤완 | menu_data.c | feature/menu-data |
| 추민경 | filter.c | feature/filter |
| 한찬승 | cart.c | feature/cart |
| 추민경 | payment.c | feature/payment |
| 팀원 전원 (1명 정하기) | sort.c | feature/sort |
| 팀원 전원 (1명 정하기, 마지막에 합치기) | main.c | feature/main |
| 팀원 전원 (1명 정하기) | util.c | feature/util |

※ 담당이 "팀원 전원"인 파일은 팀에서 누가 맡을지 한 명을 정한 뒤, 그 사람이 위 이름으로 브랜치를 만듭니다.

```
git checkout -b feature/cart
```
`-b`는 "새 브랜치를 만들고 바로 그 브랜치로 이동"한다는 뜻입니다.
내가 지금 어느 브랜치에 있는지는 `git branch`를 치면 `*` 표시로 알 수 있습니다.

### 4. 내 파일만 수정하기
- **본인 담당 파일만** 수정합니다. 다른 사람 파일은 건드리지 않습니다.
- 함수 안의 `/* TODO */` 부분을 채우고, 함수 이름과 반환값은 README에 적힌 대로 맞춥니다.
- kiosk.h의 구조체와 상수를 그대로 사용합니다. **kiosk.h를 고쳐야 하면 먼저 팀장에게 알립니다.**

### 5. 컴파일해서 에러 없는지 확인하기
```
gcc -Wall -c 내파일.c
```
예: `gcc -Wall -c cart.c`
에러가 없으면 `내파일.o`가 생깁니다. 경고(warning)도 가능하면 없애 주세요.

### 6. 저장하고 올리기 (commit → push)
```
git status
git add 내파일.c
git commit -m "feat: 장바구니 기능 구현"
git push origin feature/cart
```
- `git status`: 어떤 파일이 바뀌었는지 확인합니다.
- `git add`: 올릴 파일을 고릅니다. `git add .`은 쓰지 말고 **내 파일 이름만** 적습니다.
- `git commit -m "..."`: 무엇을 했는지 짧게 적습니다. (예: `feat: 알레르기 메뉴 필터링 구현`)
- `git push origin feature/cart`: 내 브랜치를 GitHub에 올립니다.

### 7. PR(Pull Request) 만들기 (GitHub 웹사이트에서)
1. 팀 저장소 페이지에 들어갑니다.
2. 상단에 "Compare & pull request" 버튼이 보이면 누릅니다. 안 보이면 "Pull requests" 탭 → "New pull request"를 누릅니다.
3. base(받는 쪽)는 **main**, compare(보내는 쪽)는 **내 브랜치**(예: feature/cart)로 고릅니다.
4. 제목과 설명을 적습니다. (예: "장바구니 기능 구현 - cart.c")
5. "Create pull request"를 누릅니다.

### 8. 팀장 확인 후 병합 (팀장만 해당)
1. 팀장이 PR을 열고 "Files changed" 탭에서 내용을 확인합니다.
2. 이상이 없으면 "Merge pull request" → "Confirm merge"를 누릅니다.
3. 병합이 끝나면 PR 작성자에게 알리고 내 브랜치는 삭제해도 됩니다.

### 9. 다른 사람이 올린 내용 내 브랜치에 가져오기
다른 팀원의 PR이 main에 합쳐지면, 내 작업 중인 브랜치에도 그 내용을 받아 옵니다.
```
git checkout feature/cart
git pull origin main
```
이 과정은 작업 중간에 여러 번 해도 괜찮습니다.

### 10. 충돌(conflict)이 났을 때
`git pull`을 했는데 "CONFLICT"라는 메시지가 나오면 같은 줄을 두 사람이 고친 것입니다.
1. 파일을 열면 `<<<<<<<`, `=======`, `>>>>>>>` 표시가 보입니다.
2. 어느 쪽 내용을 남길지 정하고 표시를 지웁니다.
3. 저장한 뒤 아래를 실행합니다.
```
git add 충돌난파일.c
git commit -m "fix: 충돌 해결"
git push origin feature/cart
```
잘 모르겠으면 혼자 해결하려 하지 말고 팀장에게 물어보세요.

## 주의사항 (꼭 읽어 주세요)

- **main에 직접 push하지 않습니다.** 항상 내 브랜치에서 PR을 올립니다.
- **다른 사람 파일은 수정하지 않습니다.** 필요하면 그 사람에게 요청합니다.
- **kiosk.h는 함부로 고치지 않습니다.** 고쳐야 하면 팀 단톡방에 먼저 알립니다.
- **`git add .` 대신 파일 이름을 적습니다.** 실수로 다른 파일이나 실행 파일이 올라가는 것을 막기 위해서입니다.
- **작업 시작 전에는 항상 `git checkout main` → `git pull origin main`을 먼저 합니다.**
- **main.c는 마지막에 합칩니다.** 다른 파일이 모두 병합된 뒤 팀장이 작업합니다.

## 작업 순서 한눈에 보기

```
[준비] git clone → 저장소 받기
  ↓
[시작] git checkout main → git pull origin main
  ↓
[브랜치] git checkout -b feature/내파일
  ↓
[작업] 내 .c 파일 작성 → gcc -Wall -c 로 컴파일 확인
  ↓
[올리기] git add 내파일.c → git commit → git push origin feature/내파일
  ↓
[PR] GitHub에서 Pull Request 생성 (base: main)
  ↓
[병합] 팀장 확인 후 Merge
  ↓
[반영] git checkout 내브랜치 → git pull origin main
```

## 컴파일하고 실행하기

모든 파일을 한 폴더에 두고 컴파일합니다. menu.txt는 실행하는 폴더에 있어야 합니다.
(없으면 menu_data.c 안에 있는 기본 메뉴로 실행됩니다.)

**gcc (리눅스, 맥, 윈도우 MinGW)**

    gcc -Wall -o kiosk main.c util.c allergy.c menu_data.c filter.c cart.c payment.c sort.c
    ./kiosk

**Visual Studio**
1. 새 프로젝트 → 빈 프로젝트
2. 이 폴더의 파일을 모두 프로젝트 폴더(.vcxproj 파일이 있는 폴더)에 복사
3. 솔루션 탐색기 → 소스 파일 → 추가 → 기존 항목 → .c 파일 8개 선택, 헤더 파일에는 kiosk.h 추가
4. Ctrl + F5로 실행

**Dev-C++**
1. 파일 → 새로 만들기 → 프로젝트 → Console Application, C 프로젝트 선택
2. 자동으로 생긴 main.c는 프로젝트에서 빼고, 프로젝트 → 프로젝트에 추가로 .c 파일 8개와 kiosk.h 추가
3. menu.txt를 프로젝트 폴더에 두고 F11로 실행
- 폴더 경로에 한글이 있으면 Dev-C++에서 컴파일 오류가 날 수 있습니다.

**한글이 깨져 보이면**
- 소스 파일은 UTF-8(BOM)로 저장돼 있고, 윈도우 콘솔은 프로그램이 시작할 때 UTF-8로 바꿉니다.
- Visual Studio에서 깨지면: 프로젝트 속성 → C/C++ → 명령줄 → 추가 옵션에 /utf-8 입력
- menu.txt를 고쳐 저장할 때는 인코딩을 UTF-8로 저장하세요.

## 사용한 C언어 개념 (제안서 6쪽)

| 개념 | 사용한 곳 |
|---|---|
| 제어문 | allergy.c 입력 반복·범위 검사, filter.c 성분 비교 |
| 함수 분리 | 기능별로 .c 파일과 함수를 나눔 |
| 배열과 문자열 | ALLERGY_NAMES, selected[], Menu의 name·category |
| 포인터 | safe[] 포인터 배열, cart.c에서 기존 항목 수량 수정, sort.c 포인터 교환 |
| 구조체 | Menu, CartItem, Cart (kiosk.h) |
| 파일 입출력 | menu_data.c에서 menu.txt 읽기, payment.c에서 receipt.txt 쓰기 |
| 동적 메모리 할당 | cart.c에서 realloc으로 항목 수만큼 할당, cart_free()에서 free |
| 상수 | kiosk.h의 MAX_MENU, ALLERGY_COUNT, MAX_QUANTITY 등 |

## menu.txt 형식

    카테고리|메뉴 이름|가격|알레르기 성분 (쉼표로 구분, 없으면 -)
    음료|카페라떼|4500|우유

쓸 수 있는 성분은 우유, 계란, 땅콩, 밀, 갑각류, 대두입니다.
목록에 없는 성분이 적힌 메뉴는 '안전한 메뉴'로 잘못 보이지 않도록 아예 불러오지 않습니다.

## 실행 예시 (제안서 7쪽 예상 실행 화면)

    ==========================================
         알레르기 맞춤형 메뉴 추천 키오스크
    ==========================================

    [1단계] 알레르기 성분을 선택하세요.
    1. 우유   2. 계란   3. 땅콩
    4. 밀   5. 갑각류   6. 대두
    ※ 여러 개는 띄어 쓰기로 구분하고, 해당 없으면 0을 입력하세요.
    선택 >> 1 3
    ▶ 선택한 알레르기 성분: 우유, 땅콩
    ※ 선택한 성분이 들어 있는 메뉴 6개는 제외했습니다.

    메뉴 보기 방식을 고르세요. (1: 카테고리별 / 2: 가격 낮은 순 / 3: 가격 높은 순)
    보기 방식 >> 2

    [2단계] 주문 가능한 메뉴
    1. 아메리카노 ............... 3,000원
    2. 레몬에이드 ............... 4,000원
    3. 과일 샐러드 .............. 6,500원
    4. 치킨 샌드위치 ............ 7,000원
    메뉴 번호 >> 2
    수량 >> 2
    ▶ 레몬에이드 2개가 장바구니에 담겼습니다.
    더 주문하시겠습니까? (1: 예 / 2: 아니오) >> 2

    ═══ 영 수 증 ═══
    레몬에이드          2개     8,000원
    -----------------------------------
    총 결제 금액                8,000원
    이용해 주셔서 감사합니다.
    (영수증을 receipt.txt 파일로도 저장했습니다.)