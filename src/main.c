#include <stdint.h>
#include <stdio.h>

int32_t dhcpParse(uint8_t *pData, uint32_t size);

int main() {
    uint8_t sample[] = {1,4,255,255,255,0, 3,4,192,168,1,1, 255,0};
    if (dhcpParse(sample, sizeof(sample)) < 0) return 1;
    while (dhcpParse(NULL, 0) > 0) {}
    return 0;
}
