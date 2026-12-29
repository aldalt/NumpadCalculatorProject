// Usb.c
// By Alexander Alt

#include "usb.h"

// ---------------------------------------
// USB Report Structure:
// Bit 0:    Modifier (Ctrl, Shift, etc)
// Bit 1:    Empty (0x00)
// Bit 2-7:  Keycodes (Up to 6)
// ---------------------------------------

uint8_t HidReport[8] = {0}; // 8 Byte array "report" sent to the computer over the USB interface

static DeviceMode CurrentMode = CALCMODE;

// Function to check the mode of the device
DeviceMode CheckMode(void) {
	return CurrentMode;
}

// Function to see if the mode of the device is changing
bool ModeUpdate(void) {
	static uint8_t LastPinState = GPIO_PIN_SET; // Pull up means switch defaults to high when not pressed
	static uint32_t LastPressTime = 0;
	const uint32_t DebounceMs = 50;

	uint8_t CurrentPinState = HAL_GPIO_ReadPin(MODE_GPIO_Port, MODE_Pin);
	bool ModeChanged = false;

	if (LastPinState == GPIO_PIN_SET && CurrentPinState == GPIO_PIN_RESET) { // Detect falling edge for when button is pressed
		if (HAL_GetTick() - LastPressTime >= DebounceMs) { // Add a debounce time to prevent bouncing
			LastPressTime = HAL_GetTick();

			CurrentMode = (CurrentMode == CALCMODE) ? NUMPADMODE : CALCMODE; // Toggle the mode
			ModeChanged = true;
		}
	}
	LastPinState = CurrentPinState;
	return ModeChanged;
}

// Function to get alphanumeric block keycode for numbers (so it always sends a number regardless of numlock)
uint8_t GetResultKeycode(char KeyPressed) {
	switch (KeyPressed) {
		case '1': return 0x1E;
		case '2': return 0x1F;
		case '3': return 0x20;
		case '4': return 0x21;
		case '5': return 0x22;
		case '6': return 0x23;
		case '7': return 0x24;
		case '8': return 0x25;
		case '9': return 0x26;
		case '0': return 0x27;
		case '.': return 0x37;
		case '-': return 0x2D;
		default: return 0x00;
	}
}

// Function to get the keycodes for functions in numpad mode
uint8_t GetFunctionKeycode(char KeyPressed) {
	switch(KeyPressed) {
		case '1': return 0x53;  // Numpad Numlock
		case '2': return 0x62;  // Numpad 0
		case '3': return 0x63;  // Numpad .
		case '4': return 0x58;  // Numpad Enter
		case '5': return 0x43;  // F10
		case '6': return 0x44;  // F11
		case '7': return 0x59;  // Numpad 1
		case '8': return 0x5A;  // Numpad 2
		case '9': return 0x5B;  // Numpad 3
		case '0': return 0x57;  // Numpad +
		case 'A': return 0x41;  // F8
		case 'B': return 0x42;  // F9
		case 'C': return 0x5C;  // Numpad 4
		case 'D': return 0x5D;  // Numpad 5
		case 'E': return 0x5E;  // Numpad 6
		case 'F': return 0x45;  // F12
		case 'G': return 0x3E;  // F5
		case 'H': return 0x3F;  // F6
		case 'I': return 0x5F;  // Numpad 7
		case 'J': return 0x60;  // Numpad 8
		case 'K': return 0x61;  // Numpad 9
		case 'L': return 0x3A;  // F1
		case 'M': return 0x3D;  // F4
		case 'N': return 0x40;  // F7
		case 'O': return 0x2A;  // Backspace
		case 'P': return 0x54;  // Numpad /
		case 'Q': return 0x55;  // Numpad *
		case 'R': return 0x56;  // Numpad -
		case 'S': return 0x3B;  // F2
		case 'T': return 0x3C;  // F3
		default: return 0x00;
	}
}

// Function to send a character over USB - Send report to for key press, send empty report for key release
void UsbSendKeystroke(uint8_t Modifier, uint8_t Keycode) {
	HidReport[0] = Modifier;
	HidReport[2] = Keycode;
	USBD_HID_SendReport(&hUsbDeviceFS, HidReport, sizeof(HidReport)); // Report for key press
	HAL_Delay(15);

	HidReport[0] = 0x00;
	HidReport[2] = 0x00;
	USBD_HID_SendReport(&hUsbDeviceFS, HidReport, sizeof(HidReport)); // Report for key release
	HAL_Delay(15);
}

// Function to send a numeric result over USB
void UsbSendResult(double Result) {
	uint8_t Index = 0;
	char Buffer[32];
	snprintf(Buffer, sizeof(Buffer), "%.10g", Result); // Use snprintf to convert the double result to a string

	while (Buffer[Index] != '\0') {
		UsbSendKeystroke(0x00, GetResultKeycode(Buffer[Index])); // Send each character one by one
		Index++;
	}
}

