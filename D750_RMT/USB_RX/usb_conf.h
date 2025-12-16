#ifndef __USB_CONF_H
#define __USB_CONF_H

#define EP_NUM (2)

/* EP0  */
/* rx/tx buffer base address */
#define ENDP0_RXADDR (0x18)
#define ENDP0_TXADDR (0x58)

/* EP1  */
/* tx buffer base address */
#define ENDP1_TXADDR (0x100)

/* IMR_MSK */
/* mask defining which events has to be handled by the device application software */
#define IMR_MSK (CNTR_CTRM | CNTR_WKUPM | CNTR_SUSPM | CNTR_ERRM | CNTR_SOFM | CNTR_ESOFM | CNTR_RESETM)

#endif /* __USB_CONF_H */
