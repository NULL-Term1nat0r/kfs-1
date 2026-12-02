#include "kernel.h"

uint64_t set_gdt_entry(uint32_t base, uint32_t limit, uint8_t access_bytes, uint8_t flags){
        uint64_t descriptor;
        
        gdt_entry_t gdt_entry = {
                .limit_low_bits = limit,
                .base_low_bits = base,
                .access_bits = access_bytes,
                .flag_bits = flags,
                .limit_upper_bits = (limit >> 16),
                .base_upper_bits = (base >> 24)
        };
        return gdt_entry.raw;       
}

void init_gdt(uint64_t *gdt) {
    // 4KB Granularity + 32-Bit Protected Mode (0x0C) für alle Flat-Segmente
    gdt_flag_t flat_flags = {
        .granularity = 1,
        .size        = 1
    };

    // 0: Null Descriptor (Pflicht für die CPU)
    gdt[0] = set_gdt_entry(0, 0, 0, 0);

    // 1: Kernel Code Segment (Offset 0x08) -> Ring 0, Executable, Readable (Access: 0x9A)
    gdt[1] = set_gdt_entry(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 0,
        .descriptor = 1,
        .executable = 1,
        .rw         = 1
    }.raw, flat_flags.raw);

    // 2: Kernel Data Segment (Offset 0x10) -> Ring 0, Data, Writable (Access: 0x92)
    gdt[2] = set_gdt_entry(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 0,
        .descriptor = 1,
        .executable = 0,
        .rw         = 1
    }.raw, flat_flags.raw);

    // 3: User Code Segment (Offset 0x18) -> Ring 3, Executable, Readable (Access: 0xFA)
    gdt[3] = set_gdt_entry(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 3,
        .descriptor = 1,
        .executable = 1,
        .rw         = 1
    }.raw, flat_flags.raw);

    // 4: User Data Segment (Offset 0x20) -> Ring 3, Data, Writable (Access: 0xF2)
    gdt[4] = set_gdt_entry(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 3,
        .descriptor = 1,
        .executable = 0,
        .rw         = 1
    }.raw, flat_flags.raw);
}