#include <Arduino.h>
#include "max7219.h"
#include <ESP8266WiFi.h>
#include <ArduinoOTA.h>
#include <ESP8266mDNS.h>
#include <Ticker.h>

#define CS D1
#define CLK D2
#define DIN D6


#define OTACKOMER D7

#define WTIMEOUT 60000
//skript pro nacitani teploty
#define SKRIPT "sonda/teploty.php"
//skript pro ukladani teplot a vlhkosti
#define SKRIPTV "sonda/babicka.php" //spravne "babicka.php"

#define APP_NAME "babicka-obyvak"



#define LEVA_HODNOTA 11
#define PRAVA_HODNOTA 22

volatile uint32_t current_micros = 0;
uint32_t previous_micros = 0;
volatile uint8_t raise_flag = 0;
uint32_t time_difference = 0;

Ticker casovac_preruseni;
#define MIN_CAS 24


max7219 display(DIN,CLK,CS);


const char* ssid     = "zapici";
const char* password = "Jitka6063";
void obsluha_disp();
IRAM_ATTR void rise_detected();
void enable_interrupt();

IPAddress pcIP(192,168,1,229);   // IP tvého PC
const unsigned int pcPort = 5005;

WiFiUDP udp;