#include <stdio.h>
#include <string.h>
#include "DIALOG.h"
#include "cmsis_vio.h"
#include "temp.h"

#define ID_WINDOW_0          (GUI_ID_USER + 0x00)
#define ID_TEXT_TITLE1       (GUI_ID_USER + 0x01)
#define ID_TEXT_TEMP         (GUI_ID_USER + 0x02)
#define ID_TEXT_STATUS_VAL   (GUI_ID_USER + 0x03)
#define ID_TEXT_THRESH_VAL   (GUI_ID_USER + 0x04)
#define ID_SLIDER_THRESH     (GUI_ID_USER + 0x05)
#define ID_BUTTON_AUTO       (GUI_ID_USER + 0x06)
#define ID_BUTTON_MANUAL     (GUI_ID_USER + 0x07)

#define MSG_UPDATE_DATA      (WM_USER + 0x01)
#define FAN_OUTPUT           vioLED0

static WM_HWIN hMainWin = 0;
static int g_autoMode = 1, g_fanOn = 0, g_threshold = 25;
int g_temperature = 0; 

static void SetFan(int on) {
    g_fanOn = on;
    vioSetSignal(FAN_OUTPUT, on ? vioLEDon : vioLEDoff);
}

static void _cbDialog(WM_MESSAGE *pMsg) {
    char buf[64];
    uint8_t raw = 0;

    switch (pMsg->MsgId) {
    case WM_INIT_DIALOG:
        WINDOW_SetBkColor(pMsg->hWin, GUI_WHITE);
        WM_CreateTimer(pMsg->hWin, 0, 1000, 0); /* 1-seconde update timer */

        TEXT_SetFont(WM_GetDialogItem(pMsg->hWin, ID_TEXT_TITLE1), GUI_FONT_24B_1);
        TEXT_SetTextAlign(WM_GetDialogItem(pMsg->hWin, ID_TEXT_TITLE1), GUI_TA_HCENTER);

        TEXT_SetFont(WM_GetDialogItem(pMsg->hWin, ID_TEXT_TEMP), GUI_FONT_32B_1); 
        TEXT_SetTextAlign(WM_GetDialogItem(pMsg->hWin, ID_TEXT_TEMP), GUI_TA_HCENTER);
        TEXT_SetTextColor(WM_GetDialogItem(pMsg->hWin, ID_TEXT_TEMP), GUI_RED);   

        SLIDER_SetRange(WM_GetDialogItem(pMsg->hWin, ID_SLIDER_THRESH), 15, 35);
        SLIDER_SetValue(WM_GetDialogItem(pMsg->hWin, ID_SLIDER_THRESH), g_threshold);
        break;

    case WM_TIMER:
        if (Temp_Read(&raw) == 0) g_temperature = (int8_t)raw;
        if (g_autoMode) SetFan(g_temperature >= g_threshold ? 1 : 0);
        WM_SendMessageNoPara(pMsg->hWin, MSG_UPDATE_DATA);
        WM_RestartTimer(pMsg->Data.v, 1000);
        break;

    case MSG_UPDATE_DATA:
        snprintf(buf, sizeof(buf), "%d \xB0""C", g_temperature);
        TEXT_SetText(WM_GetDialogItem(pMsg->hWin, ID_TEXT_TEMP), buf);

        snprintf(buf, sizeof(buf), "Status: %d\xB0""C - FAN %s - %s",
                 g_temperature, g_fanOn ? "ON" : "OFF", g_autoMode ? "AUTO" : "HAND");
        TEXT_SetText(WM_GetDialogItem(pMsg->hWin, ID_TEXT_STATUS_VAL), buf);
        break;

    case WM_NOTIFY_PARENT:
        switch (WM_GetId(pMsg->hWinSrc)) {
        case ID_BUTTON_AUTO:
            if (pMsg->Data.v == WM_NOTIFICATION_RELEASED) { g_autoMode = 1; WM_SendMessageNoPara(pMsg->hWin, MSG_UPDATE_DATA); }
            break;
        case ID_BUTTON_MANUAL:
            if (pMsg->Data.v == WM_NOTIFICATION_RELEASED) { g_autoMode = 0; SetFan(!g_fanOn); WM_SendMessageNoPara(pMsg->hWin, MSG_UPDATE_DATA); }
            break;
        case ID_SLIDER_THRESH:
            if (pMsg->Data.v == WM_NOTIFICATION_VALUE_CHANGED) {
                g_threshold = SLIDER_GetValue(WM_GetDialogItem(pMsg->hWin, ID_SLIDER_THRESH));
                snprintf(buf, sizeof(buf), "Drempel: %d", g_threshold);
                TEXT_SetText(WM_GetDialogItem(pMsg->hWin, ID_TEXT_THRESH_VAL), buf);
                WM_SendMessageNoPara(pMsg->hWin, MSG_UPDATE_DATA);
            }
            break;
        }
        break;
    default:
        WM_DefaultProc(pMsg);
    }
}

static const GUI_WIDGET_CREATE_INFO _aDialogCreate[] = {
    { WINDOW_CreateIndirect, "Temp Monitor", ID_WINDOW_0,        0,   0, 240, 320, 0, 0x0, 0 },
    { TEXT_CreateIndirect,   "Temperatuur Monitor", ID_TEXT_TITLE1, 0,  15, 240,  25, 0, 0x0, 0 },
    { TEXT_CreateIndirect,   "-- °C",        ID_TEXT_TEMP,       0,  70, 240,  40, 0, 0x0, 0 },
    { TEXT_CreateIndirect,   "Status:",      ID_TEXT_STATUS_VAL, 15, 150, 210,  20, 0, 0x0, 0 },
    { TEXT_CreateIndirect,   "Drempel: 25",  ID_TEXT_THRESH_VAL, 15, 180, 210,  20, 0, 0x0, 0 },
    { SLIDER_CreateIndirect, NULL,           ID_SLIDER_THRESH,   35, 210, 170,  30, 0, 0x0, 0 },
    { BUTTON_CreateIndirect, "Auto",         ID_BUTTON_AUTO,     20, 260,  95,  40, 0, 0x0, 0 },
    { BUTTON_CreateIndirect, "Handmatig",    ID_BUTTON_MANUAL,  125, 260,  95,  40, 0, 0x0, 0 },
};

/* emWin MainTask */
void MainTask(void);
void MainTask(void) {
    hMainWin = GUI_CreateDialogBox(_aDialogCreate, GUI_COUNTOF(_aDialogCreate), _cbDialog, WM_HBKWIN, 0, 0);
    while (1) {
        GUI_Delay(100); 
    }
}