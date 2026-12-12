/*
 * cart.c - F4 메뉴 선택 및 장바구니
 * 담당: 한찬승
 *
 * 메뉴 번호와 수량을 입력받아 장바구니에 담고 목록을 보여 준다.
 * 장바구니는 담긴 항목 수만큼 realloc으로 메모리를 늘려 쓴다.
 * 같은 메뉴를 또 담으면 포인터로 기존 항목을 찾아 수량만 늘린다.
 * 메뉴를 고르면 남은 수량을 알려 주고, 남은 수량보다 많이 담을 수 없게 한다.
 */
#include "kiosk.h"

#define ROW_NAME_WIDTH 18   /* 장바구니 목록에서 메뉴 이름 칸의 폭 */

 /* 빈 장바구니로 시작한다. */
void cart_init(Cart* cart)
{
    cart->items = NULL;
    cart->count = 0;
}

/* 장바구니에 그 메뉴가 이미 몇 개 담겼는지 돌려준다. (없으면 0) */
int cart_quantity_of(const Cart* cart, const Menu* menu)
{
    int i;

    for (i = 0; i < cart->count; i++)
        if (cart->items[i].menu == menu)
            return cart->items[i].quantity;
    return 0;
}

/* 장바구니에 메뉴를 담는다. 성공하면 1, 실패하면 0 */
int cart_add(Cart* cart, Menu* menu, int quantity)
{
    CartItem* bigger;
    int i, in_cart = cart_quantity_of(cart, menu);

    /* 남은 수량보다 많이 담을 수 없다 */
    if (in_cart + quantity > menu->stock) {
        printf("※ 남은 수량이 부족합니다. (남은 수량 %d개, 장바구니에 %d개)\n",
            menu->stock, in_cart);
        return 0;
    }

    /* 이미 담긴 메뉴면 수량만 더한다 (포인터로 값 수정) */
    for (i = 0; i < cart->count; i++) {
        CartItem* item = &cart->items[i];
        if (item->menu == menu) {
            if (item->quantity + quantity > MAX_QUANTITY) {
                printf("※ 한 메뉴는 최대 %d개까지 담을 수 있습니다. (지금 %d개)\n",
                    MAX_QUANTITY, item->quantity);
                return 0;
            }
            item->quantity += quantity;
            return 1;
        }
    }

    /* 새 메뉴면 (항목 수 + 1)개만큼 메모리를 다시 할당한다 */
    bigger = (CartItem*)realloc(cart->items, (cart->count + 1) * sizeof(CartItem));
    if (bigger == NULL) {
        printf("※ 메모리가 부족해 장바구니에 담지 못했습니다.\n");
        return 0;
    }
    cart->items = bigger;
    cart->items[cart->count].menu = menu;
    cart->items[cart->count].quantity = quantity;
    cart->count++;
    return 1;
}

/* 장바구니 목록과 합계를 보여 준다. */
void cart_print(const Cart* cart)
{
    char price[16];
    int i;

    if (cart->count == 0) {
        printf("[장바구니] 아직 담은 메뉴가 없습니다.\n");
        return;
    }

    printf("[장바구니]\n");
    for (i = 0; i < cart->count; i++) {
        format_price(cart->items[i].menu->price * cart->items[i].quantity, price);
        print_padded(stdout, cart->items[i].menu->name, ROW_NAME_WIDTH, ' ');
        printf("%3d개 %9s원\n", cart->items[i].quantity, price);
    }
    format_price(calc_total(cart), price);          /* F5(payment.c)의 함수 */
    print_padded(stdout, "합계", ROW_NAME_WIDTH + 6, ' ');
    printf("%9s원\n", price);
}

/* 메뉴 번호와 수량을 입력받아 장바구니에 담는다. 더 주문하면 반복한다. */
void take_orders(Cart* cart, Menu* list[], int count, int view)
{
    Menu* chosen;
    int no, quantity, more, in_cart, left;

    while (1) {
        no = read_int("메뉴 번호 >> ", 1, count);
        chosen = list[no - 1];

        /* 더 담을 수 있는 수량 = 남은 수량 - 장바구니에 이미 담은 수량 */
        in_cart = cart_quantity_of(cart, chosen);
        left = chosen->stock - in_cart;

        if (chosen->stock == 0) {
            printf("※ %s은(는) 품절입니다.\n", chosen->name);
        }
        else if (left <= 0) {
            printf("※ %s은(는) 남은 수량을 모두 장바구니에 담았습니다.\n", chosen->name);
        }
        else if (in_cart >= MAX_QUANTITY) {
            printf("※ 한 메뉴는 최대 %d개까지 담을 수 있습니다.\n", MAX_QUANTITY);
        }
        else {
            printf("▶ %s 남은 수량: %d개\n", chosen->name, left);
            if (left > MAX_QUANTITY - in_cart)          /* 한 메뉴 최대 수량도 넘지 않게 */
                left = MAX_QUANTITY - in_cart;
            quantity = read_int("수량 >> ", 1, left);
            if (cart_add(cart, chosen, quantity))
                printf("▶ %s %d개가 장바구니에 담겼습니다.\n", chosen->name, quantity);
        }

        more = read_int("더 주문하시겠습니까? (1: 예 / 2: 아니오) >> ", 1, 2);
        if (more == 2)
            break;

        printf("\n");
        cart_print(cart);
        printf("\n[추가 주문] 주문 가능한 메뉴\n");
        print_menu_list(list, count, view, cart);   /* F3(filter.c)의 함수 */
    }
}

/* 장바구니에 할당한 메모리를 돌려준다. */
void cart_free(Cart* cart)
{
    free(cart->items);
    cart->items = NULL;
    cart->count = 0;
}
