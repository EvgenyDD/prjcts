#include "usb_prop.h"
#include "hw_config.h"
#include "usb_conf.h"
#include "usb_desc.h"
#include "usb_istr.h"
#include "usb_lib.h"
#include "usb_pwr.h"
#include <stdbool.h>

DEVICE Device_Table = {EP_NUM, 1};

static uint32_t ProtocolValue = 0;

static void HID_Status_In(void) {}
static void HID_Status_Out(void) {}
static void HID_GetStatus(void) {}
static void HID_GetInterface(void) {}
static void HID_GetConfiguration(void) {}
static void HID_SetInterface(void) {}
static void HID_SetDeviceFeature(void) {}
static void HID_SetEndPointFeature(void) {}
static void HID_ClearFeature(void) {}

static void HID_SetConfiguration(void)
{
	DEVICE_INFO *pInfo = &Device_Info;
	if(pInfo->Current_Configuration != 0) bDeviceState = CONFIGURED;
}

static void HID_SetDeviceAddress(void)
{
	bDeviceState = ADDRESSED;
}

USER_STANDARD_REQUESTS User_Standard_Requests = {
	HID_GetConfiguration,
	HID_SetConfiguration,
	HID_GetInterface,
	HID_SetInterface,
	HID_GetStatus,
	HID_ClearFeature,
	HID_SetEndPointFeature,
	HID_SetDeviceFeature,
	HID_SetDeviceAddress,
};

ONE_DESCRIPTOR Device_Descriptor = {(uint8_t *)CUBE_DeviceDescriptor, CUBE_SIZ_DEVICE_DESC};
ONE_DESCRIPTOR Config_Descriptor = {(uint8_t *)Joystick_ConfigDescriptor, CUBE_SIZ_CONFIG_DESC};
ONE_DESCRIPTOR CUBE_Report_Descriptor = {(uint8_t *)CUBE_ReportDescriptor, HID_MOUSE_REPORT_DESC_SIZE};
ONE_DESCRIPTOR CUBE_Hid_Descriptor = {(uint8_t *)Joystick_ConfigDescriptor + CUBE_OFF_HID_DESC, CUBE_SIZ_HID_DESC};

ONE_DESCRIPTOR String_Descriptor[4] = {
	{(uint8_t *)CUBE_StringLangID, CUBE_SIZ_STRING_LANGID},
	{(uint8_t *)CUBE_StringVendor, CUBE_SIZ_STRING_VENDOR},
	{(uint8_t *)CUBE_StringProduct, CUBE_SIZ_STRING_PRODUCT},
	{(uint8_t *)CUBE_StringSerial, CUBE_SIZ_STRING_SERIAL}};

static void IntToUnicode(uint32_t value, uint8_t *pbuf, uint8_t len)
{
	for(uint8_t idx = 0; idx < len; idx++)
	{
		if(((value >> 28)) < 0xA)
		{
			pbuf[2 * idx] = (value >> 28) + '0';
		}
		else
		{
			pbuf[2 * idx] = (value >> 28) + 'A' - 10;
		}
		value = value << 4;
		pbuf[2 * idx + 1] = 0;
	}
}

static void Get_SerialNum(void)
{
	uint32_t Device_Serial0, Device_Serial1, Device_Serial2;

	Device_Serial0 = *(volatile uint32_t *)(0x1FFFF7E8);
	Device_Serial1 = *(volatile uint32_t *)(0x1FFFF7EC);
	Device_Serial2 = *(volatile uint32_t *)(0x1FFFF7F0);

	Device_Serial0 += Device_Serial2;

	if(Device_Serial0 != 0)
	{
		IntToUnicode(Device_Serial0, &CUBE_StringSerial[2], 8);
		IntToUnicode(Device_Serial1, &CUBE_StringSerial[18], 4);
	}
}

static void HID_init(void)
{
	Get_SerialNum();
	pInformation->Current_Configuration = 0;
	PowerOn();
	USB_SIL_Init();
	bDeviceState = UNCONNECTED;
}

static void HID_Reset(void)
{
	/* Set HID_DEVICE as not configured */
	pInformation->Current_Configuration = 0;
	pInformation->Current_Interface = 0; /*the default Interface*/

	/* Current Feature initialization */
	pInformation->Current_Feature = Joystick_ConfigDescriptor[7];
	SetBTABLE(0);

	/* Initialize Endpoint 0 */
	SetEPType(ENDP0, EP_CONTROL);
	SetEPTxStatus(ENDP0, EP_TX_STALL);
	SetEPRxAddr(ENDP0, ENDP0_RXADDR);
	SetEPTxAddr(ENDP0, ENDP0_TXADDR);
	Clear_Status_Out(ENDP0);
	SetEPRxCount(ENDP0, Device_Property.MaxPacketSize);
	SetEPRxValid(ENDP0);

	/* Initialize Endpoint 1 */
	SetEPType(ENDP1, EP_INTERRUPT);
	SetEPTxAddr(ENDP1, ENDP1_TXADDR);
	SetEPTxCount(ENDP1, 4);
	SetEPRxStatus(ENDP1, EP_RX_DIS);
	SetEPTxStatus(ENDP1, EP_TX_NAK);

	/* Set this device to response on default address */
	SetDeviceAddress(0);
	bDeviceState = ATTACHED;
}

static uint8_t *Joystick_GetProtocolValue(uint16_t Length)
{
	if(Length == 0)
	{
		pInformation->Ctrl_Info.Usb_wLength = 1;
		return NULL;
	}
	else
	{
		return (uint8_t *)(&ProtocolValue);
	}
}

static uint8_t *HID_GetReportDescriptor(uint16_t Length) { return Standard_GetDescriptorData(Length, &CUBE_Report_Descriptor); }
static uint8_t *HID_GetHIDDescriptor(uint16_t Length) { return Standard_GetDescriptorData(Length, &CUBE_Hid_Descriptor); }

static RESULT HID_Data_Setup(uint8_t RequestNo)
{
	uint8_t *(*CopyRoutine)(uint16_t);

	CopyRoutine = NULL;
	if((RequestNo == GET_DESCRIPTOR) && (Type_Recipient == (STANDARD_REQUEST | INTERFACE_RECIPIENT)) && (pInformation->USBwIndex0 == 0))
	{
		if(pInformation->USBwValue1 == REPORT_DESCRIPTOR)
		{
			CopyRoutine = HID_GetReportDescriptor;
		}
		else if(pInformation->USBwValue1 == HID_DESCRIPTOR_TYPE)
		{
			CopyRoutine = HID_GetHIDDescriptor;
		}
	}
	else if((Type_Recipient == (CLASS_REQUEST | INTERFACE_RECIPIENT)) && RequestNo == GET_PROTOCOL)
	{
		CopyRoutine = Joystick_GetProtocolValue;
	}

	if(CopyRoutine == NULL) return USB_UNSUPPORT;
	pInformation->Ctrl_Info.CopyData = CopyRoutine;
	pInformation->Ctrl_Info.Usb_wOffset = 0;
	(*CopyRoutine)(0);

	return USB_SUCCESS;
}

static RESULT HID_SetProtocol(void)
{
	uint8_t wValue0 = pInformation->USBwValue0;
	ProtocolValue = wValue0;
	return USB_SUCCESS;
}

static RESULT HID_NoData_Setup(uint8_t RequestNo)
{
	if((Type_Recipient == (CLASS_REQUEST | INTERFACE_RECIPIENT)) && (RequestNo == SET_PROTOCOL)) return HID_SetProtocol();
	return USB_UNSUPPORT;
}

static uint8_t *HID_GetDeviceDescriptor(uint16_t Length) { return Standard_GetDescriptorData(Length, &Device_Descriptor); }
static uint8_t *HID_GetConfigDescriptor(uint16_t Length) { return Standard_GetDescriptorData(Length, &Config_Descriptor); }
static uint8_t *HID_GetStringDescriptor(uint16_t Length)
{
	uint8_t wValue0 = pInformation->USBwValue0;
	if(wValue0 > 4) return NULL;
	return Standard_GetDescriptorData(Length, &String_Descriptor[wValue0]);
}

static RESULT HID_Get_Interface_Setting(uint8_t Interface, uint8_t AlternateSetting)
{
	if(AlternateSetting > 0 || Interface > 0) return USB_UNSUPPORT;
	return USB_SUCCESS;
}

DEVICE_PROP Device_Property = {
	HID_init,
	HID_Reset,
	HID_Status_In,
	HID_Status_Out,
	HID_Data_Setup,
	HID_NoData_Setup,
	HID_Get_Interface_Setting,
	HID_GetDeviceDescriptor,
	HID_GetConfigDescriptor,
	HID_GetStringDescriptor,
	0,
	0x40 /*MAX PACKET SIZE*/
};