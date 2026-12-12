/*
 * main.c - 알레르기 맞춤형 메뉴 추천 키오스크 (7조)
 * 담당: 팀원 전원
 *
 * 프로그램 흐름
 *   준비    menu.txt에서 메뉴 읽기          F2 menu_data.c (윤완)
 *   STEP 1  알레르기 성분 선택              F1 allergy.c   (김준서)
 *   STEP 2  안전 메뉴 필터링 + 정렬         F3 filter.c    (추민경), F6 sort.c (팀원 전원)
 *   STEP 3  메뉴 선택 · 장바구니            F4 cart.c      (한찬승)
 *   STEP 4  결제 · 영수증                   F5 payment.c   (추민경)
 */
#include "kiosk.h"

int main(void)
{
    Menu menus[MAX_MENU];                   /* 전체 메뉴 (구조체 배열) */
    Menu* safe[MAX_MENU];                   /* 안전한 메뉴만 가리키는 포인터 배열 */
    int selected[ALLERGY_COUNT] = { 0 };    /* 고른 알레르기 성분 (1 = 선택) */
    int menu_count, safe_count, view;
    Cart cart;

    setup_console();
    printf("==========================================\n");
    printf("     알레르기 맞춤형 메뉴 추천 키오스크\n");
    printf("==========================================\n\n");

    /* 준비: 메뉴 데이터 읽기 (F2) */
    menu_count = load_menus(MENU_FILE, menus, MAX_MENU);
    if (menu_count == 0) {
        printf("등록된 메뉴가 없어 프로그램을 종료합니다.\n");
        return 1;
    }

    /* STEP 1: 알레르기 성분 선택 (F1) */
    select_allergies(selected);

    /* STEP 2: 안전 메뉴 필터링 (F3) + 정렬 (F6) */
    safe_count = filter_safe_menus(menus, menu_count, selected, safe);
    if (safe_count == 0) {
        printf("\n※ 주문 가능한 메뉴가 없습니다. 직원에게 문의해 주세요.\n");
        return 0;
    }
    view = choose_view();
    sort_menus(safe, safe_count, view);

    printf("\n[2단계] 주문 가능한 메뉴\n");
    print_menu_list(safe, safe_count, view);

    /* STEP 3: 메뉴 선택 · 장바구니 (F4) */
    cart_init(&cart);
    take_orders(&cart, safe, safe_count, view);

    /* STEP 4: 결제 · 영수증 (F5) */
    printf("\n");
    if (cart.count == 0) {
        printf("주문한 메뉴가 없습니다.\n");
    }
    else {
        write_receipt(stdout, &cart);
        if (save_receipt(&cart, RECEIPT_FILE))
            printf("(영수증을 %s 파일로도 저장했습니다.)\n", RECEIPT_FILE);
    }

    cart_free(&cart);
    return 0;
}
