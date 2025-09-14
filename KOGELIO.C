

//MEMORY IO STUFF
//unsigned char   z80ports_in[0xff];          /* I/O ports */
//unsigned char   z80ports_out[0xff];          /* I/O ports */

//extern "C" void printchar(unsigned char val);


//
//void map_speccy_keys()
//{
//  bit(&z80ports_in[0xbffe],0,testbit(z80ports_in[0x980],3));
//  bit(&z80ports_in[0xbffe],1,testbit(z80ports_in[0x780],2));
//  bit(&z80ports_in[0xbffe],2,testbit(z80ports_in[0x680],5));
//  bit(&z80ports_in[0xbffe],3,testbit(z80ports_in[0x580],5));
//  bit(&z80ports_in[0xbffe],4,testbit(z80ports_in[0x480],2));
//    
//  bit(&z80ports_in[0x7ffe],0,testbit(z80ports_in[0x480],3));
//  bit(&z80ports_in[0x7ffe],1,testbit(z80ports_in[0x280],6));//sym shift
//  bit(&z80ports_in[0x7ffe],2,testbit(z80ports_in[0x580],3));
//  bit(&z80ports_in[0x7ffe],3,testbit(z80ports_in[0x480],4));
//  bit(&z80ports_in[0x7ffe],4,testbit(z80ports_in[0x480],5));
//
//  bit(&z80ports_in[0xfefe],0,testbit(z80ports_in[0x080],7) & testbit(z80ports_in[0x980],0) & testbit(z80ports_in[0x980],5) & testbit(z80ports_in[0x980],2)
//       & testbit(z80ports_in[0x080],4) & testbit(z80ports_in[0x080],5));//SHIFT
//
//  bit(&z80ports_in[0xfefe],1,testbit(z80ports_in[0x280],3));
//  bit(&z80ports_in[0xfefe],2,testbit(z80ports_in[0x180],3));
//  bit(&z80ports_in[0xfefe],3,testbit(z80ports_in[0x180],5));
//  bit(&z80ports_in[0xfefe],4,testbit(z80ports_in[0x380],3));
//
//  bit(&z80ports_in[0xfdfe],0,testbit(z80ports_in[0x280],5));//A
//  bit(&z80ports_in[0xfdfe],1,testbit(z80ports_in[0x280],4));
//  bit(&z80ports_in[0xfdfe],2,testbit(z80ports_in[0x180],4));
//  bit(&z80ports_in[0xfdfe],3,testbit(z80ports_in[0x380],5));//F
//  bit(&z80ports_in[0xfdfe],4,testbit(z80ports_in[0x380],4));
//
//  bit(&z80ports_in[0xfbfe],0,testbit(z80ports_in[0x280],1));
//  bit(&z80ports_in[0xfbfe],1,testbit(z80ports_in[0x280],2));
//  bit(&z80ports_in[0xfbfe],2,testbit(z80ports_in[0x180],2));
//  bit(&z80ports_in[0xfbfe],3,testbit(z80ports_in[0x380],1));
//  bit(&z80ports_in[0xfbfe],4,testbit(z80ports_in[0x380],2));
//
//  bit(&z80ports_in[0xf7fe],0,testbit(z80ports_in[0x080],0));
//  bit(&z80ports_in[0xf7fe],1,testbit(z80ports_in[0x280],0));
//  bit(&z80ports_in[0xf7fe],2,testbit(z80ports_in[0x180],0));
//  bit(&z80ports_in[0xf7fe],3,testbit(z80ports_in[0x180],1));
//  bit(&z80ports_in[0xf7fe],4,testbit(z80ports_in[0x380],0) & testbit(z80ports_in[0x980],2));
//
//  bit(&z80ports_in[0xeffe],0,testbit(z80ports_in[0x780],0) & testbit(z80ports_in[0x980],0));// 0
//
//  bit(&z80ports_in[0xeffe],1,testbit(z80ports_in[0x680],0));
//  bit(&z80ports_in[0xeffe],2,testbit(z80ports_in[0x580],1) & testbit(z80ports_in[0x980],5));
//  bit(&z80ports_in[0xeffe],3,testbit(z80ports_in[0x580],0) & testbit(z80ports_in[0x080],4));
//  bit(&z80ports_in[0xeffe],4,testbit(z80ports_in[0x480],0) & testbit(z80ports_in[0x080],5));
//
//  bit(&z80ports_in[0xdffe],0,testbit(z80ports_in[0x780],1));
//  bit(&z80ports_in[0xdffe],1,testbit(z80ports_in[0x680],2));
//  bit(&z80ports_in[0xdffe],2,testbit(z80ports_in[0x680],1));
//  bit(&z80ports_in[0xdffe],3,testbit(z80ports_in[0x580],2));
//  bit(&z80ports_in[0xdffe],4,testbit(z80ports_in[0x480],1));
//
//  


unsigned char Z80_In(unsigned int fred)
{
//  if(fred == 0x7ffe)
//    return(0x01);
//  if(fred == 0xbffe)
//    return(0x10);
	return(0x00);
}

void Z80_Out(unsigned int port,unsigned char val)
{
			
	if(port == 0x01)
    printchar(val);
}

void Z80_Patch (Z80_Regs *Regs)   /* Called when ED FE occurs. Can be used */
                                   /* to emulate disk access etc.           */
{

}
           /* This is called after IPeriod T-States */
                                   /* have been executed. It should return  */
                                   /* Z80_IGNORE_INT, Z80_NMI_INT or a byte */
                                   /* identifying the device (most often    */
                                   /* 0xFF)  */



int Z80_Interrupt(void)
{  
   return(Z80_IGNORE_INT );
//   return(0xff);

/*
  static int ii=0,jj=0;
  
  if ((start_ss_nmi==1))// || (break_nmi==1)) //not corrrect EMU
  {
    start_ss_nmi=0;
    return(Z80_NMI_INT);
  } 
  else if ( start_im1_irq==1 || (break_nmi==1))//who knows, is the key to here or what !!?
  {
      start_im1_irq=0;
      return(0xff);//IM1 interrupt device  FF - rst 38
  }
  else
    return(Z80_IGNORE_INT );*/
}



void Z80_Reti (void)
{
}/* Called when RETI occurs               */

void Z80_Retn (void)
{
  
}/* Called when RETN occurs               */




/*
static void ei(void)
{

}
*/






