/*
 * util.c - 공통 보조 함수 (콘솔 설정, 입력 받기, 칸 맞춤, 가격 표시)
 * 담당: 추민경
 */
#include "kiosk.h"

#ifdef _WIN32
#include <windows.h>
#endif

 /* 윈도우 콘솔에서 한글이 깨지지 않도록 출력을 UTF-8로 맞춘다. */
void setup_console(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
}

/* 한 줄을 입력받고 앞뒤 공백과 줄바꿈을 지운다.
   입력이 더 없으면(EOF) 프로그램을 끝낸다. */
void read_line(char* buf, int size)
{
    int ch;

    fflush(stdout);                         /* 질문이 먼저 화면에 보이게 한다 */
    if (fgets(buf, size, stdin) == NULL) {
        printf("\n입력이 끝나 프로그램을 종료합니다.\n");
        exit(0);
    }
    if (strchr(buf, '\n') == NULL) {        /* 너무 긴 줄이면 남은 글자는 버린다 */
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
    trim(buf);
}

/* prompt를 보여 주고, min_value~max_value 사이의 정수를 받을 때까지 다시 묻는다. */
int read_int(const char* prompt, int min_value, int max_value)
{
    char buf[LINE_LEN];
    char* end;
    long value;

    while (1) {
        printf("%s", prompt);
        read_line(buf, (int)sizeof(buf));
        value = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && value >= min_value && value <= max_value)
            return (int)value;
        printf("※ %d~%d 사이의 숫자를 입력해 주세요.\n", min_value, max_value);
    }
}

/* 문자열 앞뒤의 공백, 탭, 줄바꿈을 지운다. */
void trim(char* s)
{
    char* start = s;
    size_t len;

    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n')
        start++;
    if (start != s)
        memmove(s, start, strlen(start) + 1);

    len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' ||
        s[len - 1] == '\r' || s[len - 1] == '\n'))
        s[--len] = '\0';
}

/* 화면에서 차지하는 칸 수: 영문·숫자·공백은 1칸, 한글은 2칸 */
int display_width(const char* s)
{
    const unsigned char* p = (const unsigned char*)s;
    int width = 0;

    while (*p != '\0') {
        if (*p < 0x80) {                    /* 영문, 숫자, 기호 (1바이트) */
            width += 1;
            p++;
        }
        else {                            /* 한글 등 (UTF-8 여러 바이트) */
            width += 2;
            p++;
            while ((*p & 0xC0) == 0x80)     /* 같은 글자의 나머지 바이트 건너뛰기 */
                p++;
        }
    }
    return width;
}

/* s를 출력하고, 전체 폭이 width 칸이 될 때까지 fill 문자로 채운다. */
void print_padded(FILE* out, const char* s, int width, char fill)
{
    int pad = width - display_width(s);

    fputs(s, out);
    while (pad-- > 0)
        fputc(fill, out);
}

/* 8000 -> "8,000" 처럼 세 자리마다 쉼표를 넣는다. buf는 16바이트 이상이어야 한다. */
void format_price(int price, char* buf)
{
    char digits[16];
    int len, i, j = 0;

    sprintf(digits, "%d", price);
    len = (int)strlen(digits);
    for (i = 0; i < len; i++) {
        buf[j++] = digits[i];
        if (i < len - 1 && (len - 1 - i) % 3 == 0)
            buf[j++] = ',';
    }
    buf[j] = '\0';
}
