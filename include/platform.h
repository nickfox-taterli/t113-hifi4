#ifndef __PLATFROM_H
#define __PLATFROM_H

#define readl(reg) (*((volatile unsigned int *) (reg)))
#define writel(reg, value) *((volatile unsigned int *) (reg)) = value

#define SUNXI_UART0_BA 0x02500000
#define SUNXI_UART3_BA 0x02500C00

#define SUNXI_CCU_BASE 0x02001000

#define UART_THR 0
#define UART_RHR 0
#define UART_DLL 0
#define UART_DLH 4
#define UART_IER 4
#define UART_IIR 8
#define UART_FCR 8
#define UART_LCR 0xc
#define UART_MCR 0x10
#define UART_LSR 0x14
#define UART_MSR 0x18
#define UART_USR 0x7C

#define CCU_UART_BGR_REG (SUNXI_CCU_BASE + 0x90c)
#define CCU_UART_RST_REG (SUNXI_CCU_BASE + 0x2d8)
#define CCU_UART3_GATE (1U << 3)
#define CCU_UART3_RST (1U << 19)

/* GPIO Controller Base Address */
#define SUNXI_GPIO_BASE 0x02000000

/* GPIO Bank Size for D1/T113 */
#define SUNXI_GPIO_BANK_SIZE 0x30

/* GPIO Data Register Offset */
#define SUNXI_GPIO_DATA_OFFSET 0x10

/* GPIO Bank Numbers */
#define SUNXI_GPIO_BANK_A 0
#define SUNXI_GPIO_BANK_B 1
#define SUNXI_GPIO_BANK_C 2
#define SUNXI_GPIO_BANK_D 3
#define SUNXI_GPIO_BANK_E 4
#define SUNXI_GPIO_BANK_F 5
#define SUNXI_GPIO_BANK_G 6

/* LED GPIO Configuration */
#define LED_GPIO_BANK SUNXI_GPIO_BANK_G
#define LED_GPIO_PIN 11

/* Calculate LED GPIO Data Register Address */
#define LED_GPIO_DATA_REG_ADDR (SUNXI_GPIO_BASE + \
                                  (LED_GPIO_BANK * SUNXI_GPIO_BANK_SIZE) + \
                                  SUNXI_GPIO_DATA_OFFSET)

/* LED GPIO Pin Bit Mask */
#define LED_GPIO_PIN_BIT (1 << LED_GPIO_PIN)

/* LED Toggle Macro */
#define LED_TOG                                                   \
    do {                                                          \
        if (readl(LED_GPIO_DATA_REG_ADDR) & LED_GPIO_PIN_BIT) {   \
            writel(LED_GPIO_DATA_REG_ADDR,                        \
                   readl(LED_GPIO_DATA_REG_ADDR) & (~LED_GPIO_PIN_BIT)); \
        } else {                                                  \
            writel(LED_GPIO_DATA_REG_ADDR,                        \
                   readl(LED_GPIO_DATA_REG_ADDR) | LED_GPIO_PIN_BIT); \
        }                                                         \
    } while (0)

#define SUNXI_MSGBOX_ARM_BASE 0x03003000
#define SUNXI_MSGBOX_DSP_BASE 0x01701000

/*
 * two msgbox
 * msgbox 0  dsp->cpu  cpu read
 * msgbox 1  cpu->dsp  cpu write
 */

#define SUNXI_MSGBOX_MAX_CHANNEL 4
#define SUNXI_MSGBOX_MAX_QUEUE 8

#define SUNXI_MSGBOX_RD_IRQ_ENABLE_REG \
    (SUNXI_MSGBOX_DSP_BASE + 0x20 + (0) * 0x100)
#define SUNXI_MSGBOX_WR_IRQ_ENABLE_REG \
    (SUNXI_MSGBOX_DSP_BASE + 0x30 + (0) * 0x100)

#define SUNXI_MSGBOX_RD_IRQ_STATUS_REG \
    (SUNXI_MSGBOX_DSP_BASE + 0x24 + (0) * 0x100)
#define SUNXI_MSGBOX_WR_IRQ_STATUS_REG \
    (SUNXI_MSGBOX_DSP_BASE + 0x34 + (0) * 0x100)

#define SUNXI_MSGBOX_RD_IRQ_ENABLE(ch)     \
    writel(SUNXI_MSGBOX_RD_IRQ_ENABLE_REG, \
           readl(SUNXI_MSGBOX_RD_IRQ_ENABLE_REG) | (1 << (2 * (ch))))
#define SUNXI_MSGBOX_RD_IRQ_DISABLE(ch)    \
    writel(SUNXI_MSGBOX_RD_IRQ_ENABLE_REG, \
           readl(SUNXI_MSGBOX_RD_IRQ_ENABLE_REG) & (~(1 << (2 * (ch)))))

#define SUNXI_MSGBOX_RD_IRQ_IS_PENDING(ch) \
    (readl(SUNXI_MSGBOX_RD_IRQ_STATUS_REG) & (1 << (2 * (ch))))
#define SUNXI_MSGBOX_RD_IRQ_CLR_PENDING(ch) \
    writel(SUNXI_MSGBOX_RD_IRQ_STATUS_REG, (1 << (2 * (ch))))

#define SUNXI_MSGBOX_ARM_MSG_STATUS_REG(ch) \
    (SUNXI_MSGBOX_ARM_BASE + 0x60 + (0) * 0x100 + (ch) *0x4)
#define SUNXI_MSGBOX_DSP_MSG_STATUS_REG(ch) \
    (SUNXI_MSGBOX_DSP_BASE + 0x60 + (0) * 0x100 + (ch) *0x4)

#define SUNXI_MSGBOX_ARM_MSG_REG(ch) \
    (SUNXI_MSGBOX_ARM_BASE + 0x70 + (0) * 0x100 + (ch) *0x4)
#define SUNXI_MSGBOX_DSP_MSG_REG(ch) \
    (SUNXI_MSGBOX_DSP_BASE + 0x70 + (0) * 0x100 + (ch) *0x4)

#define TIMER1_IRQ 1
#define MSGBOX_IRQ 3

#define MSGBOX_CHANNLE 3

extern void dsp_msgbox_init(void (*rxcb)(uint32_t, uint32_t));
extern void dsp_msgbox_channel_send(uint32_t ch, uint8_t *bf, uint32_t len);

#endif