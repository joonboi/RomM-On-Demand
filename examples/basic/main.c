#include <stdio.h>
#include <romm/romm.h>

int main(void)
{
    printf("RomM On-Demand %s\n", romm_version_string());
    printf("ABI version: %u\n", (unsigned)romm_abi_version());

    return romm_abi_version() == ROMM_ABI_VERSION ? 0 : 1;
}
