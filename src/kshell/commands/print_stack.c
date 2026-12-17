#include "./kshell_commands.h"


// 0x00105fe0:  00 00 00 00  10 00 00 00  80 08 00 00  27 00 00 00  | ............'...
void print_kernel_stack(void){
        uintptr_t *esp = get_esp_address();
        uintptr_t *stack_top = get_esp_stack_top();

        uint32_t nb_entries = ((uint32_t)stack_top - (uint32_t)esp) / 4;
        printk("printing kernel stack💣\n");
        printk("address stack_top: 0x%x\n", stack_top);
        for(int i = 0; i < nb_entries; i++){
                printk("0x%x:   ", esp + i);
                printk("0x%x   ", esp[i]);
                print_uint32_binary(esp[i]);
        }
}