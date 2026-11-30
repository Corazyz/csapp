#include "cpu/register.h"
#include "memory/instruction.h"
#include<stdio.h>
#include<stdint.h>
#include "cpu/mmu.h"
#include "disk/elf.h"
#include "memory/dram.h"

int main() 
{
    init_handler_table();

    // init
    reg.rax = 0x12340000;
    reg.rbx = 0x7fffffffdb88;
    reg.rcx = 0x555555557df8;
    reg.rdx = 0xabcd;
    reg.rsi = 0x7fffffffdb88;
    reg.rdi = 0x1;   
    reg.rbp = 0x7fffffffda60;
    reg.rsp = 0x7fffffffda40;

    reg.rip = (uint64_t)&(program[11]);

    write64bits_dram(va2pa(0x7fffffffda60), 0x7fffffffdb00);     // rbp
    write64bits_dram(va2pa(0x7fffffffda58), 0x7fffffffdb88);
    write64bits_dram(va2pa(0x7fffffffda50), 0xabcd);
    write64bits_dram(va2pa(0x7fffffffda48), 0x12340000);
    write64bits_dram(va2pa(0x7fffffffda40), 0x0);                // rsp

    printf("sizeof inst_t = %lu\n", sizeof(inst_t));
    print_register();
    // print_rbp_to_rsp();
    print_stack();
    // printf("%lx\n", read64bits_dram(va2pa(0x7fffffffda60)));
    // uint64_t pa = va2pa(0x7fffffffda60);
    // printf("pa = 0x%lx\n", *((uint64_t *)(&mm[pa])));
    
    // run inst
    
    for (int i = 0; i < 15; i++) {
        instruction_cycle();
        printf("loop %d \n\n", i);
        print_register();
        // print_rbp_to_rsp();
        print_stack();
    }
    // verify
    

    int match = 1;

    match = match && (reg.rax == 0x1234abcd);
    match = match && (reg.rbx == 0x7fffffffdb88);
    match = match && (reg.rcx == 0x555555557df8);
    match = match && (reg.rdx == 0x12340000);
    match = match && (reg.rsi == 0xabcd);
    match = match && (reg.rdi == 0x12340000);
    match = match && (reg.rbp == 0x7fffffffda60);
    match = match && (reg.rsp == 0x7fffffffda40);

    if (match == 1) {
        printf("Register match!\n");
    } else {
        printf("Register mismatch!\n");
    }

    match = match && (read64bits_dram(va2pa(0x7fffffffda60)) == 0x7fffffffdb00);
    match = match && (read64bits_dram(va2pa(0x7fffffffda58)) == 0x1234abcd);
    match = match && (read64bits_dram(va2pa(0x7fffffffda50)) == 0xabcd);
    match = match && (read64bits_dram(va2pa(0x7fffffffda48)) == 0x12340000);
    match = match && (read64bits_dram(va2pa(0x7fffffffda40)) == 0x0);

    if (match == 1) {
        printf("Memory match!\n");
    } else {
        printf("Memory mismatch!\n");
    }
    
    return 0;
}
