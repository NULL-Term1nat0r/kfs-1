#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

int ft_strlen(char *str){
        int i = 0;
        while(str[i] != '\0')
                i++;
        return i;
}

void ft_strlcpy(char *str, char *buf, int l){
        int i = 0;
        while(str[i] != '\0'){
                buf[l + i] = str[i];
                i++;
        }
}

char *str_join(char * str_1, char *str_2){
        int strlen = ft_strlen(str_1) + ft_strlen(str_2);
        char *new_str = malloc(strlen) + 1;
        int i = 0;
        ft_strlcpy(str_1, new_str, 0);
        ft_strlcpy(str_2, new_str, ft_strlen(str_1));
        new_str[strlen] = '\0';
        return new_str;
}

void print_binary_all(uint64_t value, int bits) {
    if (bits <= 0 || bits > 64) {
        printf("Invalid bit width\n");
        return;
    }

    char binary_str[65]; // Fixed max size for up to 64 bits + '\0'
    binary_str[bits] = '\0';

    for (int i = bits - 1; i >= 0; i--) {
        binary_str[i] = (value & 1ULL) ? '1' : '0';
        value >>= 1;
    }

    printf("binary_str: %s\n", binary_str);
}



void print_binary(uint64_t value, int base) {
    if (value == 0) {
        printf("binary_str: 0\n");
        return;
    }

    char binary_str[base + 1];
    binary_str[base] = '\0';
    int i = base - 1;

    while (value != 0) {
        binary_str[i] = (value % 2 == 0) ? '0' : '1';
        value /= 2;
        i--;
    }

    // i + 1 points to the first '1' that was written
    printf("binary_str: %s\n", &binary_str[i + 1]);
}

typedef union {
    struct {
        uint8_t accessed    : 1; // Bit 0
        uint8_t rw          : 1; // Bit 1
        uint8_t dc          : 1; // Bit 2
        uint8_t executable  : 1; // Bit 3
        uint8_t descriptor  : 1; // Bit 4 (S)
        uint8_t dpl         : 2; // Bit 5-6 (nimmt direkt Werte 0..3!)
        uint8_t present     : 1; // Bit 7
    } __attribute__((packed));
    uint8_t raw;
} gdt_access_t;

typedef union {
    struct {
        uint8_t reserved    : 1; // Bit 0
        uint8_t size        : 1; // Bit 1
        uint8_t long_mode   : 1; // Bit 2
        uint8_t granularity : 1; // Bit 3
        uint8_t unused      : 4;
    } __attribute__((packed));
    uint8_t raw;
} gdt_flag_t;

typedef union {
    struct {
        uint64_t limit_low_bits         : 16; // Bit 0
        uint64_t base_low_bits          : 24; // Bit 1
        uint64_t access_bits             : 8; // Bit 2
        uint64_t limit_upper_bits       : 4; // Bit 3
        uint64_t flag_bits              : 4; // Bit 4 (S)
        uint64_t base_upper_bits        : 8; // Bit 5-6 (nimmt direkt Werte 0..3!)
    } __attribute__((packed));
    uint64_t raw;
} gdt_entry_t;



gdt_access_t access = {
    .present = 1,
    .dpl = 3,        // Direkt Ring 3 ohne Shift!
    .descriptor = 1,
    .executable = 1,
    .rw = 1
};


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

uint64_t gdt[5];

void init_gdt(void) {
    // 4KB Granularity + 32-Bit Protected Mode (0x0C) für alle Flat-Segmente
    gdt_flag_t flat_flags = {
        .granularity = 1,
        .size        = 1
    };

    // 0: Null Descriptor (Pflicht für die CPU)
    gdt[0] = set_gdt_entry2(0, 0, 0, 0);

    // 1: Kernel Code Segment (Offset 0x08) -> Ring 0, Executable, Readable (Access: 0x9A)
    gdt[1] = set_gdt_entry2(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 0,
        .descriptor = 1,
        .executable = 1,
        .rw         = 1
    }.raw, flat_flags.raw);

    // 2: Kernel Data Segment (Offset 0x10) -> Ring 0, Data, Writable (Access: 0x92)
    gdt[2] = set_gdt_entry2(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 0,
        .descriptor = 1,
        .executable = 0,
        .rw         = 1
    }.raw, flat_flags.raw);

    // 3: User Code Segment (Offset 0x18) -> Ring 3, Executable, Readable (Access: 0xFA)
    gdt[3] = set_gdt_entry2(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 3,
        .descriptor = 1,
        .executable = 1,
        .rw         = 1
    }.raw, flat_flags.raw);

    // 4: User Data Segment (Offset 0x20) -> Ring 3, Data, Writable (Access: 0xF2)
    gdt[4] = set_gdt_entry2(0x00000000, 0xFFFFF, (gdt_access_t){
        .present    = 1,
        .dpl        = 3,
        .descriptor = 1,
        .executable = 0,
        .rw         = 1
    }.raw, flat_flags.raw);
}



int main(){




        gdt_access_t    access_bits =   {.rw = 1};
        gdt_flag_t      flag_bits =     {.size = 1};
        init_gdt();
        return  0;

}