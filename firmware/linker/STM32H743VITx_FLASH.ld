/*
 * Linker script for STM32H743VIT6 (WeAct MiniSTM32H7xx core board)
 *
 *   FLASH : 2048 KiB @ 0x08000000 (bank 1, 128 KiB sectors, start-up protected)
 *   DTCM  :  128 KiB @ 0x20000000 (fast, not accessible by DMA)
 *   AXI SRAM (D1): 512 KiB @ 0x24000000 (DMA capable, cached)
 *   SRAM1-3 (D2):  288 KiB @ 0x30000000 (DMA capable)
 *   SRAM4 (D3):     64 KiB @ 0x38000000 (DMA capable)
 *
 * All regular data lives in the non-cached AXI SRAM, so that buffers shared
 * with DMA (SPI) never need cache maintenance. The stack lives in DTCM.
 */

ENTRY(Reset_Handler)

MEMORY
{
  FLASH   (rx)  : ORIGIN = 0x08000000, LENGTH = 2048K
  DTCMRAM (xrw) : ORIGIN = 0x20000000, LENGTH = 128K
  RAM     (xrw) : ORIGIN = 0x24000000, LENGTH = 512K   /* AXI SRAM, not cached */
  SRAM4   (xrw) : ORIGIN = 0x38000000, LENGTH = 64K
}

_stack_size = 0x4000;      /* 16 KiB stack in DTCM */

SECTIONS
{
  /* ---- vector table, must be the first thing in flash ---------------- */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } >FLASH

  /* ---- code and read only data --------------------------------------- */
  .text :
  {
    . = ALIGN(4);
    *(.text)
    *(.text*)
    *(.glue_7)
    *(.glue_7t)
    *(.eh_frame)

    KEEP(*(.init))
    KEEP(*(.fini))

    . = ALIGN(4);
    __init_array_start = .;
    KEEP(*(.init_array*))
    KEEP(*(SORT(.init_array.*)))
    __init_array_end = .;

    . = ALIGN(4);
    __fini_array_start = .;
    KEEP(*(.fini_array*))
    __fini_array_end = .;

    . = ALIGN(4);
    *(.rodata)
    *(.rodata*)

    . = ALIGN(4);
  } >FLASH

  .ARM.extab : { *(.ARM.extab* .gnu.linkonce.armextab.*) } >FLASH
  .ARM : {
    __exidx_start = .;
    *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    __exidx_end = .;
  } >FLASH

  /* ---- initialized data (copied from flash by the startup code) ------ */
  _sidata = LOADADDR(.data);
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } >RAM AT> FLASH

  /* ---- zero initialized data ----------------------------------------- */
  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
    __bss_end__ = _ebss;
  } >RAM

  /* ---- main stack at the end of DTCM (grows down) --------------------- */
  .stack (NOLOAD) :
  {
    . = ALIGN(8);
    . = . + _stack_size;
    . = ALIGN(8);
    _estack = .;
  } >DTCMRAM

  /* ---- sanity checks / symbols --------------------------------------- */
  ._flash_end (NOLOAD) :
  {
    . = ALIGN(4);
    __flash_used_end = .;
  } >FLASH

  _end = ORIGIN(RAM) + LENGTH(RAM);

  /* heap used by newlib if the project is ever built against a full libc */
  PROVIDE(g_heap_start = _ebss);
  PROVIDE(g_heap_end   = _end);

ASSERT(_ebss <= _end, "RAM overflow")
ASSERT(__flash_used_end <= ORIGIN(FLASH) + LENGTH(FLASH), "FLASH overflow")
}
