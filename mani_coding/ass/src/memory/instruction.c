#include "memory/instruction.h"
#include "cpu/mmu.h"
#include "cpu/register.h"
#include "memory/dram.h"
#include "stdio.h"
// uint8_t mm[MM_LEN];

// inst_t program[INST_LEN];
handler_t handler_table[NUM_INSTRTYPE];
reg_t reg;
static uint64_t decode_od(od_t od)
{
    if (od.type == IMM) 
    {
        return *((uint64_t *)(&od.imm));
    }
    else if (od.type == REG) 
    {
        return (uint64_t)od.reg1;
    }
    else 
    {
        // mm
        uint64_t vaddr = 0;
        if (od.type == MM_IMM)
        {
            vaddr = od.imm;
        }
        else if (od.type == MM_REG)
        {
            vaddr = *(od.reg1);
        }
        else if (od.type == MM_IMM_REG)
        {
            vaddr = od.imm + *(od.reg1);
        }
        else if (od.type == MM_REG1_REG2)
        {
            vaddr = *(od.reg1) + *(od.reg2);
        }
        else if (od.type == MM_IMM_REG1_REG2)
        {
            vaddr = od.imm + *(od.reg1) + *(od.reg2);
        }
        else if (od.type == MM_REG2_S)
        {
            vaddr = (*(od.reg2)) * od.scal;
        }
        else if (od.type == MM_IMM_REG2_S)
        {
            vaddr = od.imm + (*(od.reg2)) * od.scal;
        }
        else if (od.type == MM_REG1_REG2_S)
        {
            vaddr = *(od.reg1) + (*(od.reg2)) * od.scal;
        }
        else if (od.type == MM_IMM_REG1_REG2_S)
        {
            vaddr = od.imm + *(od.reg1) + (*(od.reg2)) * od.scal;
        }
        // return va2pa(vaddr);
        return vaddr;
    }
}

void instruction_cycle()
{
    inst_t *instr = (inst_t *)reg.rip;
    // inst_t instr = program[reg.rip];
    // imm: imm
    // reg: value
    // mm: paddr
    uint64_t src = decode_od(instr->src);
    uint64_t dst = decode_od(instr->dst);   

    // instr->op
    handler_t handler = handler_table[instr->op];
    handler(src, dst);

    printf("    %s\n", instr->code);
}

void init_handler_table() 
{
    handler_table[mov_reg_reg] = mov_reg_reg_handler;
    handler_table[add_reg_reg] = add_reg_reg_handler;
    handler_table[call] = call_handler;
    handler_table[push_reg] = push_reg_handler;
    handler_table[pop_reg] = pop_reg_handler;
    handler_table[mov_reg_mem] = mov_reg_mem_handler;
    handler_table[mov_mem_reg] = mov_mem_reg_handler;
    handler_table[ret] = ret_handler;
}

void mov_mem_reg_handler(uint64_t src, uint64_t dst)
{
    // src: mem virtual addr
    // dst: reg
    *(uint64_t *)dst = read64bits_dram(va2pa(src));
    reg.rip = reg.rip + sizeof(inst_t); 
}

void mov_reg_mem_handler(uint64_t src, uint64_t dst)
{
    // src: reg
    // dst: mem
    write64bits_dram(
        va2pa(dst), *(uint64_t *)src
    );
    reg.rip = reg.rip + sizeof(inst_t); 
}

void mov_reg_reg_handler(uint64_t src, uint64_t dst)
{
    // src: reg
    // dst: reg
    *(uint64_t *)dst = *(uint64_t *)src;
    reg.rip = reg.rip + sizeof(inst_t); 
}

void push_reg_handler(uint64_t src, uint64_t dst)
{   
    // src: reg
    // dst: empty
    reg.rsp = reg.rsp - 8;
    write64bits_dram(
        va2pa(reg.rsp),
        *(uint64_t *)src
    );
    reg.rip = reg.rip + sizeof(inst_t);
}

void pop_reg_handler(uint64_t src, uint64_t dst)
{   
    // src: rbp: reg
    *(uint64_t *)src = read64bits_dram(va2pa(reg.rsp));
    // reg.rbp = read64bits_dram(va2pa(reg.rsp));
    reg.rsp = reg.rsp + 8;
    reg.rip = reg.rip + sizeof(inst_t);
}

void ret_handler(uint64_t src, uint64_t dst)
{
    uint64_t ret_addr = read64bits_dram(va2pa(reg.rsp));
    reg.rip = ret_addr;
    reg.rsp = reg.rsp + 8;
}

void call_handler(uint64_t src, uint64_t dst)
{
    reg.rsp = reg.rsp - 8;
    // write return address to stack
    write64bits_dram(va2pa(reg.rsp), reg.rip + sizeof(inst_t));
    printf("sizeof(inst_t) = %ld\n", sizeof(inst_t));
    reg.rip = src;
    // *(uint64_t *)dst = *(uint64_t *)src;
    // reg.rip = reg.rip + sizeof(inst_t); 
}


void add_reg_reg_handler(uint64_t src, uint64_t dst)
{
    // add_reg_reg_handler(src = &rax, dst = &rbx)
    /*
    rax pmm[0x1234] = 0x12340000
    rbx pmm[0x1235] = 0xabcd

    src: 0x1234
    dst: 0xabcd

    *(uint64_t *)src = 0x12340000
    *(uint64_t *)dst = 0xabcd

    0x12340000 + 0xabcd = 0x1234abcd
    pmm[0x1235] = 0x1234abcd

    */
    *(uint64_t *)dst = *(uint64_t *)dst + *(uint64_t *)src;
    reg.rip = reg.rip + sizeof(inst_t); 
}