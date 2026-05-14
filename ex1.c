#include <stdlib.h>

char *safe_strdup(const char *s);

/*
 * Safe string duplicate
 */
char *safe_strdup(const char *s)
{
  if( NULL == s) return NULL;

  size_t len = 0;
  char *dup = NULL;
  //assume properly terminated
  for(char *c = s; *c != '\0'; c++, len++);
  dup = malloc(len * sizeof(char)+1); 

  return dup;
}
