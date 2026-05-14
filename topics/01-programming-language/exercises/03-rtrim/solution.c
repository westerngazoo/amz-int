/*
 * Topic 01 — Exercise 03: rtrim (C version)
 * ------------------------------------------
 * Strip trailing whitespace from a NUL-terminated string in place.
 */

#include <ctype.h>   /* isspace */
#include <stddef.h>  /* size_t  */
#include <string.h>  /* strlen  */

void rtrim(char *s) {
    /* Fix #1 — NULL guard BEFORE any use of s. */
    if (s == NULL) return;

    /*
     * Fix #2 — strlen gives the number of content bytes; s[len] is the
     * NUL, s[len-1] is the last content byte. We walk len backward as
     * long as the byte just inside it is whitespace.
     *
     * Fix #3 / #4 — use len as the "cursor": decrement it THEN write '\0'
     * at the new position. No separate last_position needed, no
     * off-by-one, no skipped first element.
     *
     * Fix #5 — isspace covers ' ', '\t', '\n', '\r', '\v', '\f'.
     *
     * Fix #6 — cast to unsigned char before isspace. char is signed on
     * x86; bytes >= 0x80 would be negative after promotion → UB.
     */
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
}
