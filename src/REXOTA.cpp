//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"
#if NO_OTA == 0
// #include <Arduino.h>

#include <ArduinoOTA.h>
#include <WiFiUDP.h>
// #include <ETH.h>

void rexota_setup()
{

  // Port defaults to 8266
  // ArduinoOTA.setPort(8266);

  // Hostname defaults to esp8266-[ChipID]
  if (logmodus)
    RexPrintf("\rOTA Setup  \n");

  ArduinoOTA.setHostname(&machine[0]);

  // No authentication by default
  ArduinoOTA.setPassword((const char *)"");

  ArduinoOTA.onStart([]()
                     {
    if(logmodus) RexPrintfln("Start"); });
  ArduinoOTA.onEnd([]()
                   {
    if(logmodus) RexPrintfln("End"); });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total)
                        {
    if(logmodus) RexPrintf("Progress: %u%%\n", (progress / (total / 100))); });
  ArduinoOTA.onError([](ota_error_t error)
                     {
#if BUILD_SYS != SYS_TTGO_TDISPLAY // Mem sparen
                       if (logmodus)
                         RexPrintf("Error[%u]: ", error);
                       if (error == OTA_AUTH_ERROR)
                       {
                         if (logmodus)
                           RexPrintfln("Auth Failed");
                       }
                       else if (error == OTA_BEGIN_ERROR)
                       {
                         if (logmodus)
                           RexPrintfln("Begin Failed");
                       }
                       else if (error == OTA_CONNECT_ERROR)
                       {
                         if (logmodus)
                           RexPrintfln("Connect Failed");
                       }
                       else if (error == OTA_RECEIVE_ERROR)
                       {
                         if (logmodus)
                           RexPrintfln("Receive Failed");
                       }
                       else if (error == OTA_END_ERROR)
                       {
                         if (logmodus)
                           RexPrintfln("End Failed");
                       }
#endif
                     });
  // ArduinoOTA.setHostname("ESPONAIR");
  ArduinoOTA.begin();
  // if(logmodus) RexPrintfln("REXOTA initialized");
  if (logmodus)
    RexPrintf("IP address: ");
  if (station_wifi_mode)
  {
    if (logmodus)
      Serial.println(WiFi.softAPIP());
  }
#if defined HAS_LAN8270
  else
  {
    if (!eth_connected)
      RexPrintfln(WiFi.localIP());
    else
      RexPrintfln(ETH.localIP());
  }
#endif
  if (logmodus)
    RexPrintfln("Start normal program code");
}

void rexota_loop()
{
  ArduinoOTA.handle();
}
#else
void rexota_loop() {}
void rexota_setup() {}
#endif
