// Usb.h
// By Alexander Alt

#ifndef __USB_H__
#define __USB_H__

#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#include "usbd_hid.h"

extern USBD_HandleTypeDef hUsbDeviceFS;

typedef enum {
	CALCMODE = 0,
	NUMPADMODE = 1
} DeviceMode;

DeviceMode CheckMode(void);
bool ModeUpdate(void);
uint8_t GetResultKeycode(char KeyPressed);
uint8_t GetFunctionKeycode(char KeyPressed);
void UsbSendKeystroke(uint8_t Modifier, uint8_t Keycode);
void UsbSendResult(double Result);

#endif
