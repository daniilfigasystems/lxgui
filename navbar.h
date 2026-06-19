#ifndef _NAVBAR_H_
#define _NAVBAR_H_

#define NAVBAR_CALLBACK_BACK 0
#define NAVBAR_CALLBACK_HOME 1
#define NAVBAR_CALLBACKS 2

void navbar_add_callback(void *cb, int cbtype);
void navbar_create(void);

#endif