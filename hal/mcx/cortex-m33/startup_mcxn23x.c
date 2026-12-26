/* MCXN235 / MCXN236 startup. Vector names and order: NXP's startup_MCXN236.S. */
#include <stdint.h>


/* Registers Reset_Handler needs (non-secure alias, as in NXP's projects without TrustZone) */
#define SYSCON_ECC_ENABLE_CTRL  (*(volatile uint32_t *)0x40000E44UL)
#define SCB_VTOR                (*(volatile uint32_t *)0xE000ED08UL)
#define SCB_CPACR               (*(volatile uint32_t *)0xE000ED88UL)


extern uint32_t _stack;   /* Top of RAM     (initial SP)            */
extern uint32_t _etext;   /* End of .text in Flash (LMA of .data)   */
extern uint32_t _sdata;   /* Start of .data in RAM (VMA)            */
extern uint32_t _edata;   /* End   of .data in RAM                  */
extern uint32_t _sbss;    /* Start of .bss  in RAM                  */
extern uint32_t _ebss;    /* End   of .bss  in RAM                  */

int main(void);
void Reset_Handler(void) __attribute__((weak, noreturn));
static void Default_Handler(void);

/* Cortex-M33 core handlers */
void NMI_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SecureFault_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)              __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)           __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)          __attribute__((weak, alias("Default_Handler")));

/* Peripheral IRQs 0..155: X(name) stands for name_IRQHandler */
#define MCXN23X_IRQS(X) \
    /*   0 */ X(OR) X(EDMA_0_CH0) X(EDMA_0_CH1) X(EDMA_0_CH2) \
    /*   4 */ X(EDMA_0_CH3) X(EDMA_0_CH4) X(EDMA_0_CH5) X(EDMA_0_CH6) \
    /*   8 */ X(EDMA_0_CH7) X(EDMA_0_CH8) X(EDMA_0_CH9) X(EDMA_0_CH10) \
    /*  12 */ X(EDMA_0_CH11) X(EDMA_0_CH12) X(EDMA_0_CH13) X(EDMA_0_CH14) \
    /*  16 */ X(EDMA_0_CH15) X(GPIO00) X(GPIO01) X(GPIO10) \
    /*  20 */ X(GPIO11) X(GPIO20) X(GPIO21) X(GPIO30) \
    /*  24 */ X(GPIO31) X(GPIO40) X(GPIO41) X(GPIO50) \
    /*  28 */ X(GPIO51) X(UTICK0) X(MRT0) X(CTIMER0) \
    /*  32 */ X(CTIMER1) X(Reserved49) X(CTIMER2) X(LP_FLEXCOMM0) \
    /*  36 */ X(LP_FLEXCOMM1) X(LP_FLEXCOMM2) X(LP_FLEXCOMM3) X(LP_FLEXCOMM4) \
    /*  40 */ X(LP_FLEXCOMM5) X(LP_FLEXCOMM6) X(LP_FLEXCOMM7) X(Reserved59) \
    /*  44 */ X(Reserved60) X(ADC0) X(ADC1) X(PINT0) \
    /*  48 */ X(PDM_EVENT) X(Reserved65) X(Reserved66) X(USB0_DCD) \
    /*  52 */ X(RTC) X(SMARTDMA) X(Reserved70) X(CTIMER3) \
    /*  56 */ X(CTIMER4) X(OS_EVENT) X(Reserved74) X(SAI0) \
    /*  60 */ X(SAI1) X(Reserved77) X(CAN0) X(CAN1) \
    /*  64 */ X(Reserved80) X(Reserved81) X(USB1_HS_PHY) X(USB1_HS) \
    /*  68 */ X(SEC_HYPERVISOR_CALL) X(Reserved85) X(Reserved86) X(Freqme) \
    /*  72 */ X(SEC_VIO) X(ELS) X(PKC) X(PUF) \
    /*  76 */ X(Reserved92) X(EDMA_1_CH0) X(EDMA_1_CH1) X(EDMA_1_CH2) \
    /*  80 */ X(EDMA_1_CH3) X(EDMA_1_CH4) X(EDMA_1_CH5) X(EDMA_1_CH6) \
    /*  84 */ X(EDMA_1_CH7) X(Reserved101) X(Reserved102) X(Reserved103) \
    /*  88 */ X(Reserved104) X(Reserved105) X(Reserved106) X(Reserved107) \
    /*  92 */ X(Reserved108) X(CDOG0) X(CDOG1) X(I3C0) \
    /*  96 */ X(I3C1) X(Reserved113) X(GDET) X(VBAT0) \
    /* 100 */ X(EWM0) X(Reserved117) X(Reserved118) X(Reserved119) \
    /* 104 */ X(Reserved120) X(FLEXIO) X(Reserved122) X(Reserved123) \
    /* 108 */ X(Reserved124) X(HSCMP0) X(HSCMP1) X(Reserved127) \
    /* 112 */ X(FLEXPWM0_RELOAD_ERROR) X(FLEXPWM0_FAULT) X(FLEXPWM0_SUBMODULE0) X(FLEXPWM0_SUBMODULE1) \
    /* 116 */ X(FLEXPWM0_SUBMODULE2) X(FLEXPWM0_SUBMODULE3) X(FLEXPWM1_RELOAD_ERROR) X(FLEXPWM1_FAULT) \
    /* 120 */ X(FLEXPWM1_SUBMODULE0) X(FLEXPWM1_SUBMODULE1) X(FLEXPWM1_SUBMODULE2) X(FLEXPWM1_SUBMODULE3) \
    /* 124 */ X(QDC0_COMPARE) X(QDC0_HOME) X(QDC0_WDG_SAB) X(QDC0_IDX) \
    /* 128 */ X(QDC1_COMPARE) X(QDC1_HOME) X(QDC1_WDG_SAB) X(QDC1_IDX) \
    /* 132 */ X(ITRC0) X(Reserved149) X(ELS_ERR) X(PKC_ERR) \
    /* 136 */ X(ERM_SINGLE_BIT_ERROR) X(ERM_MULTI_BIT_ERROR) X(FMU0) X(Reserved155) \
    /* 140 */ X(Reserved156) X(Reserved157) X(Reserved158) X(LPTMR0) \
    /* 144 */ X(LPTMR1) X(SCG) X(SPC) X(WUU) \
    /* 148 */ X(PORT_EFT) X(Reserved165) X(Reserved166) X(Reserved167) \
    /* 152 */ X(WWDT0) X(WWDT1) X(CMC0) X(Reserved171)

#define DECLARE_IRQ(name)  void name##_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
#define VECTOR_IRQ(name)   name##_IRQHandler,

MCXN23X_IRQS(DECLARE_IRQ)


__attribute__((used, section(".vectors")))
const void* const vector_table[] =
{
    /* Cortex-M33 core */
    &_stack,                    /* 0x000 - Initial stack pointer     */
    Reset_Handler,              /* 0x004 - Reset                     */
    NMI_Handler,                /* 0x008 - NMI                       */
    HardFault_Handler,          /* 0x00C - Hard fault                */
    MemManage_Handler,          /* 0x010 - Memory management fault   */
    BusFault_Handler,           /* 0x014 - Bus fault                 */
    UsageFault_Handler,         /* 0x018 - Usage fault               */
    SecureFault_Handler,        /* 0x01C - Secure fault              */
    0,                          /* 0x020 - Reserved                  */
    0,                          /* 0x024 - Reserved                  */
    0,                          /* 0x028 - Reserved                  */
    SVC_Handler,                /* 0x02C - SVCall                    */
    DebugMon_Handler,           /* 0x030 - Debug monitor             */
    0,                          /* 0x034 - Reserved                  */
    PendSV_Handler,             /* 0x038 - PendSV                    */
    SysTick_Handler,            /* 0x03C - SysTick                   */

    /* 0x040 - Peripheral IRQs 0..155 */
    MCXN23X_IRQS(VECTOR_IRQ)
};

_Static_assert(sizeof(vector_table) / sizeof(vector_table[0]) == 16 + 156, "vector table length");


void Reset_Handler(void)
{
    /* RAM ECC off, as NXP's SystemInit does: all of `ram` is usable, and reading
     * never-written RAM doesn't fault */
    SYSCON_ECC_ENABLE_CTRL = 0U;

    SCB_VTOR = (uint32_t)vector_table;

    /* Built with -mfloat-abi=hard: enable the FPU (CP10, CP11) before any FP instruction */
    SCB_CPACR |= 0xFU << 20;
    __asm volatile ("dsb\n isb");

    /* Copy initialised data section from Flash (LMA) to RAM (VMA) */
    uint32_t *src = &_etext;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst++ = *src++;
    }

    /* Zero-initialise the BSS section */
    dst = &_sbss;
    while (dst < &_ebss)
    {
        *dst++ = 0U;
    }

    /* Branch to application */
    main();

    /* main() must never return for a bare-metal target */
    while (1) {}
}


static void Default_Handler(void)
{
    while (1) {}
}