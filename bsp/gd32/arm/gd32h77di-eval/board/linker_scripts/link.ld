/*
 * linker script for GD32H77x with GNU ld
 * Based on GD32H77x CMSIS reference linker script
 */

MEMORY
{
  ENVM     (rx) : ORIGIN = 0x08000000, LENGTH = 2048K  /* 2MB eNVM flash */
  FLASH    (rx) : ORIGIN = 0x08200000, LENGTH = 7680K  /* 7.5MB external flash */
  AXISRAM  (xrw): ORIGIN = 0x24000000, LENGTH = 512K   /* 512KB AXI SRAM */
  ITCMRAM  (xrw): ORIGIN = 0x00000000, LENGTH = 128K   /* 128KB ITCM RAM */
  DTCMRAM  (xrw): ORIGIN = 0x20000000, LENGTH = 256K   /* 256KB DTCM RAM */
  SRAM0    (xrw): ORIGIN = 0x30000000, LENGTH = 16K    /* 16KB SRAM0 */
  SRAM1    (xrw): ORIGIN = 0x30004000, LENGTH = 16K    /* 16KB SRAM1 */
}

ENTRY(Reset_Handler)

__stack_size = DEFINED(__stack_size) ? __stack_size : 0x400;
__heap_size  = DEFINED(__heap_size)  ? __heap_size  : 0x400;

SECTIONS
{
  /* ISR vectors - must be placed at ENVM flash start */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } > ENVM

  /* program code */
  .text :
  {
    . = ALIGN(4);
    _stext = .;
    *(.text)
    *(.text.*)
    *(.glue_7)
    *(.glue_7t)
    *(.eh_frame)
    *(.gnu.linkonce.t*)
    KEEP(*(.init))
    KEEP(*(.fini))

    /* RT-Thread: finsh shell symbol table */
    . = ALIGN(4);
    __fsymtab_start = .;
    KEEP(*(FSymTab))
    __fsymtab_end = .;
    . = ALIGN(4);
    __vsymtab_start = .;
    KEEP(*(VSymTab))
    __vsymtab_end = .;
    . = ALIGN(4);

    /* RT-Thread: auto-init table */
    . = ALIGN(4);
    __rt_init_start = .;
    KEEP(*(SORT(.rti_fn*)))
    __rt_init_end = .;

    . = ALIGN(4);
    _etext = .;
  } > ENVM

  /* read-only data (constants) */
  .rodata :
  {
    . = ALIGN(4);
    *(.rodata)
    *(.rodata*)
    *(.gnu.linkonce.r*)
    . = ALIGN(4);
  } > ENVM

  /* exception unwind table */
  .ARM.extab :
  {
    *(.ARM.extab* .gnu.linkonce.armextab.*)
  } > ENVM

  /* exception unwind index */
  .ARM :
  {
    __exidx_start = .;
    *(.ARM.exidx*)
    __exidx_end = .;
  } > ENVM

  /* ARM build attributes */
  .ARM.attributes :
  {
    *(.ARM.attributes)
  } > ENVM

  .preinit_array :
  {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP(*(.preinit_array*))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  } > ENVM

  .init_array :
  {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP(*(SORT(.init_array.*)))
    KEEP(*(.init_array*))
    PROVIDE_HIDDEN (__init_array_end = .);
  } > ENVM

  .fini_array :
  {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP(*(.fini_array*))
    KEEP(*(SORT(.fini_array.*)))
    PROVIDE_HIDDEN (__fini_array_end = .);
  } > ENVM

  /* initialized data: stored in ENVM, copied to AXISRAM at startup */
  _sidata = LOADADDR(.data);
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data.*)
    *(.gnu.linkonce.d*)
    . = ALIGN(4);
    _edata = .;
  } > AXISRAM AT> ENVM

  /* initial stack - placed BEFORE .bss so that RT-Thread heap (starting
     at __bss_end) does not overlap with the initial MSP stack */
  .stack :
  {
    . = ALIGN(8);
    . = . + __stack_size;
    . = ALIGN(8);
    _estack = .;
    _sp = .;
  } > AXISRAM

  /* uninitialized data */
  .bss :
  {
    . = ALIGN(4);
    _sbss = .;
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss.*)
    *(COMMON)
    *(.bss.init)
    . = ALIGN(4);
    _ebss = .;
    __bss_end__ = _ebss;
    __bss_end = _ebss;
  } > AXISRAM

  _end = .;

  /* ITCM RAM: loaded from ENVM, executes at 0x00000000 */
  _siitcmram = LOADADDR(.itcmram);
  .itcmram :
  {
    . = ALIGN(4);
    _sitcmram = .;
    *(.itcmram)
    *(.itcmram*)
    . = ALIGN(4);
    _eitcmram = .;
  } > ITCMRAM AT> ENVM

  /* DTCM RAM: loaded from ENVM, runs at 0x20000000 */
  _sidtcmram = LOADADDR(.dtcmram);
  .dtcmram :
  {
    . = ALIGN(4);
    _sdtcmram = .;
    *(.dtcmram)
    *(.dtcmram*)
    . = ALIGN(4);
    _edtcmram = .;
  } > DTCMRAM AT> ENVM

  /* SRAM0 section */
  _sisram0 = LOADADDR(.sram0);
  .sram0 :
  {
    . = ALIGN(4);
    _ssram0 = .;
    *(.sram0)
    *(.sram0*)
    . = ALIGN(4);
    _esram0 = .;
  } > SRAM0 AT> ENVM

  /* SRAM1 section */
  _sisram1 = LOADADDR(.sram1);
  .sram1 :
  {
    . = ALIGN(4);
    _ssram1 = .;
    *(.sram1)
    *(.sram1*)
    . = ALIGN(4);
    _esram1 = .;
  } > SRAM1 AT> ENVM
}
