/*
 * main.c - 알레르기 맞춤형 메뉴 추천 키오스크 (7조)
 * 담당: 팀원 전원
 *
 * 프로그램 흐름
 *   준비    menu.txt에서 메뉴와 남은 수량 읽기   F2 menu_data.c (윤완)
 *   손님마다 아래 STEP 1~4를 반복한다 (주문 번호 1번, 2번, ...)
 *   STEP 1  알레르기 성분 선택                   F1 allergy.c   (김준서)
 *   STEP 2  안전 메뉴 필터링 + 정렬              F3 filter.c    (추민경), F6 sort.c (팀원 전원)
 *   STEP 3  메뉴 선택 · 장바구니                 F4 cart.c      (한찬승)
 *   STEP 4  결제 · 영수증                        F5 payment.c   (추민경)
 *           주문 접수 · 남은 수량 안내           F7 order.c     (팀원 전원)
 *   영업 종료  받은 주문 수, 매출, 남은 수량 출력  F7 order.c
 */
#include "kiosk.h"

 /* 손님 한 명의 주문을 처음부터 끝까지 받는다.
    결제한 금액을 돌려준다. (주문하지 않고 끝나면 0) */
static int serve_customer(Menu menus[], int menu_count, int order_no)
{
    Menu* safe[MAX_MENU];                   /* 안전한 메뉴만 가리키는 포인터 배열 */
    int selected[ALLERGY_COUNT];            /* 고른 알레르기 성분 (1 = 선택) */
    int safe_count, view, total;
    Cart cart;

    printf("\n──────────────── 주문 %d번 ────────────────\n", order_no);

    /* STEP 1: 알레르기 성분 선택 (F1) */
    select_allergies(selected);

    /* STEP 2: 안전 메뉴 필터링 (F3) + 정렬 (F6) */
    safe_count = filter_safe_menus(menus, menu_count, selected, safe);
    if (count_in_stock(safe, safe_count) == 0) {
        printf("\n※ 지금 주문할 수 있는 메뉴가 없습니다. 직원에게 문의해 주세요.\n");
        return 0;
    }
    view = choose_view();
    sort_menus(safe, safe_count, view);

    cart_init(&cart);
    printf("\n[2단계] 주문 가능한 메뉴\n");
    print_menu_list(safe, safe_count, view, &cart);

    /* STEP 3: 메뉴 선택 · 장바구니 (F4) */
    take_orders(&cart, safe, safe_count, view);

    /* STEP 4: 결제 · 영수증 (F5) + 주문 접수 · 남은 수량 안내 (F7) */
    printf("\n");
    total = calc_total(&cart);
    if (cart.count == 0) {
        printf("주문한 메뉴가 없습니다.\n");
    }
    else {
        write_receipt(stdout, &cart, order_no);
        if (save_receipt(&cart, RECEIPT_FILE, order_no))
            printf("(영수증을 %s 파일에 저장했습니다.)\n", RECEIPT_FILE);
        complete_order(&cart, order_no);
    }

    cart_free(&cart);
    return total;
}

int main(void)
{
    Menu menus[MAX_MENU];                   /* 전체 메뉴 (구조체 배열) */
    int menu_count, sales;
    int order_no = 1;                       /* 다음에 받을 주문 번호 */
    int total_sales = 0;                    /* 영업 중 받은 금액 합계 */

    setup_console();
    printf("==========================================\n");
    printf("     알레르기 맞춤형 메뉴 추천 키오스크\n");
    printf("==========================================\n");

    /* 준비: 메뉴 데이터 읽기 (F2) */
    menu_count = load_menus(MENU_FILE, menus, MAX_MENU);
    if (menu_count == 0) {
        printf("등록된 메뉴가 없어 프로그램을 종료합니다.\n");
        return 1;
    }

    /* 손님이 올 때마다 주문을 받는다. 남은 수량은 손님이 바뀌어도 이어진다. */
    do {
        sales = serve_customer(menus, menu_count, order_no);
        if (sales > 0) {                    /* 결제까지 끝난 주문만 번호를 넘긴다 */
            total_sales += sales;
            order_no++;
        }
    } while (ask_next_order(menus, menu_count));

    /* 영업 종료 (F7) */
    print_day_summary(order_no - 1, total_sales, menus, menu_count);
    return 0;
}
