#include "stdio.h"
#include "stdint.h"

uint64_t sub(uint64_t a, uint64_t b) {
    return a - b;
}

uint64_t add(uint64_t a, uint64_t b) 
{
    uint64_t n = 0x01230000;
    uint64_t m = 0x0abc;
    uint64_t y = sub(n, m);
    return a + b;
}

int main() 
{
    uint64_t a = 0x12340000;
    uint64_t b = 0xabcd;
    uint64_t c = add(a, b);
    return 0;
}