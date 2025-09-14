
#ifndef __KOGELMEM_H__
#define __KOGELMEM_H__


unsigned Z80_RDMEM(dword A);
void Z80_WRMEM(dword A,byte V);


//extern byte lynx_rom[LYNX_MAXMEM];// lynx ROM copy - updated to allow for many roms
extern  byte bank0[]; //rom bank

//extern  byte disk_rom_enabled;


#endif
