/*
 * kiosk.h - 공통 헤더 (상수, 구조체, 함수 선언)
 * 담당: 팀원 전원
 *
 * 모든 .c 파일은 이 헤더를 맨 먼저 include 한다.
 */
#ifndef KIOSK_H
#define KIOSK_H

 /* Visual Studio에서 fopen, strtok, sprintf 등을 쓸 때 나는 C4996 오류를 막는다.
    다른 헤더보다 먼저 정의해야 하므로 이 파일 맨 위에 둔다. */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

    /* Visual Studio: 한글 문자열을 UTF-8로 컴파일한다. (콘솔 설정은 util.c 참고) */
#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- 상수 ---------- */
#define MAX_MENU        30          /* 최대 메뉴 개수 */
#define ALLERGY_COUNT    6          /* 알레르기 성분 개수 */
#define NAME_LEN        64          /* 메뉴 이름 최대 길이 (바이트) */
#define CATEGORY_LEN    32          /* 카테고리 이름 최대 길이 (바이트) */
#define MAX_QUANTITY    99          /* 한 메뉴를 담을 수 있는 최대 수량 */
#define MAX_STOCK      999          /* menu.txt에 적을 수 있는 최대 남은 수량 */
#define DEFAULT_STOCK   10          /* menu.txt에 남은 수량이 없을 때 쓰는 값 */
#define LINE_LEN       256          /* 입력 한 줄, 파일 한 줄 최대 길이 */

#define MENU_FILE      "menu.txt"       /* 메뉴 데이터 파일 */
#define RECEIPT_FILE   "receipt.txt"    /* 영수증 저장 파일 */

/* 메뉴 보기 방식 (F6 메뉴 정렬) */
#define VIEW_CATEGORY    1          /* 카테고리별 */
#define VIEW_PRICE_ASC   2          /* 가격 낮은 순 */
#define VIEW_PRICE_DESC  3          /* 가격 높은 순 */

/* ---------- 구조체 ---------- */

/* 메뉴 하나의 정보를 하나로 묶어 저장한다. */
typedef struct {
    char name[NAME_LEN];            /* 메뉴 이름 */
    char category[CATEGORY_LEN];    /* 카테고리 (음료, 디저트, 식사) */
    int  price;                     /* 가격 (원) */
    int  stock;                     /* 남은 수량 (0이면 품절) */
    int  allergy[ALLERGY_COUNT];    /* 들어 있는 알레르기 성분 (1 = 들어 있음) */
} Menu;

/* 장바구니에 담긴 항목 하나 */
typedef struct {
    Menu* menu;                     /* 메뉴 데이터를 가리키는 포인터 */
    int   quantity;                 /* 수량 */
} CartItem;

/* 장바구니: 담긴 항목 수만큼 메모리를 동적으로 할당한다. */
typedef struct {
    CartItem* items;                /* realloc으로 늘리는 배열 */
    int       count;                /* 담긴 항목 수 */
} Cart;

/* ---------- F1 알레르기 성분 선택 : allergy.c (김준서) ---------- */
extern const char* const ALLERGY_NAMES[ALLERGY_COUNT];
void select_allergies(int selected[]);
void print_selected_allergies(const int selected[]);
int  find_allergy(const char* name);

/* ---------- F2 메뉴 데이터 관리 : menu_data.c (윤완) ---------- */
int  load_menus(const char* filename, Menu menus[], int max_count);

/* ---------- F3 알레르기 메뉴 필터링 : filter.c (추민경) ---------- */
int  is_safe_menu(const Menu* menu, const int selected[]);
int  filter_safe_menus(Menu menus[], int count, const int selected[], Menu* safe[]);
void print_menu_list(Menu* list[], int count, int view, const Cart* cart);

/* ---------- F4 메뉴 선택 및 장바구니 : cart.c (한찬승) ---------- */
void cart_init(Cart* cart);
int  cart_quantity_of(const Cart* cart, const Menu* menu);
int  cart_add(Cart* cart, Menu* menu, int quantity);
void cart_print(const Cart* cart);
void take_orders(Cart* cart, Menu* list[], int count, int view);
void cart_free(Cart* cart);

/* ---------- F5 결제 및 영수증 출력 : payment.c (추민경) ---------- */
int  calc_total(const Cart* cart);
void write_receipt(FILE* out, const Cart* cart, int order_no);
int  save_receipt(const Cart* cart, const char* filename, int order_no);

/* ---------- F6 메뉴 정렬 : sort.c (팀원 전원) ---------- */
int  choose_view(void);
void sort_by_price(Menu* list[], int count, int ascending);
void sort_by_category(Menu* list[], int count);
void sort_menus(Menu* list[], int count, int view);

/* ---------- F7 주문 접수 및 남은 수량 안내 : order.c (팀원 전원) ---------- */
int  count_in_stock(Menu* list[], int count);
void complete_order(Cart* cart, int order_no);
void print_stock_report(Menu menus[], int count);
int  ask_next_order(Menu menus[], int count);
void print_day_summary(int order_count, int total_sales, Menu menus[], int menu_count);

/* ---------- 공통 보조 함수 : util.c (팀원 전원) ---------- */
void setup_console(void);
void read_line(char* buf, int size);
int  read_int(const char* prompt, int min_value, int max_value);
void trim(char* s);
int  display_width(const char* s);
void print_padded(FILE* out, const char* s, int width, char fill);
void format_price(int price, char* buf);

#endif /* KIOSK_H */