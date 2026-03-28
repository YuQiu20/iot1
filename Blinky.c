#include <stdio.h>
#include "cmsis_os2.h"
#include "GUI.h"

extern int Init_GUIThread(void);

__NO_RETURN void app_main_thread (void *argument) {
    (void)argument;

    /* Start de emWin Thread (deze zoekt automatisch naar MainTask) */
    Init_GUIThread();    

    for (;;) {
        osDelay(1000U);
    }
}

int app_main (void) {
    osKernelInitialize();
    osThreadNew(app_main_thread, NULL, NULL);
    osKernelStart();
    return 0;
}
