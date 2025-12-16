#include "usb_desc.h"
#include "usb_lib.h"

#define HID_INT_EP_INTERVAL 10

/* USB Standard Device Descriptor */
uint8_t CUBE_DeviceDescriptor[CUBE_SIZ_DEVICE_DESC] = {
	CUBE_SIZ_DEVICE_DESC,		// = 18
	USB_DEVICE_DESCRIPTOR_TYPE, // bDescriptorType - ,    .    - Device descriptor
	0x00, 0x02,					// bcdUSB -    USB  . 2.0

	// ,    ,   USB.   ,
	0x00, // bDeviceClass
	0x00, // bDeviceSubClass
	0x00, // bDeviceProtocol

	0x40, // bMaxPacketSize -     Endpoint 0 ( )

	//    VID  PID,     ,     .
	//      VID,
	0x83, 0x04, // idVendor (0x0483)
	0x11, 0x57, // idProduct (0x5711)

	0x00, 0x01, // bcdDevice rel. DEVICE_VER_H.DEVICE_VER_L

	//    ,  ,    .
	//
	//         VID/PID  .
	1,	 // Index of string descriptor describing manufacturer
	2,	 // Index of string descriptor describing product
	3,	 // Index of string descriptor describing the device serial number
	0x01 // bNumConfigurations -   .   .
}; /* CustomHID_DeviceDescriptor */

/* USB Configuration Descriptor */
/*   All Descriptors (Configuration, Interface, Endpoint, Class, Vendor */
uint8_t Joystick_ConfigDescriptor[CUBE_SIZ_CONFIG_DESC] = {
	0x09,							   // bLength:
	USB_CONFIGURATION_DESCRIPTOR_TYPE, // bDescriptorType:   -
	CUBE_SIZ_CONFIG_DESC,
	0x00, // wTotalLength:

	0x01, // bNumInterfaces:
	0x01, // bConfigurationValue:
	0x00, // iConfiguration:  ,
	0xE0, // bmAttributes:  ,       USB
	0xFA, // MaxPower 500 mA

	/**************   ****************/
	0x09,						   // bLength:
	USB_INTERFACE_DESCRIPTOR_TYPE, // bDescriptorType:   -
	0x00,						   // bInterfaceNumber:    - 0
	0x00,						   // bAlternateSetting:   ,
	0x01,						   // bNumEndpoints -  .
	0x03,						   // bInterfaceClass:   - HID
	0x01,						   // bInterfaceSubClass :  .
	0x02,						   // nInterfaceProtocol :
	0,							   // iInterface:  ,

	/******************** HID  ********************/
	0x09,				 // bLength:  HID-
	HID_DESCRIPTOR_TYPE, // bDescriptorType:   - HID
	0x11,
	0x01,						// bcdHID:   HID 1.1
	0x00,						// bCountryCode:   ( )
	0x01,						// bNumDescriptors:    report
	HID_REPORT_DESCRIPTOR_TYPE, // bDescriptorType:   - report
	HID_MOUSE_REPORT_DESC_SIZE,
	0x00, // wItemLength:  report-

	/********************    (endpoints) ********************/
	0x07,						  // bLength:
	USB_ENDPOINT_DESCRIPTOR_TYPE, //   - endpoints
	HID_INT_EP,					  // bEndpointAddress:      1(IN)
	0x03,						  // bmAttributes:    - Interrupt endpoint
	HID_INT_EP_SIZE,			  // wMaxPacketSize:  Bytes max
	0x00,						  //
	HID_INT_EP_INTERVAL,		  // bInterval: Polling Interval (32 ms)=0x20
};

uint8_t CUBE_ReportDescriptor[HID_MOUSE_REPORT_DESC_SIZE] = {
	0x05, 0x01, // USAGE_PAGE (Generic Desktop)
	0x09, 0x02, // USAGE (Mouse)
	0xA1, 0x01, // COLLECTION (Application)
	0x09, 0x01, //   USAGE (Pointer)

	0xA1, 0x00, //   COLLECTION (Physical)
	0x05, 0x09, //     USAGE_PAGE (Button)
	0x19, 0x01, //     USAGE_MINIMUM (Button 1)
	0x29, 0x03, //     USAGE_MAXIMUM (Button 3)

	0x15, 0x00, //     LOGICAL_MINIMUM (0)
	0x25, 0x01, //     LOGICAL_MAXIMUM (1)
	0x95, 0x03, //     REPORT_COUNT (3)
	0x75, 0x01, //     REPORT_SIZE (1)

	0x81, 0x02, //     INPUT (Data,Var,Abs)
	0x95, 0x01, //     REPORT_COUNT (1)
	0x75, 0x05, //     REPORT_SIZE (5)
	0x81, 0x01, //     INPUT (Cnst,Var,Abs)

	0x05, 0x01, //     USAGE_PAGE (Generic Desktop)
	0x09, 0x30, //     USAGE (X)
	0x09, 0x31, //     USAGE (Y)
	0x09, 0x38,

	0x15, 0x81, //     LOGICAL_MINIMUM (-127)
	0x25, 0x7F, //     LOGICAL_MAXIMUM (127)
	0x75, 0x08, //     REPORT_SIZE (8)
	0x95, 0x03, //     REPORT_COUNT (2)

	0x81, 0x06, //     INPUT (Data,Var,Rel)
	0xC0, 0x09,
	0x3c, 0x05,
	0xff, 0x09,

	0x01, 0x15,
	0x00, 0x25,
	0x01, 0x75,
	0x01, 0x95,

	0x02, 0xb1,
	0x22, 0x75,
	0x06, 0x95,
	0x01, 0xb1,

	0x01, 0xc0 //   END_COLLECTION
}; /* CUBE_ReportDescriptor */

/* USB String Descriptors (optional) */
uint8_t CUBE_StringLangID[CUBE_SIZ_STRING_LANGID] = {
	CUBE_SIZ_STRING_LANGID, /* =4*/
	USB_STRING_DESCRIPTOR_TYPE,
	0x09,
	0x04}; /* LangID = 0x0409: U.S. English */

uint8_t CUBE_StringVendor[CUBE_SIZ_STRING_VENDOR] = {
	CUBE_SIZ_STRING_VENDOR,		/* Size of Vendor string = 10*/
	USB_STRING_DESCRIPTOR_TYPE, /* bDescriptorType*/
	/* Manufacturer: "STMicroelectronics" */
	'E', 0, '.', 0, 'D', 0, '.', 0};

uint8_t CUBE_StringProduct[CUBE_SIZ_STRING_PRODUCT] = {
	CUBE_SIZ_STRING_PRODUCT,	/* bLength = 22*/
	USB_STRING_DESCRIPTOR_TYPE, /* bDescriptorType */
	'C', 0, 'U', 0, 'B', 0, 'E', 0, ' ', 0, 'S', 0, 'T', 0,
	'M', 0, '3', 0, '2', 0};
uint8_t CUBE_StringSerial[CUBE_SIZ_STRING_SERIAL] = {
	CUBE_SIZ_STRING_SERIAL,		/* bLength = 26 */
	USB_STRING_DESCRIPTOR_TYPE, /* bDescriptorType */
	'U', 0, 'S', 0, 'B', 0, ' ', 0, 'C', 0, 'U', 0, 'B', 0, 'E'};
