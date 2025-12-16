#ifndef __USB_PROP_H
#define __USB_PROP_H

#include "usb_core.h"
#include <stdint.h>

typedef enum _HID_REQUESTS
{
	GET_REPORT = 1,
	GET_IDLE,
	GET_PROTOCOL,

	SET_REPORT = 9,
	SET_IDLE,
	SET_PROTOCOL
} HID_REQUESTS;

#define REPORT_DESCRIPTOR 0x22

#endif /* __USB_PROP_H */
