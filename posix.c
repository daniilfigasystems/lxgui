#include "posix.h"

void posix_acquire_kern_ver(struct utsname *utsname)
{
    uname(utsname);
}

struct tm *posix_acquire_time(void)
{
    struct timespec ts;
    struct tm *tm_info;

    if (clock_gettime(CLOCK_REALTIME, &ts) == 0)
    {
        tm_info = localtime(&ts.tv_sec);

        if (tm_info != NULL)
        {
            return tm_info;
        }
    }

    return NULL;
}