/*
 * sort.c - F6 메뉴 정렬 (도전 목표: 가격순 정렬, 카테고리별 분류)
 * 담당: 팀원 전원
 *
 * 메뉴 구조체를 통째로 옮기지 않고, 메뉴를 가리키는 포인터만 바꿔서 정렬한다.
 */
#include "kiosk.h"

 /* 메뉴 보기 방식을 고른다. */
int choose_view(void)
{
    printf("\n메뉴 보기 방식을 고르세요. (1: 카테고리별 / 2: 가격 낮은 순 / 3: 가격 높은 순)\n");
    return read_int("보기 방식 >> ", VIEW_CATEGORY, VIEW_PRICE_DESC);
}

/* 두 포인터가 가리키는 대상을 맞바꾼다. */
static void swap_menu(Menu** a, Menu** b)
{
    Menu* tmp = *a;
    *a = *b;
    *b = tmp;
}

/* 가격순 정렬 (버블 정렬). ascending이 1이면 낮은 순, 0이면 높은 순 */
void sort_by_price(Menu* list[], int count, int ascending)
{
    int i, j, out_of_order;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (ascending)
                out_of_order = list[j]->price > list[j + 1]->price;
            else
                out_of_order = list[j]->price < list[j + 1]->price;
            if (out_of_order)
                swap_menu(&list[j], &list[j + 1]);
        }
    }
}

/* 카테고리별 분류: menu.txt에 먼저 나온 카테고리 순서대로 모은다.
   같은 카테고리 안에서는 원래 순서를 그대로 둔다. */
void sort_by_category(Menu* list[], int count)
{
    int rank[MAX_MENU];             /* 각 메뉴의 카테고리가 처음 나온 위치 */
    int i, j, k, tmp;

    for (i = 0; i < count; i++) {
        rank[i] = i;
        for (k = 0; k < i; k++) {
            if (strcmp(list[k]->category, list[i]->category) == 0) {
                rank[i] = rank[k];
                break;
            }
        }
    }

    /* rank가 작은 순으로 버블 정렬 (같으면 바꾸지 않으므로 순서가 유지된다) */
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (rank[j] > rank[j + 1]) {
                swap_menu(&list[j], &list[j + 1]);
                tmp = rank[j];
                rank[j] = rank[j + 1];
                rank[j + 1] = tmp;
            }
        }
    }
}

/* 고른 보기 방식에 맞게 정렬한다. */
void sort_menus(Menu* list[], int count, int view)
{
    if (view == VIEW_CATEGORY)
        sort_by_category(list, count);
    else
        sort_by_price(list, count, view == VIEW_PRICE_ASC);
}
