#include "max7219.h"

max7219::max7219(uint8_t pin_data, uint8_t pin_clk, uint8_t pin_cs)
    : data(pin_data), clk(pin_clk), cs(pin_cs)
{

}

void max7219::begin(){
    pinMode(data,OUTPUT);
    pinMode(cs,OUTPUT);
    pinMode(clk,OUTPUT);
    init_MAX7219();
    

}



void max7219::ssrOut (unsigned char val)
{
 
  for (uint8_t j = 1; j <= 8; j++) { 
    // shift out MSB first
    unsigned char temp = val & 0x80;  // MSB out first
    if (temp == 0x80){
      digitalWrite (data, 1);  // DATA DATA
    } else { 
      digitalWrite (data, 0);
    }
    digitalWrite (clk, 1);
    delayMicroseconds (10);
    digitalWrite (clk, 0);
    val = val << 1;   // shift one place left
  }    
}
void max7219::pulseCS (){
  digitalWrite (cs, 1);
  delayMicroseconds (10);
  digitalWrite (cs, 0);

}

void max7219::init_MAX7219(){
  digitalWrite (cs, 0);  // CS NOT

  // set decode mode
  ssrOut (0x09);    // address
  ssrOut(0x00); // no decode
  //ssrOut (0xFF);    // 4-bit BCD decode eight digits
  pulseCS ();

  // set intensity
  ssrOut (0x0A);    // address
  ssrOut (0x0A);    // 5/32s
  pulseCS ();

  // set scan limit 0-7
  ssrOut (0x0B);    // address
  ssrOut(0x07); // 8 digits
  //ssrOut (0x04);    // 4 digits
  pulseCS ();

  // clear MAX7219
  for (int i = 1; i <= 8; i++)
  {
    ssrOut (i);
    ssrOut (0x00);
    pulseCS ();
  }

  // set for normal operation
  ssrOut (0x0C);    // address
  // ssrOut(0x00); // Off
  ssrOut (0x01);    // On
  pulseCS ();

}

void max7219::set_brightness(uint16_t brightness){
    //hodnota 0 - 1023
    uint16_t tmp_br;
    if (brightness > 1023){brightness=1023;}
    tmp_br=map(brightness,1023,0,1,15);
    ssrOut(0x0A); //adress brightness register
    ssrOut(tmp_br);
    pulseCS();
}

void max7219::writeMAX7219 (uint8_t address, uint8_t hodnota){
  if ((address < 1) || (address > 8))
    return;
  ssrOut (address);   // valid numbers 1-8
  ssrOut (hodnota);
  pulseCS ();
}


uint8_t max7219::bcdconv(uint8_t cislice) {
  uint8_t negativ = 0;
  if (cislice >= 128) {
    negativ = 1;
    cislice = cislice - 128;
  }
  switch (cislice) {
    case 0:
      cislice = B01111110;
      break;
    case 1:
      cislice = B00110000;
      break;
    case 2:
      cislice = B01101101;
      break;
    case 3:
      cislice = B01111001;
      break;
    case 4:
      cislice = B00110011;
      break;
    case 5:
      cislice = B01011011;
      break;
    case 6:
      cislice = B01011111;
      break;
    case 7:
      cislice = B01110000;
      break;
    case 8:
      cislice = B01111111;
      break;
    case 9:
      cislice = B01111011;
      break;
    case 10:
      cislice = B00000001;
      break;
    case 11:
      cislice = B00010000;
      break;
    case 12:
      cislice = B00011101;
      break;
    case 15:
      cislice = B00000000;
      break;
    default:
      cislice = B00000000;
      break;
  }
  if (negativ == 1) {
    cislice = cislice + 128;
  }
  return cislice;
}

void max7219::zobraz(int hodnota, uint8_t pozice, uint8_t posun){
  unsigned int tisice, stovky, desitky, jednotky, nula;
  unsigned int zapor = 0;
  if (hodnota < 0) {
    hodnota = abs(hodnota);
    zapor = 1;
  }
  nula = 0;
  tisice = hodnota / 1000;
  hodnota = hodnota - 1000 * tisice;
  stovky = hodnota / 100;
  hodnota = hodnota - 100 * stovky;
  desitky = hodnota / 10;
  jednotky = hodnota - 10 * desitky;
  //zapnutí desetinné tečky, umazani nevyznamn7ch nul
  //desitky = desitky + 128;
  if (tisice == 0) {
    nula = 1;
    tisice = 15;
  }
  if ((stovky == 0) && (nula == 1)) {

    stovky = 15;
  }
  if ((tisice == 15) && (stovky != 15) && (zapor == 1)) {
    tisice = 10;
  }
  if ((stovky == 15) && (zapor == 1)) {
    stovky = 10;
  }
  if (pozice == 1) {
    pozice = 4;
  }
  else {
    pozice = 0;
  }
  if ((posun < 0) || (posun > 3)) {
    posun = 0;
  }
  writeMAX7219 (((posun + 0) % 4 + pozice + 1), bcdconv(jednotky));
  writeMAX7219 (((posun + 1) % 4 + pozice + 1), bcdconv(desitky));
  writeMAX7219 (((posun + 2) % 4 + pozice + 1), bcdconv(stovky));
  writeMAX7219 (((posun + 3) % 4 + pozice + 1), bcdconv(tisice));
}

void max7219::set_dot(){
  writeMAX7219(5,128);
}

void max7219::clear_dot(){
  writeMAX7219(5,0);
}
