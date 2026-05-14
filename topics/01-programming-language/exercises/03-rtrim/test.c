/* Tests for the C rtrim. Same MUST() pattern as 02-tagged-union-node. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rtrim(char *s);

#define MUST(cond, msg) do {                                         \
    if (!(cond)) {                                                   \
        fprintf(stderr, "FAIL %s:%d  %s\n", __FILE__, __LINE__, (msg)); \
        exit(1);                                                     \
    }                                                                \
} while (0)

static void test_basic(void) {
    char s[] = "hello   ";
    rtrim(s);
    MUST(strcmp(s, "hello") == 0, "trailing spaces stripped");
}

static void test_no_trailing(void) {
    char s[] = "hello";
    rtrim(s);
    MUST(strcmp(s, "hello") == 0, "no trailing ws -> unchanged");
}

static void test_all_whitespace(void) {
    char s[] = "   \t\n  ";
    rtrim(s);
    MUST(strcmp(s, "") == 0, "all whitespace -> empty string");
}

static void test_empty(void) {
    char s[] = "";
    rtrim(s);
    MUST(strcmp(s, "") == 0, "empty -> empty");
}

static void test_single_char(void) {
    char s[] = "a";
    rtrim(s);
    MUST(strcmp(s, "a") == 0, "single non-ws char unchanged");

    char t[] = " ";
    rtrim(t);
    MUST(strcmp(t, "") == 0, "single ws char -> empty");
}

static void test_mixed_ws(void) {
    char s[] = "hello\t \n  ";
    rtrim(s);
    MUST(strcmp(s, "hello") == 0, "tabs, newlines, spaces all count as ws");
}

static void test_internal_ws_preserved(void) {
    char s[] = "hello world   ";
    rtrim(s);
    MUST(strcmp(s, "hello world") == 0, "internal whitespace preserved");
}

static void test_high_byte_not_whitespace(void) {
    /* 0xC3 0xA9 is UTF-8 for 'é'. Bytes >=0x80 must NOT be treated as
     * whitespace, and isspace() must NOT receive a negative int. If you
     * forgot the (unsigned char) cast, this can either crash under
     * UBSan or trim non-whitespace bytes — both are a fail.
     */
    char s[] = { (char)0xC3, (char)0xA9, ' ', '\0' };
    rtrim(s);
    MUST(s[0] == (char)0xC3 && s[1] == (char)0xA9 && s[2] == '\0',
         "high bytes preserved; only ASCII space stripped");
}

static void test_null_safe(void) {
    rtrim(NULL);  /* must not crash; sanitizers catch a deref */
}

int main(void) {
    test_basic();
    test_no_trailing();
    test_all_whitespace();
    test_empty();
    test_single_char();
    test_mixed_ws();
    test_internal_ws_preserved();
    test_high_byte_not_whitespace();
    test_null_safe();
    printf("rtrim (C) -- all tests passed\n");
    return 0;
}
