#include "stm32f10x_it.h"
#include "hw_config.h"
#include "usb_istr.h"
#include "usb_lib.h"

void NMI_Handler(void) {}
void SVC_Handler(void) {}
void DebugMon_Handler(void) {}
void PendSV_Handler(void) {}

void USB_LP_CAN1_RX0_IRQHandler(void) { USB_Istr(); }
