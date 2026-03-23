#include "definition.h"



void setup() {
  // put your setup code here, to run once:
  //pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("\nStart");
  display.begin();
  
  /* Connect WiFi */
  WiFi.setHostname(APP_NAME);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  uint8_t w_c=0;
  while (WiFi.status() != WL_CONNECTED) {
    //digitalWrite(LED_BUILTIN,0);
    display.set_dot();
    delay(50);
    Serial.print(".");
    display.clear_dot();
    //digitalWrite(LED_BUILTIN,1);
    delay(350);
    w_c++;
    if (w_c>50){break;}
  }

  Serial.println("");
  Serial.println(WiFi.localIP());
  //Start MDSN
  if (MDNS.begin("otackomer")) {
    Serial.println("MDNS responder started");
  }
  //start OTA
  ArduinoOTA.setHostname("otackomer");
  ArduinoOTA.begin();
  
 
 attachInterrupt(digitalPinToInterrupt(OTACKOMER),rise_detected,RISING);
 
 //test displeje
  display.zobraz(LEVA_HODNOTA, 1, 0);
  display.zobraz(PRAVA_HODNOTA, 0, 0);
}

void loop() {
  // put your main code here, to run repeatedly:

  static uint16_t pocet_otacek=0;
  
  //reconnect wifi
  static uint32_t w_timeout=0;
  if  ((WiFi.status() != WL_CONNECTED)&&(millis()>(w_timeout+WTIMEOUT))){
      w_timeout=millis();
      WiFi.begin(ssid, password);
  }

  //obsluha OTA
  ArduinoOTA.handle();

  //obsluha MDNS
  MDNS.update();

  // actual working code which determines the edge
  if (raise_flag==1){
    raise_flag=0;
    time_difference = current_micros - previous_micros;
    previous_micros = current_micros;
    pocet_otacek++;
    char buffer[20];
    sprintf(buffer, "%u %lu", pocet_otacek,time_difference); //zapsání počtu otáček a periody posledního otočení do bufferu

    udp.beginPacket("motor.zapadlo.test", pcPort);
    udp.write(buffer);
    udp.endPacket();
  }
  // zobrazení aktuálních otáček na displeji
  static uint32_t refresh_display_time=0;
  float rpm=0;
  if (millis()>refresh_display_time){
    refresh_display_time = millis()+200;
    display.zobraz(pocet_otacek,0,0);
    rpm = (60*1000000/(float(time_difference)));
    if (rpm<0 || rpm>(60*1000/MIN_CAS)){
      rpm = -1;
    }
    display.zobraz(rpm,1,0);
  }


}



//================================================

IRAM_ATTR void rise_detected(){
  current_micros=micros();
  raise_flag=1;
  detachInterrupt(digitalPinToInterrupt(OTACKOMER));
  casovac_preruseni.attach_ms(MIN_CAS,enable_interrupt);
}

void enable_interrupt(){
 casovac_preruseni.detach();
 attachInterrupt(digitalPinToInterrupt(OTACKOMER),rise_detected,RISING);
}