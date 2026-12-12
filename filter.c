/*
 * filter.c - F3 알레르기 메뉴 필터링
 * 담당: 추민경
 *
 * 고른 알레르기 성분이 하나라도 들어 있는 메뉴는 빼고,
 * 안전한 메뉴의 주소만 포인터 배열 safe[]에 모아 출력한다.
 */
#include "kiosk.h"

#define LIST_WIDTH 34       /* "번호. 메뉴 이름 ...... 가격" 까지의 칸 수 */

 /* 고른 성분이 하나도 없으면 1(안전), 하나라도 있으면 0 */
int is_safe_menu(const Menu* menu, const int selected[])
{
    int i;

    for (i = 0; i < ALLERGY_COUNT; i++)
        if (selected[i] && menu->allergy[i])
            return 0;
    return 1;
}

/* 안전한 메뉴의 주소만 safe[]에 모으고, 그 개수를 돌려준다. */
int filter_safe_menus(Menu menus[], int count, const int selected[], Menu* safe[])
{
    int i, safe_count = 0;

    for (i = 0; i < count; i++)
        if (is_safe_menu(&menus[i], selected))
            safe[safe_count++] = &menus[i];

    if (safe_count < count)
        printf("※ 선택한 성분이 들어 있는 메뉴 %d개는 제외했습니다.\n", count - safe_count);
    return safe_count;
}

/* 메뉴 목록을 "1. 아메리카노 ........ 3,000원  (남은 수량 30개)" 형태로 출력한다.
   남은 수량은 장바구니에 이미 담은 만큼 빼고 보여 주고, 0개면 '품절'로 표시한다.
   카테고리별 보기이면 카테고리가 바뀔 때마다 제목을 붙인다. */
void print_menu_list(Menu* list[], int count, int view, const Cart* cart)
{
    char head[NAME_LEN + 16];
    char price[16];
    int i, width, left;

    for (i = 0; i < count; i++) {
        if (view == VIEW_CATEGORY &&
            (i == 0 || strcmp(list[i]->category, list[i - 1]->category) != 0))
            printf("── %s ──\n", list[i]->category);

        format_price(list[i]->price, price);
        sprintf(head, "%d. %s ", i + 1, list[i]->name);

        /* 가격이 오른쪽 끝에 나란히 오도록 점 개수를 정한다 (점은 최소 2개) */
        width = LIST_WIDTH - (int)strlen(price);
        if (width < display_width(head) + 2)
            width = display_width(head) + 2;
        print_padded(stdout, head, width, '.');
        printf(" %s원", price);

        left = list[i]->stock - cart_quantity_of(cart, list[i]);   /* F4(cart.c)의 함수 */
        if (left > 0)
            printf("  (남은 수량 %d개)\n", left);
        else
            printf("  (품절)\n");
    }
}
