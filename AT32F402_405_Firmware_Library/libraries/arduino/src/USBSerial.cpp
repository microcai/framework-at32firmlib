/*
  Copyright (c) 2015 Arduino LLC.  All right reserved.

  This library is free software; you can redistribute it and/or
  modify it under the terms of the GNU Lesser General Public
  License as published by the Free Software Foundation; either
  version 2.1 of the License, or (at your option) any later version.

  This library is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  See the GNU Lesser General Public License for more details.

  You should have received a copy of the GNU Lesser General Public
  License along with this library; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
*/

#if defined(USBD_USE_CDC)

#include "at32f402_405_gpio.h"
#include "USBSerial.h"
#include "usb_conf.h"
#include "usb_core.h"
#include "usbd_int.h"
#include "cdc_class.h"
#include "cdc_desc.h"
#include "string.h"
#include "libcore/delay.h"

#ifdef USBCON
USBSerial Serial;
#else
USBSerial SerialUSB;
#endif

static otg_core_type otg_core_struct = {0};
static uint32_t usb_tx_buffer[64];

void USBSerial::begin(void)
{
  /* enable otghs clock */
  crm_periph_clock_enable(CRM_OTGHS_PERIPH_CLOCK, TRUE);

  // usb_gpio_config();

  /* enable otgfs irq */
  nvic_irq_enable(OTGHS_WKUP_IRQn, 0, 0);
  nvic_irq_enable(OTGHS_IRQn, 0, 0);

  usbd_init(&otg_core_struct,
            USB_HIGH_SPEED_CORE_ID,
            USB_OTG2_ID,
            &cdc_class_handler,
            &cdc_desc_handler);
}

void USBSerial::begin(uint32_t /* baud_count */)
{
  // uart config is ignored in USB-CDC
  begin();
}

void USBSerial::begin(uint32_t /* baud_count */, uint8_t /* config */)
{
  // uart config is ignored in USB-CDC
  begin();
}

void USBSerial::end()
{
}

int USBSerial::availableForWrite()
{
  // Just transmit queue size, available for write
  return static_cast<int>(sizeof(usb_tx_buffer));
}

size_t USBSerial::write(uint8_t ch)
{
  // Just write single-byte buffer.
  return write(&ch, 1);
}

size_t USBSerial::write(const uint8_t *buffer, size_t size)
{
  size_t rest = size;

  memcpy(usb_tx_buffer, buffer, size);
  usb_vcp_send_data(&otg_core_struct.dev, (uint8_t *)usb_tx_buffer, size);
  return size;
}

int USBSerial::available(void)
{
  // Just ReceiveQueue size, available for reading
  return static_cast<int>(0);
}

int USBSerial::read(void)
{
  return 0;
}

size_t USBSerial::readBytes(char *buffer, size_t length)
{
  uint16_t read;
  read = usb_vcp_get_rxdata(&otg_core_struct.dev, (uint8_t *)buffer);
  return read;
}

size_t USBSerial::readBytesUntil(char terminator, char *buffer, size_t length)
{
  uint16_t read;
  read = usb_vcp_get_rxdata(&otg_core_struct.dev, (uint8_t *)buffer);
  return read;
}

int USBSerial::peek(void)
{
  return 0;
}

void USBSerial::flush(void)
{
}

uint32_t USBSerial::baud()
{
  return 115200;
}

uint8_t USBSerial::stopbits()
{
  return ONE_STOP_BIT;
}

uint8_t USBSerial::paritytype()
{
  return NO_PARITY;
}

uint8_t USBSerial::numbits()
{
  return 8;
}

void USBSerial::dtr(bool enable)
{
}

bool USBSerial::dtr(void)
{
  return false;
}

bool USBSerial::rts(void)
{
  return false;
}

USBSerial::operator bool()
{
  return false;
}

/**
  * @brief  this function handles OTGHS handler.
  * @param  none
  * @retval none
  */
extern "C" void OTGHS_IRQHandler(void)
{
  /* add user code begin OTGHS_IRQ 0 */

  /* add user code end OTGHS_IRQ 0 */


  usbd_irq_handler(&otg_core_struct);

  /* add user code begin OTGHS_IRQ 1 */

  /* add user code end OTGHS_IRQ 1 */
}

extern "C" void OTGHS_WKUP_IRQHandler(void)
{}

extern "C" void OTGFS1_IRQHandler(void) __attribute__((strong));

/**
  * @brief  this function handles otgfs interrupt.
  * @param  none
  * @retval none
  */
extern "C" void OTGFS1_IRQHandler(void)
{
  gpio_bits_set(GPIOC, 13);
  // delay_ms(50);
  // gpio_bits_reset(GPIOC, 13);
  // usbd_irq_handler(&otg_core_struct);
}

extern "C" void OTGFS1_WKUP_IRQn_IRQHandler(void)
{
  exint_flag_clear(OTG_WKUP_EXINT_LINE);
}


/**
  * @brief  usb delay millisecond function.
  * @param  ms: number of millisecond delay
  * @retval none
  */
void __WEAK usb_delay_ms(uint32_t ms)
{
  /* user can define self delay function */
  delay_ms(ms);
}

/**
  * @brief  usb delay microsecond function.
  * @param  us: number of microsecond delay
  * @retval none
  */
void usb_delay_us(uint32_t us)
{
  delay_us(us);
}


#endif // USBCON && USBD_USE_CDC
