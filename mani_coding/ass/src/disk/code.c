#include <stdlib.h>
#include "memory/instruction.h"
#include "cpu/register.h"

inst_t program[INST_LEN] = {
    // ========== add 函数 0x5fa ==========
    // push %rbp
    {
        push_reg,
        {REG, 0, 0, (uint64_t *)&reg.rbp, NULL},
        {EMPTY, 0, 0, NULL, NULL},
        "push \%rbp"
    },
    // mov %rsp,%rbp
    {
        mov_reg_reg,
        {REG, 0, 0, (uint64_t *)&reg.rsp, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rbp, NULL},
        "mov \%rsp,\%rbp"
    },
    // mov %rdi,-0x8(%rbp)
    {
        mov_reg_mem,
        {REG, 0, 0, (uint64_t *)&reg.rdi, NULL},
        {MM_IMM_REG, -0x8, 0, (uint64_t *)&reg.rbp, NULL},
        "mov \%rdi,-0x08(\%rbp)"
    },
    // mov %rsi,-0x10(%rbp)
    {
        mov_reg_mem,
        {REG, 0, 0, (uint64_t *)&reg.rsi, NULL},
        {MM_IMM_REG, -0x10, 0, (uint64_t *)&reg.rbp, NULL},
        "mov \%rsi,-0x10(\%rbp)"
    },
    // mov -0x8(%rbp),%rdx
    {
        mov_mem_reg,
        {MM_IMM_REG, -0x8, 0, (uint64_t *)&reg.rbp, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rdx, NULL},
        "mov -0x8(\%rbp),\%rdx"
    },
    // mov -0x10(%rbp),%rax
    {
        mov_mem_reg,
        {MM_IMM_REG, -0x10, 0, (uint64_t *)&reg.rbp, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
        "mov -0x10(\%rbp),\%rax"
    },
    // add %rdx,%rax
    {
        add_reg_reg,
        {REG, 0, 0, (uint64_t *)&reg.rdx, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
        "add \%rdx,\%rax"
    },
    // mov %rax,-0x8(%rbp)
    {
        mov_reg_mem,
        {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
        {MM_IMM_REG, -0x8, 0, (uint64_t *)&reg.rbp, NULL},
        "mov \%rax,-0x8(\%rbp)"
    },
    // mov -0x8(%rbp),%rax
    {
        mov_mem_reg,
        {MM_IMM_REG, -0x8, 0, (uint64_t *)&reg.rbp, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
        "mov -0x8(\%rbp),\%rax"
    },
    // pop %rbp
    {
        pop_reg,
        {REG, 0, 0, (uint64_t *)&reg.rbp, NULL},
        {EMPTY, 0, 0, NULL, NULL},
        "pop \%rbp"
    },
    // retq
    {
        ret,
        {EMPTY, 0, 0, NULL, NULL},
        {EMPTY, 0, 0, NULL, NULL},
        "retq"
    },

    // ========== 调用桩代码 0x63b ==========
    // mov %rdx,%rsi
    {
        mov_reg_reg,
        {REG, 0, 0, (uint64_t *)&reg.rdx, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rsi, NULL},
        "mov \%rdx,\%rsi"
    },
    // mov %rax,%rdi
    {
        mov_reg_reg,
        {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
        {REG, 0, 0, (uint64_t *)&reg.rdi, NULL},
        "mov \%rax,\%rdi"
    },
    // callq 5fa <add>
    {
        call,
        {IMM, (uint64_t)&(program[0]), 0, NULL, NULL},
        {EMPTY, 0, 0, NULL, NULL},
        "callq 5fa <add>"
    },
    // mov %rax,-0x8(%rbp)
    {
        mov_reg_mem,
        {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
        {MM_IMM_REG, -0x8, 0, (uint64_t *)&reg.rbp, NULL},
        "mov \%rax,-0x8(\%rbp)"
    }
};
// inst_t program[INST_LEN] = {
//     {
//         mov,
//         {REG, 0, 0, (uint64_t *)&reg.rax, NULL},
//         {REG, 0, 0, (uint64_t *)&reg.rbx, NULL},
//         "mov rax rbx"
//     },
// };