/* HOSTCM. Copyright (c) 2013, Robert Ferguson (rob@bitscience.ca) */
/* All Rights Reserved. See LICENCE for details */

#include "hostcm.h"
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

char *progname = "hostcm";

FILE *errorfp;

#ifdef DEBUG
FILE *debugfp;
#endif

void dump(char *s, int n) {
#ifdef DEBUG
  int i;

  for (i = 0; i < n; i++) {
    if (isprint(s[i]))
      fprintf(debugfp, "%c", s[i]);
    else
      fprintf(debugfp, "\\%hhx", s[i]);
  }
  printf("\n");
#endif
}

static void voutput(FILE *fp, int with_errno, char *s, va_list ap) {
  time_t t;
  struct tm *tm;
  char tbuf[32];

  time(&t);
  tm = localtime(&t);
  strftime(tbuf, sizeof(tbuf), "%Y-%m-%dT%H:%M:%S", tm);

  fprintf(fp, "%s %s: ", tbuf, progname);

  vfprintf(fp, s, ap);

  if (with_errno && errno) {
    fprintf(fp, ": %s", strerror(errno));
  }

  fprintf(fp, "\n");
}

void logmsg(char *s, ...) {
  va_list ap;

  va_start(ap, s);
  voutput(errorfp, 0, s, ap);
  va_end(ap);
}

void debug(char *s, ...) {
#ifdef DEBUG
  va_list ap;

  va_start(ap, s);
  voutput(debugfp, 0, s, ap);
  va_end(ap);
#endif
}

void error(char *s, ...) {
  va_list ap;

  va_start(ap, s);
  voutput(errorfp, 1, s, ap);
  va_end(ap);
}
