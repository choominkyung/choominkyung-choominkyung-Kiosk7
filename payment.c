/*
 * payment.c - F5 결제 및 영수증 출력
 * 담당: 추민경
 *
 * 장바구니의 총 금액을 계산하고 영수증(주문 내역)을 화면에 출력한다.
 * 같은 내용을 receipt.txt 파일로도 저장한다.
 */
#include "kiosk.h"

#define ROW_NAME_WIDTH 18   /* 영수증에서 메뉴 이름 칸의 폭 */

 /* 총 결제 금액 = (가격 x 수량)의 합 */
int calc_total(const Cart* cart)
{
    int i, total = 0;

    for (i = 0; i < cart->count; i++)
        total += cart->items[i].menu->price * cart->items[i].quantity;
    return total;
}

/* 영수증을 out에 쓴다. out이 stdout이면 화면에, 파일이면 파일에 써진다. */
void write_receipt(FILE* out, const Cart* cart)
{
    char price[16];
    int i;

    fprintf(out, "═══ 영 수 증 ═══\n");
    for (i = 0; i < cart->count; i++) {
        const CartItem* item = &cart->items[i];

        format_price(item->menu->price * item->quantity, price);
        print_padded(out, item->menu->name, ROW_NAME_WIDTH, ' ');
        fprintf(out, "%3d개 %9s원\n", item->quantity, price);
    }
    fprintf(out, "-----------------------------------\n");
    format_price(calc_total(cart), price);
    print_padded(out, "총 결제 금액", ROW_NAME_WIDTH + 6, ' ');
    fprintf(out, "%9s원\n", price);
    fprintf(out, "이용해 주셔서 감사합니다.\n");
}

/* 영수증을 파일로 저장한다. 성공하면 1, 실패하면 0 */
int save_receipt(const Cart* cart, const char* filename)
{
    FILE* fp = fopen(filename, "w");

    if (fp == NULL)
        return 0;
    write_receipt(fp, cart);
    fclose(fp);
    return 1;
}
