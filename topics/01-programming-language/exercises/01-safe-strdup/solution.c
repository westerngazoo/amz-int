#include "solution.h"

#include <stddef.h>
#include <stdlib.h>

/* TODO: implement on paper first (Phase 4), photo it, then type your
 * paper version into this function. ASan + UBSan are on in Debug, so
 * leaks, overruns, and UB blow up loudly when you `ctest`. */
char *safe_strdup(const char *s)
{
    (void)s;
    if( NULL == s) return NULL;

    size_t len = 0;
    char *dup = NULL;
    //assume properly terminated
    for(const char *c = s; *c != '\0'; c++, len++);
    dup = malloc(len * sizeof(char)+1); 
    //copy
    //
    size_t i;
    for(i=0; i<len; i++)
    {
      dup[i] = s[i];
    }
    dup[i]='\0';

    return dup;
}
