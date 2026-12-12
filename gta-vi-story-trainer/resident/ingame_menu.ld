ENTRY(snipers_ingame_tick)
SECTIONS {
    . = 0x0;
    .text.entry : { *(.text.entry) }
    .text       : { *(.text .text.*) }
    .rodata     : ALIGN(16) { *(.rodata .rodata.*) }
    .data       : ALIGN(16) { *(.data .data.*) }
    .bss        : ALIGN(16) { *(.bss .bss.* COMMON) }
    /DISCARD/   : { *(.eh_frame*) *(.note*) *(.comment*) *(.rela*) *(.dynsym*) *(.dynstr*) *(.dynamic*) }
}
