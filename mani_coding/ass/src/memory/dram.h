#ifndef dram_guard
#define dram_guard

#include<stdint.h>

#define MM_LEN 1000

extern uint8_t mm[MM_LEN]; // physical memory

uint64_t read64bits_dram(uint64_t paddr);

void write64bits_dram(uint64_t paddr, uint64_t value);

void print_register();
// void print_rbp_to_rsp();
void print_stack();
// virtual address = 0x0 -> 0xffffffffffffffff
// physical address = 0x0 -> 999
// mm[0x7fffffffdb88 % MM_LEN];

#endif