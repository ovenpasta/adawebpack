/* Definitions wasi-libc lacks, needed by the GNAT runtime host files.

   tmpnam: not in wasi-libc (no global /tmp in the capability model).
   Referenced by adaint.c __gnat_tmp_name.  Generate names under the
   preopen root; uniqueness is probed with fopen like adaint's own
   VxWorks branch.  */

#include <stdio.h>

static char tmpnam_static_buf[32];

char *
tmpnam (char *s)
{
  static unsigned counter = 0;
  char *buf = s != 0 ? s : tmpnam_static_buf;
  FILE *f;

  do
    {
      snprintf (buf, 32, "/gnattmp.%05u", counter++);
      f = fopen (buf, "r");
      if (f != 0)
        fclose (f);
    }
  while (f != 0 && counter < 100000u);
  return buf;
}

/* ---- process control (adaint.c / s-os_lib) ----
   WASI has no processes: these are declared (wasi_missing.h, signal.h) but
   defined nowhere, so without them any program referencing GNAT.OS_Lib's
   spawn / kill / wait entry points fails to link.  They fail at run time
   instead, with ENOSYS.  */

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern char **environ;

pid_t fork (void) { errno = ENOSYS; return -1; }
pid_t getppid (void) { return 1; }
int execv (const char *path, char *const argv[])
{ (void) path; (void) argv; errno = ENOSYS; return -1; }
pid_t waitpid (pid_t pid, int *status, int options)
{ (void) pid; (void) status; (void) options; errno = ECHILD; return -1; }
int kill (pid_t pid, int sig)
{ (void) pid; (void) sig; errno = ENOSYS; return -1; }

/* mktemp: like tmpnam above, an unused name under the preopen root.  */

char *
mktemp (char *template)
{
  size_t len = strlen (template);
  static unsigned counter = 0;
  FILE *f;

  if (len < 6 || strcmp (template + len - 6, "XXXXXX") != 0)
    {
      errno = EINVAL;
      template[0] = '\0';
      return template;
    }
  do
    {
      snprintf (template + len - 6, 7, "%06u", counter++ % 1000000u);
      f = fopen (template, "r");
      if (f != 0)
        fclose (f);
    }
  while (f != 0 && counter < 1000000u);
  return template;
}
