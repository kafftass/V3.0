/*
  A simple example to read temperature and humidity value
  from HTS221 sensor on X-NUCLEO-IKS01A1 board.

  Author:zhixinzhao
  Email:techzzx@foxmail.com
*/

#if USE_IKS01A1 == 1
#include <Arduino.h>
#include <HTS221_IKS01A1.h>
#include <LPS25HB_IKS01A1.h>
#include <LSM6DS0Sensor.h>
#include <LIS3MDLSensor.h>

#include <LIS3MDL.h>

LPS25HB lps25hb;
double pressure;
double temperature;

HTS221 hts221;

LSM6DS0Sensor *AccGyr;
int32_t accelerometer[3];
int32_t gyroscope[3];
/*
  // Components.
  LIS3MDLSensor *Magneto;
  int32_t magnetometer[3];
*/

LIS3MDL mag;
LIS3MDL::vector<int16_t> running_min = {32767, 32767, 32767}, running_max = {-32768, -32768, -32768};
char report[80];

void iks01a1_setup()
{
  // put your setup code here, to run once:
  RexPrintfln("Start IKS01A1...");
  RexPrintf("   Free Mem:%d    \n", ESP.getFreeHeap());

  I2C_init(22, 21); // Wire Ports
  delay(100);
  //  Wire.begin();   // Wire Ports
  // NO HTS221, its slow > 1 sec

  if (true == hts221.begin())
  {
    RexPrintfln("start hts221...");
  }
  else
  {
    RexPrintfln("error hts221...Please check device and wiring...");
  }

  if (false == lps25hb.begin())
  {
    RexPrintfln("Failed to init LPS25");
  }

  {
    RexPrintfln("start lps25hb...");
    // Initlialize components.
    AccGyr = new LSM6DS0Sensor(&Wire);
    AccGyr->Enable_X();
    AccGyr->Enable_G();
    /*
       // Initlialize components.
      Magneto = new LIS3MDLSensor(&Wire);
      Magneto->Enable();
    */
    if (!mag.init())
    {
      RexPrintfln("Failed to detect and initialize magnetometer!");
      //      while (1);
    }
    mag.enableDefault();
  }
}

void iks01a1_loop()
{
  float starttime = millis();
  // put your main code here, to run repeatedly:
  double data;
  return;

  // No HTS221 , its very slow , measurement is done with Atmel i2C Client V 0.8
  data = hts221.readTemperature();
  RexPrintf("Temp: ");
  RexPrintf(data);
  RexPrintfln(" C");
  RexPrintf("\r Tempzeit %f \n", millis() - starttime);

  data = hts221.readHumidity();
  RexPrintf("Humidity: ");
  RexPrintf(data);
  RexPrintfln(" %");
  RexPrintf("\r HumZeit %f \n", millis() - starttime);

  pressure = lps25hb.readPressure();
  RexPrintf("Pressure : ");
  RexPrintf(pressure);
  RexPrintfln(" mbar");
  // RexPrintf("\r Druck %f \n",millis()-starttime);

  temperature = lps25hb.readTemperature();
  RexPrintf("Temperature : ");
  RexPrintf(temperature);
  RexPrintfln(" C");
  // RexPrintf("\r Temp2 %f \n",millis()-starttime);

  AccGyr->Get_X_Axes(accelerometer);
  // RexPrintf("\r Accel %f \n",millis()-starttime);
  AccGyr->Get_G_Axes(gyroscope);

  // Output data.
  RexPrintf("| Acc[mg]: ");
  int8_t x = 0;
  for (x = 0; x < 3; x++)
  {
    RexPrintf((accelerometer[x] * 0.061));
    RexPrintf(" ");
  }
  RexPrintf(" | Gyr[mdps]: ");

  for (x = 0; x < 3; x++)
  {
    RexPrintf((gyroscope[x] * 8.75) / 1000.0);
    RexPrintf(" ");
  }
  RexPrintfln("");
  /*
    RexPrintf("| Mag[mGauss]: ");
    RexPrintf(magnetometer[0]);
    RexPrintf(" ");
    RexPrintf(magnetometer[1]);
    RexPrintf(" ");
    RexPrintf(magnetometer[2]);
    RexPrintfln(" |");
  */
  mag.read();

  snprintf(report, sizeof(report), "M: %6d %6d %6d",
           mag.m.x, mag.m.y, mag.m.z);
  RexPrintfln(report);

  // RexPrintf("\rRuntime %f \n",millis()-starttime);

  // delay(1000);
}
#else
void iks01a1_loop() {};
void iks01a1_setup() {};
#endif
/*
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
iks01a1_setup();
}

void loop() {
  // put your main code here, to run repeatedly:
iks01a1_loop();
}
*/
