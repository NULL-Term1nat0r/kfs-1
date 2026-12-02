useful sources:

- https://wiki.osdev.org/GDT_Tutorial
- https://wiki.osdev.org/Interrupts_Tutorial


cpu has only one main interrupt handler in classic x86 architecture. They use an 8259 PIC (Programmable Interrupt Controller). It can recieve signals from up to 16 hardware devices (IRQ 0 (Interrupt Request) - IRQ 15)

This way you make effective use of the CPU Hardware. The alternatives to interrupts would be using the entire core in order to track hardware device input.

In order to decode the interrupt signal we need a look up table  called the IDT (Interrupt Descriptor Table). It stores 256 entries in RAM.

This is the structure of a 32 bit IDT Table:

```c
typedef struct {

	uint16_t    kernel_cs;    // The GDT segment selector that the CPU will load into CS before calling the ISR (Interrupt Service Routine)
	uint8_t     reserved;     // Set to zero
	uint8_t     attributes;   // Type and attributes; see the IDT page
	uint16_t    isr_high;     // The higher 16 bits of the ISR's address
} __attribute__((packed)) idt_entry_t
```c

This how   you create a table:

```c
_attribute__((aligned(0x10))) 
static idt_entry_t idt[256]; // Create an array of IDT entries; aligned for performance
```c

You will also need a IDTR (Interrupt Decriptor Table Register) 32-bit structure:

```c
typedef struct {
	uint16_t	limit;
	uint32_t	base;
} __attribute__((packed)) idtr_t;

static idtr_t idtr;
```c

You will also need to define an exception handler. This is the handler function that will be called when you recieve a CPU exception:

```c
__attribute__((noreturn))
void exception_handler(void);
void exception_handler() {
    __asm__ volatile ("cli; hlt"); // Completely hangs the computer
}
```c

You will also need to define an assemlby file to define two macros:

```asm
%macro isr_err_stub 1
isr_stub_%+%1:
    call exception_handler
    iret 
%endmacro

%macro isr_no_err_stub 1
isr_stub_%+%1:
    call exception_handler
    iret
%endmacro

```asm

The reason we need an assembly function for this is due to the fact that a normal c-function would return with ret instruction. However when the CPU jumps to an interrupt it pushes extra hardware state onto the stack (EFLAGS, CS, EIP) and expects the handler to finish with the iret (Interrupt Return) - never ret. Using the isr_stub function enables you to call your normal c-function and the execute iret afterward

Now what does the assembly code in detail ?
This line defines a macro that takes 1 argument which we refere to by %1:
```c
%macro isr_err_stub 1
```c

Now we use the defined macros to create our 32 exception handlers:

```nasm 
extern exception_handler
isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub    8
isr_no_err_stub 9
isr_err_stub    10
isr_err_stub    11
isr_err_stub    12
isr_err_stub    13
isr_err_stub    14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub    17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_no_err_stub 21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_no_err_stub 29
isr_err_stub    30
isr_no_err_stub 31
```nasm

What does "isr" standfor ?

"isr" or "ISR" stands for Interrupt Service Routine meaning the signal that pauses the CPU

What does "stub" mean ?

Stub means a litle piece of something in English language like a cookie stub on the table. It is a little piece of assembly code that enables to call our c function which seals the real deal so to say.

Since there are 32 CPU exceptions (0 to 31), writing 32 neraly identical functions by hand would be tidious. Therefore we define a unique label name by gluing  %+ to the text isr_stub. SO whatever number you pass it resolves it as isr_stub_13 or isr_stub_14 for example.
Afterwards it calls the exception_handler c-function. After execution it calls  the iret instruction. This way EIP, CS and EFLAGS back off the stack so the CPU can resume to what was running before the interrupt.
%endmacro marks the end of the makro definition

Now what is EIP, CS and EFLAGS mean ?
Those registers track where the CPU is currently running code, what permission it has and what state the CPU is in. It is kinda like a bookmark for the CPU.

This way each time you press an interrupt the CPU knows how to jump back to the instruction that was running before.

What is EIP (Extended Instruction Pointer) register ?

This is the 32-bit register with the next CPU instruction to  be executed. Now if your CPU was at instruction 0x0010104A for exmaple and you press a key, the CPU pushes 0x0010104A onto to the stack before jumping to keyboard_handler. When iret executes the CPU jumps right back into EIP and continues.

What is CS (Code Segement) register ?

CS is a 16bit register that holds a selector pointing into your GDT (Global Descriptor Table). For your kernel this i 0x08

It defines the memory region where the code executes and tells the CPU your current privilege level (Ring 0 = full kernel hardware access, Ring 3 = restricted user programs).

If a restricted user program (Ring 3) gets interrupted the CPU switches CS to 0x08 (Ring 0 kernel mode) to run the interrupt hadnler safely and iret restores the old CS afterward so the user program return to restricted mode.

What is EFLAGS (Extended Flags Register) ?

EFLAGS is a 32 bit register made of 32 individiual 1-bit on/off switches (flags) that record the CPU current status and settings.

The key flags inside EFLAGS:

• IF (Interrupt Flag — Bit 9): The master on/off switch for hardware interrupts (toggled by cli = 0 and sti = 1).
• ZF (Zero Flag — Bit 6): Set to 1 if the last math/comparison instruction resulted in 0 (used by if statements like je / jne).
• CF (Carry Flag — Bit 0): Set to 1 if an addition overflowed or a subtraction borrowed.

Why does the CPU saves it on an interrupt ?

If your CPU just comapred two numbers (if(x == y))  and an interrupt occured before the jump instruction executed, your interrupt handler might overwrite ZF or CF. Saving EFLAGS ensures your if statement still gets the right answer after iret returns.

So what happens in total ?

- Key pressed (IRQ 1) -> CPU automatically pushes EFLAGS, then CS, then EIP onto the stack.

- Your keyboard_handler runs -> Reads port 0x60 and prints the character.

- iret executes -> CPU pops EIP. then CS. then EFLAGS back into its registers and resumes kmain as if nothing happenned. 

Finally we can define "stub-table" to prevent excessive code reuse and not related to actual function
Here we use masm macros for it:

```nasm
global isr_stub_table
isr_stub_table:
%assign i 0 
%rep    32 
    dd isr_stub_%+i ; use DQ instead if targeting 64-bit
%assign i i+1 
%endrep
```nasm 

What happens in this assembly snippet ?

1. global isr_stub_table 

It exports the name so your C file (idt.c) can see and access it using (extern void *isr_stub_table[];). Otherwise the nasm file keeps the label private inside the assembly file and the lnker file (linked.ld) wont let C touch them.

2. isr_stub_table: 

It places a bookmark at the very beginning of our list of addresses in memory. In C this bookmark acts ust like the name of an array (void *isr_stub_table[32]).

3. %assign i 0

This creates a compile time variable named i inside NASM and sets it to 0 (just like int i = 0;) in C, except it runs while NASM is building your .o file not when your kernel boots.

4. %rep    32 

This means repeat everything between %rep and %endrep 32 times (It is a compile-time for loop)

5. dd isr_stub_%+i 

%+ glues the current number i onto the end of isr_stub_(creating isr_stub_0, isr_stub_1, ..., isr_stub_31).
dd stands for double word and writes 32-bit-memory address of that function directly into the table



