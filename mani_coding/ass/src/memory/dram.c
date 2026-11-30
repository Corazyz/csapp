#include<memory/dram.h>
#include<cpu/register.h>
#include<cpu/mmu.h>
#include<stdio.h>
#define SRAM_CACHE_SETTING 0

// flightting
uint8_t mm[MM_LEN];
uint64_t read64bits_dram(uint64_t paddr) 
{
    if (SRAM_CACHE_SETTING == 1) 
    {
        return 0x0;
    }
    // SRAM cache
    uint64_t value = 0x0;
    value += (((uint64_t)(mm[paddr + 0])) << 0);
    value += (((uint64_t)(mm[paddr + 1])) << 8);
    value += (((uint64_t)(mm[paddr + 2])) << 16);
    value += (((uint64_t)(mm[paddr + 3])) << 24);
    value += (((uint64_t)(mm[paddr + 4])) << 32);
    value += (((uint64_t)(mm[paddr + 5])) << 40);
    value += (((uint64_t)(mm[paddr + 6])) << 48);
    value += (((uint64_t)(mm[paddr + 7])) << 56);
    return value;
}

void write64bits_dram(uint64_t paddr, uint64_t value) 
{
    if (SRAM_CACHE_SETTING == 1) 
    {
        return;
    }
    mm[paddr + 0] = (value >> 0) & 0xff;
    mm[paddr + 1] = (value >> 8) & 0xff;
    mm[paddr + 2] = (value >> 16) & 0xff;
    mm[paddr + 3] = (value >> 24) & 0xff;
    mm[paddr + 4] = (value >> 32) & 0xff;
    mm[paddr + 5] = (value >> 40) & 0xff;
    mm[paddr + 6] = (value >> 48) & 0xff;
    mm[paddr + 7] = (value >> 56) & 0xff;
}


void print_register() 
{
    printf("rax = 0x%lx\n", reg.rax);
    printf("rbx = 0x%lx\n", reg.rbx);
    printf("rcx = 0x%lx\n", reg.rcx);
    printf("rdx = 0x%lx\n", reg.rdx);
    printf("rsi = 0x%lx\n", reg.rsi);
    printf("rdi = 0x%lx\n", reg.rdi);
    printf("rbp = 0x%lx\n", reg.rbp);
    printf("rsp = 0x%lx\n", reg.rsp);
    printf("rip = 0x%lx\n", reg.rip);
}

// void print_rbp_to_rsp() 
// {
//     uint64_t rbp = reg.rbp;
//     uint64_t rsp = reg.rsp;
//     printf("rbp = 0x%lx\n", rbp);
//     printf("rsp = 0x%lx\n", rsp);
//     for (uint64_t addr = rbp; addr >= rsp; addr -= 8) 
//     {
//         uint64_t value = read64bits_dram(va2pa(addr));
//         printf("0x%lx: 0x%lx\n", addr, value);
//     }
// }

void print_stack()
{
    // int n = 10;
    int n = 6;

    uint64_t *high = (uint64_t *)&mm[va2pa(reg.rsp)];
    high = &high[n];

    uint64_t rsp_start = reg.rsp + n * 8;

    // for (int i = 0; i < 2 * n; ++ i)
    for (int i = 0; i < n+4; ++ i)
    {
        uint64_t *ptr = (uint64_t *)(high - i);
        printf("0x%016lx : %16lx", rsp_start, (uint64_t)*ptr);

        if (i == n)
        {
            printf(" <== rsp");
        }

        rsp_start = rsp_start - 8;
        printf("\n");
    }
}
