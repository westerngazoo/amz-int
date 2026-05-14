// Tests for the C++ rtrim. Mirror the C tests one-for-one.

#include <cstdlib>
#include <iostream>
#include <string>

void rtrim(std::string &s);

#define MUST(cond, msg) do {                                            \
    if (!(cond)) {                                                      \
        std::cerr << "FAIL " << __FILE__ << ":" << __LINE__             \
                  << "  " << (msg) << "\n";                             \
        std::exit(1);                                                   \
    }                                                                   \
} while (0)

static void test_basic() {
    std::string s = "hello   ";
    rtrim(s);
    MUST(s == "hello", "trailing spaces stripped");
}

static void test_no_trailing() {
    std::string s = "hello";
    rtrim(s);
    MUST(s == "hello", "no trailing ws -> unchanged");
}

static void test_all_whitespace() {
    std::string s = "   \t\n  ";
    rtrim(s);
    MUST(s.empty(), "all whitespace -> empty string");
}

static void test_empty() {
    std::string s;
    rtrim(s);
    MUST(s.empty(), "empty -> empty");
}

static void test_single_char() {
    std::string s = "a";
    rtrim(s);
    MUST(s == "a", "single non-ws char unchanged");

    std::string t = " ";
    rtrim(t);
    MUST(t.empty(), "single ws char -> empty");
}

static void test_mixed_ws() {
    std::string s = "hello\t \n  ";
    rtrim(s);
    MUST(s == "hello", "tabs, newlines, spaces all count as ws");
}

static void test_internal_ws_preserved() {
    std::string s = "hello world   ";
    rtrim(s);
    MUST(s == "hello world", "internal whitespace preserved");
}

static void test_high_byte_not_whitespace() {
    // 0xC3 0xA9 = UTF-8 'é'. Forgetting the unsigned-char cast turns
    // this into UB on isspace and may also make the lambda return
    // surprising results.
    std::string s;
    s.push_back(static_cast<char>(0xC3));
    s.push_back(static_cast<char>(0xA9));
    s.push_back(' ');
    rtrim(s);
    MUST(s.size() == 2, "only the trailing space stripped");
    MUST(static_cast<unsigned char>(s[0]) == 0xC3 &&
         static_cast<unsigned char>(s[1]) == 0xA9,
         "high bytes preserved");
}

int main() {
    test_basic();
    test_no_trailing();
    test_all_whitespace();
    test_empty();
    test_single_char();
    test_mixed_ws();
    test_internal_ws_preserved();
    test_high_byte_not_whitespace();
    std::cout << "rtrim (C++) -- all tests passed\n";
    return 0;
}
