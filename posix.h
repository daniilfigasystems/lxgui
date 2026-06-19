#ifndef _POSIXCOMP_H_
#define _POSIXCOMP_H_

#include <sys/utsname.h>
#include <sys/wait.h>
#include <sys/stat.h>
/* #include <linux/time.h> */
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <libgen.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void posix_acquire_kern_ver(struct utsname *utsname);
struct tm *posix_acquire_time(void);

#endif