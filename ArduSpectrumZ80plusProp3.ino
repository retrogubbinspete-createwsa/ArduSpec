// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// CPDT 2015
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80
// SPECTRUM PROP Z80

#define USE_FAST_BUSREQ yes
#define USE_FAST_VRAM yes
#define USE_FAST_SRAM yes

//#define ICACHE_FLASH_ATTR// __attribute__((section(".iram.text")))
// note a space follows this so its defined as nothing
//#define ICACHE_FLASH_ATTR   

// PE 4 5
#define z80_busack 2
#define z80_busreq 3

// PH 3 4
#define vramSync 6
#define vramClock 7

// PB 4 5 6
#define nRAMOE 0 //10
#define nRAMCE 1 //11
#define nRAMW 2 //11

//#define z80_clock 13
#define z80_reset 19

#define LINE_LENGTH 32
#define NOOF_SCANLINES 256


#include "new48spec.c"  // THE 48K ROM in C format

unsigned int current_scanaddr = 0;

void setup()
{   

        Serial.begin(115200);

        Serial.println("Initialising Hardware RAM/ROM");
        init_hardware();
        Serial.println("Z80 hold reset");

        Z80_HOLD_Reset(); 
        
        turn_on_ram_control();
  
        Serial.println("RAMTEST 1");
        while(ramtest() == false)
        {
            Serial.println("rerunning");
        }
        
        Serial.println("SCREeN Test");
        screen_test();
        
        Serial.println("Copying Spec ROM");
        if(copy_specrom() == true)
        {
          Serial.println("ROM COPYING ERROR  ROM COPYING ERROR  ROM COPYING ERROR");
        }
        else
          Serial.println("ROM Copy SUCCESS!");

        
        Serial.println("Verifying Spec ROM");
        if(verify_specrom() == true)
        {
          Serial.println("ROM Verify ERROR  ROM Verify ERROR  ROM Verify ERROR");
        }
        else
          Serial.println("ROM Verify SUCCESS!!");       


   Serial.println("SCREeN Test");
        screen_test();
      


      Serial.println("Verifying Spec ROM2");
        if(verify_specrom() == true)
        {
          Serial.println("ROM Verify ERROR  ROM Verify ERROR  ROM Verify ERROR");
        }
        else
          Serial.println("ROM Verify SUCCESS!!");       

        Serial.println("Release RAM control");
        release_ram_control();

        Serial.println("Releasing bus");
        release_bus();

        Serial.println("RESETTING Z80");
      	Z80_Reset(); 

        delay(500);
}


unsigned int scanline = 0;
unsigned int fred = 0;


void loop() 
{
  static unsigned long z80_last_cycles = 0;
  char lbl1[120];
 
  while (1) 
  {	
      //  delay(1);
for(int gy = 0; gy < 400; gy++)
//for(int gy = 0; gy < 1500; gy++)
{
  
}
        ask_for_bus();
        while(is_busacked() == false)
        {
            
        }

        turn_on_ram_control();
      
        do_vram_line();
       
        release_ram_control();
       
        release_bus();
  }
}



void init_hardware()
{
 
  DDRF = 0xff;  // addr 0 - 7
  DDRK = 0xff;  // addr 8 - 15
  DDRA = 0x00;  // data

  DDRB = 0x70;  // SRAM control
  PORTB = 0x50;
  
#ifdef USE_FAST_BUSREQ
  DDRE = 0x22;  // busreq d1 and busack d0 (note 0000 0010)
  PORTE = 0x20; 
#else   
  pinMode(z80_busreq, OUTPUT);  
  pinMode(z80_busack, INPUT);  
  digitalWrite(z80_busreq,HIGH);
#endif

#ifdef USE_FAST_VRAM
  DDRH = 0x30; 
  PORTH = 0x30; 
#else   
  pinMode(vramClock, OUTPUT);  
  pinMode(vramSync, OUTPUT);  
#endif

pinMode(z80_reset, OUTPUT);  
digitalWrite(z80_reset,HIGH);
 
//  pinMode(z80_clock, OUTPUT);  
 

}

#define ROM_LENGTH 16384

bool copy_specrom()
{
        char lbl[80];
        bool erro = false;
        unsigned char theRead;
        
       for(unsigned int f = 0 ; f < ROM_LENGTH; f++)
       {
           //address_vram(f);
           //PORTA = specrom[f];
            //sprintf(lbl,"writing %02X at %04X",pgm_read_byte(specrom2+f),f);
            //Serial.println(lbl);
            write_ram(f,pgm_read_byte(specrom2+f));
            theRead = read_ram(f);
            if(theRead != pgm_read_byte(specrom2+f))
            {
               erro = true;
               sprintf(lbl,"ROM Copy ERROR - found %02X at %04X",theRead,f);
               Serial.println(lbl);
            }
       }
       return erro;
}


bool verify_specrom()
{
        char lbl[80];
        bool erro = false;
        unsigned char theRead;
        
   for(unsigned int f = 0 ; f < ROM_LENGTH; f++)
   {
       //address_vram(f);
       //PORTA = specrom[f];
        //sprintf(lbl,"writing %02X at %04X",pgm_read_byte(specrom2+f),f);
        //Serial.println(lbl);
        theRead = read_ram(f);
        if(theRead != pgm_read_byte(specrom2+f))
        {
           erro = true;
           sprintf(lbl,"ROM VERIFY ERROR - found %02X at %04X",theRead,f);
           Serial.println(lbl);
        }
   }
   return erro;
}



void screen_test()
{
  for(unsigned int f = 0 ; f < 6912; f++)
   {
       //address_vram(f);
       //PORTA = specrom[f];
       // sprintf(lbl,"writing %02X at %04X",pgm_read_byte(specrom+f),f);
       // Serial.println(lbl);
       // write_ram(0x4000+f,f);
       write_ram(0x4000+f,f);
   }
 
}


void turn_on_ram_control()
{
    DDRF = 0xff;  // addr 0 - 7
    DDRK = 0xff;  // addr 8 - 15 
  
    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
 
  
  DDRB = 0x70;//(1<<nRAMW & 1 << nRAMOE & 1<<nRAMCE)<<4;//0x70;  //turn on ram ce/oe/rw lines
 //   DDRB = ( (1<<nRAMW) | (1 << nRAMOE) | (<<nRAMCE) ) << 4;
 //   set_sram_direction_oe_ce_rw(1,1,1);
 
    // nRAMOE 10 nRAMRW 11  nRAMCE 12
//#ifdef USE_FAST_SRAM
    // Set RAM READ here to avoid having to do it in the ram address func
 //   set_sram_oe_ce_rw(0,0,1);
    // pins 10 - 12 control ram ce oe rw lines (note ce was not used in proto, always ram is selected when in busreq mode)

}

void release_ram_control()
{
  
    DDRF = 0x00;  // addr 0 - 7
    DDRK = 0x00;  // addr 8 - 15

    DDRB = 0x00;  //turn off ram ce/oe/rw lines

}


void ask_for_bus()
{
#ifdef USE_FAST_BUSREQ
      PORTE = 0x00;
#else   
      digitalWrite(z80_busreq,LOW);
#endif
}

void release_bus()
{
#ifdef USE_FAST_BUSREQ
      PORTE = 0x20;
#else   
      digitalWrite(z80_busreq,HIGH);
#endif
}

bool is_busacked()
{
#ifdef USE_FAST_BUSREQ
    if(PORTE & 0x10 == 0x10)
#else   
    if(digitalRead(z80_busack) == HIGH)
#endif
     return false;

  return true;
}



void Z80_Reset()
{
    digitalWrite(z80_reset,LOW);
    delay(200);
    digitalWrite(z80_reset,HIGH);
}


void Z80_HOLD_Reset()
{
    digitalWrite(z80_reset,LOW);
}




void newFrame()
{
#ifdef USE_FAST_VRAM
  //  for(int y = 0; y <10;y++)
      PORTH = 0x10; 
  //  for(int y = 0; y <80;y++)
    PORTH = 0x30; 
#else   
    digitalWrite(vramSync,LOW);
    digitalWrite(vramSync,LOW);
    digitalWrite(vramSync,HIGH);
    digitalWrite(vramSync,HIGH);
#endif

}


void address_vram(unsigned int addr)
{
    PORTK = addr >> 8;
    PORTF = addr & 0xff;


}


void do_vram_line()
{
   for(int f = 0 ; f < LINE_LENGTH; f++)
   {
       address_vram(0x4000 + current_scanaddr);
#ifdef USE_FAST_VRAM
   // for(int y = 0; y < 10;y++)
     PORTH = 0x20; 
     PORTH = 0x20; // pins 7 & 8 control vsync and vclk to propeller
    PORTH = 0x20; 
    PORTH = 0x20; 
    PORTH = 0x20; 
     PORTH = 0x30; 
#else   
        digitalWrite(vramClock,LOW);
        digitalWrite(vramClock,HIGH);
#endif
  
        current_scanaddr++;
        if(current_scanaddr > 6911)      
        {
          newFrame();
          current_scanaddr = 0;
        }
   }
}





unsigned char read_ram(unsigned int addr)
{
    PORTK = addr >> 8;
    PORTF = addr & 0xff;
    DDRA = 0x00;

//     set_sram_ctrl_oe_ce_rw(0,0,1);
    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
//    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
//    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino)
//    PORTB = 0x40;   // RAM READ  (but data goes out to the propeller not back to the arduino
    unsigned char retv = PINA;
    PORTB = 0x70;   // RAM READ  (but data goes out to the propeller not back to the arduino)
    return(retv);
}

void write_ram(unsigned int addr, unsigned char data)
{
    PORTK = addr >> 8;
    PORTF = addr & 0xff;
  
  DDRA = 0xff;
  PORTA = data;


    PORTB = 0x10;
  PORTB = 0x70;
 
  DDRA = 0x00;
  
}


bool ramtest() 
{
  char lbl[100];
  unsigned char g;
  bool error = false;
  unsigned int error_addr = 0;

  // test write/read of RAM
  g = 0;
  Serial.println("RAM TEst");
  for(unsigned int f = 0; f < 0xffff;f++)
  {
    if(f % 1024 == 0)Serial.print(".");
    write_ram(f, g);
    unsigned char rr = read_ram(f);
    if(rr !=  g)
    {
        sprintf(lbl,"Error at %04X wrote %02X but read %02X",f, g , rr);
        Serial.print(lbl);
        error_addr = f;
        error = true;        
    }
    g++;
  }     
  if(error == false)
  {
        Serial.println("RAM Test PASSED");
  }
  else
  {
        Serial.println("RAM Test failed at ");
        sprintf(lbl,"%4X ",error_addr);
        Serial.print(lbl);
        
  }
       Serial.println(" ");
       Serial.println("---------------------------------------------");
       Serial.println(" ");

/*


  // test read of ROM
  for(int f = 0; f < 16384;f++)
  {
     sprintf(lbl,"%2X ",read_rom(f));
     Serial.print(lbl);
     if(f % 16 == 0)
     {
       Serial.println(" ");
       sprintf(lbl,"%4X ",f);
       Serial.print(lbl);
     }
  }

*/
  return !error;
}






/*
 * 
 * 
void set_sram_oe_ce_rw(unsigned char oe,unsigned char ce,unsigned char rw)
{
   char lbl[40];
 //   sprintf(lbl,"writing %02X", ((rw<<nRAMW) | (oe << nRAMOE) | (ce<<nRAMCE))<<4);
 // Serial.println(lbl);
  PORTB = ((rw<<nRAMW) | (oe << nRAMOE) | (ce<<nRAMCE))<<4;
}

void set_sram_direction_oe_ce_rw(unsigned char oe,unsigned char ce,unsigned char rw)
{
   char lbl[40];
  //  sprintf(lbl,"direction %02X", ((rw<<nRAMW) | (oe << nRAMOE) | (ce<<nRAMCE))<<4);
 // Serial.println(lbl);
  PORTB = ((rw<<nRAMW) | (oe << nRAMOE) | (ce<<nRAMCE))<<4;
}
//void set_sram_ctrl(unsigned char oe,unsigned char ce,unsigned char rw)
//{
//  DDRB = (rw<<nRAMW) | (oe << nRAMOE) | (ce<<nRAMCE))<<4
//}


//void clock_z80(unsigned int clocks)
//{
//  for(int f = 0; f < clocks; f++)
//  {
//    digitalWrite(z80_clock,LOW);
//   // delay(10);
//    digitalWrite(z80_clock,HIGH);
//   // delay(10);
//  }
//}


 */

