/*
 * menu_data.c - F2 메뉴 데이터 관리
 * 담당: 윤완
 *
 * menu.txt 파일에서 카테고리, 메뉴 이름, 가격, 알레르기 성분, 남은 수량을 읽어
 * Menu 구조체 배열에 저장한다. 파일이 없으면 기본 메뉴를 쓴다.
 *
 * menu.txt 한 줄 형식:
 *   카테고리|메뉴 이름|가격|알레르기 성분(쉼표로 구분, 없으면 -)|남은 수량
 *   예) 음료|카페라떼|4500|우유|20
 *   남은 수량 칸을 비우면 DEFAULT_STOCK(10개)으로 정한다.
 */
#include "kiosk.h"

 /* menu.txt를 찾지 못했을 때 쓰는 기본 메뉴 (menu.txt와 같은 내용) */
static const Menu DEFAULT_MENUS[] = {
    /* 이름              카테고리   가격  남은 수량   우유 계란 땅콩 밀 갑각류 대두 */
    { "아메리카노",      "음료",    3000, 30,  { 0, 0, 0, 0, 0, 0 } },
    { "카페라떼",        "음료",    4500, 20,  { 1, 0, 0, 0, 0, 0 } },
    { "레몬에이드",      "음료",    4000, 10,  { 0, 0, 0, 0, 0, 0 } },
    { "바닐라 쉐이크",   "음료",    5000,  5,  { 1, 1, 0, 0, 0, 0 } },
    { "치즈케이크",      "디저트",  6000,  3,  { 1, 1, 0, 1, 0, 0 } },
    { "땅콩 쿠키",       "디저트",  3500,  8,  { 0, 1, 1, 1, 0, 0 } },
    { "과일 샐러드",     "디저트",  6500,  5,  { 0, 0, 0, 0, 0, 0 } },
    { "치킨 샌드위치",   "식사",    7000,  3,  { 0, 1, 0, 1, 0, 1 } },
    { "새우 버거",       "식사",    7500,  0,  { 1, 0, 0, 1, 1, 1 } },
    { "땅콩 비빔국수",   "식사",    8000,  4,  { 0, 0, 1, 1, 0, 1 } }
};

/* 한 줄을 읽어 menu에 채운다. 성공하면 1, 형식이 틀리면 0 */
static int parse_menu_line(char* line, Menu* menu)
{
    char* field[5];                 /* 카테고리, 이름, 가격, 알레르기 성분, 남은 수량 */
    char* token;
    char* end;
    char* bar;
    long price, stock;
    int i, idx, nfields = 1;

    /* '|'를 기준으로 칸을 나눈다 (남은 수량 칸은 없어도 된다) */
    field[0] = line;
    for (i = 1; i < 5; i++) {
        bar = strchr(field[i - 1], '|');
        if (bar == NULL)
            break;
        *bar = '\0';
        field[i] = bar + 1;
        nfields++;
    }
    if (nfields < 4 || strchr(field[nfields - 1], '|') != NULL)
        return 0;                   /* 칸이 모자라거나 너무 많음 */
    for (i = 0; i < nfields; i++)
        trim(field[i]);

    if (field[0][0] == '\0' || field[1][0] == '\0')
        return 0;
    if (strlen(field[0]) >= CATEGORY_LEN || strlen(field[1]) >= NAME_LEN)
        return 0;               /* 이름이 너무 김 */

    price = strtol(field[2], &end, 10);
    if (end == field[2] || *end != '\0' || price <= 0 || price > 1000000)
        return 0;               /* 가격이 숫자가 아님 */

    stock = DEFAULT_STOCK;      /* 남은 수량 칸이 없거나 비어 있으면 기본값 */
    if (nfields == 5 && field[4][0] != '\0') {
        stock = strtol(field[4], &end, 10);
        if (*end != '\0' || stock < 0 || stock > MAX_STOCK)
            return 0;           /* 남은 수량이 숫자가 아니거나 범위를 벗어남 */
    }

    strcpy(menu->category, field[0]);
    strcpy(menu->name, field[1]);
    menu->price = (int)price;
    menu->stock = (int)stock;
    for (i = 0; i < ALLERGY_COUNT; i++)
        menu->allergy[i] = 0;

    /* 알레르기 성분: "-"이면 없음, 아니면 쉼표로 나눠 하나씩 표시 */
    if (strcmp(field[3], "-") != 0 && field[3][0] != '\0') {
        token = strtok(field[3], ",");
        while (token != NULL) {
            trim(token);
            idx = find_allergy(token);              /* F1(allergy.c)의 함수 */
            if (idx < 0) {
                /* 성분 정보가 틀린 메뉴를 '안전'으로 보여 주면 위험하므로 아예 뺀다 */
                printf("※ '%s'의 알레르기 성분 '%s'을(를) 알 수 없습니다.\n", menu->name, token);
                return 0;
            }
            menu->allergy[idx] = 1;
            token = strtok(NULL, ",");
        }
    }
    return 1;
}

/* filename에서 메뉴를 읽어 menus[]에 저장하고, 읽은 메뉴 개수를 돌려준다. */
int load_menus(const char* filename, Menu menus[], int max_count)
{
    FILE* fp;
    char line[LINE_LEN];
    int count = 0, line_no = 0, i, n;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        n = (int)(sizeof(DEFAULT_MENUS) / sizeof(DEFAULT_MENUS[0]));
        printf("※ %s 파일을 찾지 못해 기본 메뉴를 사용합니다.\n", filename);
        for (i = 0; i < n && i < max_count; i++)
            menus[i] = DEFAULT_MENUS[i];
        return i;
    }

    while (fgets(line, (int)sizeof(line), fp) != NULL) {
        line_no++;
        /* 메모장에서 'UTF-8 (BOM)'으로 저장하면 맨 앞에 붙는 3바이트를 지운다 */
        if (line_no == 1 && (unsigned char)line[0] == 0xEF &&
            (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF)
            memmove(line, line + 3, strlen(line + 3) + 1);

        trim(line);
        if (line[0] == '\0' || line[0] == '#')      /* 빈 줄, 주석은 건너뛴다 */
            continue;
        if (count >= max_count) {
            printf("※ 메뉴는 최대 %d개까지만 불러옵니다.\n", max_count);
            break;
        }
        if (parse_menu_line(line, &menus[count]))
            count++;
        else
            printf("※ %s %d번째 줄은 형식이 맞지 않아 건너뜁니다.\n", filename, line_no);
    }
    fclose(fp);
    return count;
}
