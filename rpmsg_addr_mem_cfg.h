#ifndef _RP_ADDR_MEM_CFG_
#define _RP_ADDR_MEM_CFG_

// Shared memory region (OCRAM2)
#define RPMSG_SH_MEM_BASE   (0x202C0000)
#define RPMSG_SH_MEM_SIZE   (0x8000) // 32K (compromise for OCRAM2 space)

// Endpoint addresses
#define CORE0_EPT_ADDR        (40)
#define CORE1_EPT_ADDR        (30)

#endif
