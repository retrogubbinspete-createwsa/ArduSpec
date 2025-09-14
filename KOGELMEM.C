

byte Z80_RDMEM(dword A)
{
//	return(bank0[A]);
  return(read_mem(A));
}

void Z80_WRMEM(dword A,byte V)
{
//	bank0[A]=V;
  write_mem(A,V);
	return;
}





