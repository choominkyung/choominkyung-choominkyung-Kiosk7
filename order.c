/*
 * order.c - F7 주문 접수 및 남은 수량 안내 (추가 기능)
 * 담당: 추민경
 *
 * 결제가 끝난 주문을 접수해 주문 번호를 알려 주고, 메뉴의 남은 수량을 줄인다.
 * 손님이 바뀌어도 남은 수량은 이어지고, 다 팔린 메뉴는 '품절'로 표시된다.
 * 영업을 끝내면 받은 주문 건수, 총 매출, 메뉴별 남은 수량을 보여 준다.
 */
#include "kiosk.h"

#define ROW_NAME_WIDTH 18   /* 남은 수량 표에서 메뉴 이름 칸의 폭 */

 /* list 가운데 남은 수량이 1개 이상인 메뉴의 개수 */
int count_in_stock(Menu* list[], int count)
{
    int i, n = 0;

    for (i = 0; i < count; i++)
        if (list[i]->stock > 0)
            n++;
    return n;
}

/* 주문 접수: 주문한 만큼 남은 수량을 줄이고, 주문 번호와 남은 수량을 알려 준다. */
void complete_order(Cart* cart, int order_no)
{
    const Menu* menu;
    int i;

    /* 장바구니 항목이 가리키는 메뉴의 남은 수량을 포인터로 직접 줄인다 */
    for (i = 0; i < cart->count; i++)
        cart->items[i].menu->stock -= cart->items[i].quantity;

    printf("\n▶ 주문 번호 %d번으로 주문이 접수되었습니다.\n", order_no);
    printf("▶ 남은 수량: ");
    for (i = 0; i < cart->count; i++) {
        menu = cart->items[i].menu;
        printf("%s%s ", i == 0 ? "" : ", ", menu->name);
        if (menu->stock == 0)
            printf("품절");
        else
            printf("%d개", menu->stock);
    }
    printf("\n");
}

/* 전체 메뉴의 남은 수량을 카테고리별로 보여 준다. */
void print_stock_report(Menu menus[], int count)
{
    int i;

    printf("\n[남은 수량]\n");
    for (i = 0; i < count; i++) {
        if (i == 0 || strcmp(menus[i].category, menus[i - 1].category) != 0)
            printf("── %s ──\n", menus[i].category);
        print_padded(stdout, menus[i].name, ROW_NAME_WIDTH, ' ');
        if (menus[i].stock == 0)
            printf(" 품절\n");
        else
            printf("%3d개\n", menus[i].stock);
    }
}

/* 한 손님의 주문이 끝나면 다음에 할 일을 고른다.
   다음 손님 주문을 받으면 1, 영업을 끝내면 0을 돌려준다. */
int ask_next_order(Menu menus[], int count)
{
    int choice;

    while (1) {
        printf("\n다음 손님 주문을 받을까요?\n");
        choice = read_int("(1: 새 주문 / 2: 남은 수량 보기 / 0: 영업 종료) >> ", 0, 2);
        if (choice != 2)
            return choice;
        print_stock_report(menus, count);
    }
}

/* 영업 종료: 받은 주문 건수, 총 매출, 메뉴별 남은 수량을 보여 준다. */
void print_day_summary(int order_count, int total_sales, Menu menus[], int menu_count)
{
    char price[16];

    format_price(total_sales, price);
    printf("\n=============== 영업 종료 ===============\n");
    printf("받은 주문: %d건\n", order_count);
    printf("총 매출: %s원\n", price);
    print_stock_report(menus, menu_count);
}
