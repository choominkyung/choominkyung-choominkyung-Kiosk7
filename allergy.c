/*
 * allergy.c - F1 알레르기 성분 선택
 * 담당: 김준서
 *
 * 알레르기 성분 목록을 보여 주고, 여러 개를 한 줄에 입력받는다. (예: 1 3)
 * 고른 결과는 selected[] 배열에 저장한다. (1 = 선택, 0 = 선택 안 함)
 */
#include "kiosk.h"

 /* 알레르기 성분 이름 (화면 번호 = 배열 인덱스 + 1) */
const char* const ALLERGY_NAMES[ALLERGY_COUNT] = {
    "우유", "계란", "땅콩", "밀", "갑각류", "대두"
};

/* 성분 목록을 한 줄에 3개씩 보여 준다. */
static void print_allergy_list(void)
{
    int i;

    for (i = 0; i < ALLERGY_COUNT; i++) {
        printf("%d. %s", i + 1, ALLERGY_NAMES[i]);
        if (i % 3 == 2 || i == ALLERGY_COUNT - 1)
            printf("\n");
        else
            printf("   ");
    }
}

/* 알레르기 성분을 여러 개 입력받아 selected[]에 표시한다.
   잘못 입력하면 올바르게 입력할 때까지 다시 묻는다. */
void select_allergies(int selected[])
{
    char line[LINE_LEN];
    char* token;
    char* end;
    long num;
    int i, valid;

    printf("[1단계] 알레르기 성분을 선택하세요.\n");
    print_allergy_list();
    printf("※ 여러 개는 띄어 쓰기로 구분하고, 해당 없으면 0을 입력하세요.\n");

    while (1) {
        for (i = 0; i < ALLERGY_COUNT; i++)     /* 다시 입력받을 때를 위해 비운다 */
            selected[i] = 0;

        printf("선택 >> ");
        read_line(line, (int)sizeof(line));

        valid = 1;
        token = strtok(line, " ,\t");
        if (token == NULL)                      /* 아무것도 입력하지 않음 */
            valid = 0;

        while (token != NULL) {
            num = strtol(token, &end, 10);
            if (*end != '\0' || num < 0 || num > ALLERGY_COUNT) {
                valid = 0;                      /* 숫자가 아니거나 범위를 벗어남 */
                break;
            }
            if (num > 0)                        /* 0은 '해당 없음' */
                selected[num - 1] = 1;
            token = strtok(NULL, " ,\t");
        }

        if (valid)
            break;
        printf("※ 0~%d 사이의 번호를 띄어 쓰기로 구분해 입력해 주세요.\n", ALLERGY_COUNT);
    }

    print_selected_allergies(selected);
}

/* 고른 성분을 "우유, 땅콩" 형태로 보여 준다. */
void print_selected_allergies(const int selected[])
{
    int i, first = 1;

    printf("▶ 선택한 알레르기 성분: ");
    for (i = 0; i < ALLERGY_COUNT; i++) {
        if (selected[i]) {
            printf("%s%s", first ? "" : ", ", ALLERGY_NAMES[i]);
            first = 0;
        }
    }
    if (first)
        printf("없음");
    printf("\n");
}

/* 성분 이름으로 배열 인덱스를 찾는다. 없으면 -1 (menu.txt를 읽을 때 쓴다) */
int find_allergy(const char* name)
{
    int i;

    for (i = 0; i < ALLERGY_COUNT; i++)
        if (strcmp(ALLERGY_NAMES[i], name) == 0)
            return i;
    return -1;
}
