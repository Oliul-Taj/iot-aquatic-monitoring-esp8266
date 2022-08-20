  
  #define BLYNK_PRINT Serial
  
  
  #include <ESP8266_Lib.h>
  #include <BlynkSimpleShieldEsp8266.h>
  // Include the libraries we need
  #include <OneWire.h>
  #include <DallasTemperature.h>
  
  // Data wire is plugged into port 2 on the Arduino
  #define ONE_WIRE_BUS 5
  
  // Setup a oneWire instance to communicate with any OneWire devices (not just Maxim/Dallas temperature ICs)
  OneWire oneWire(ONE_WIRE_BUS);
  
  // Pass our oneWire reference to Dallas Temperature.
  DallasTemperature sensors(&oneWire);

  #define TDS_Sensor A1
  float ec_Val = 0;
  float ecCal = 1;
  
  // You should get Auth Token in the Blynk App.
  // Go to the Project Settings (nut icon).
  char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
  #define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
  #define BLYNK_DEVICE_NAME "Taj aqua monitor"

  
  
  // Your WiFi credentials.
  // Set password to "" for open networks.
  char ssid[] = "YOUR_WIFI_NAME";
  char pass[] = "YOUR_WIFI_PASSWORD";
  
  // Hardware Serial on Mega, Leonardo, Micro...
  //#define EspSerial Serial1
  
  // or Software Serial on Uno, Nano...
  #include <SoftwareSerial.h>
  SoftwareSerial EspSerial(9, 8); // RX, TX
  
  // Your ESP8266 baud rate:
  #define ESP8266_BAUD 9600
  
  ESP8266 wifi(&EspSerial);
  
  float calibration = 10.20;
  unsigned int counter = 0;
  
  void setup()
  {
    // Debug console
    Serial.begin(9600);
    sensors.begin();
  
    delay(10);
  
    // Set ESP8266 baud rate
    //EspSerial.begin(ESP8266_BAUD);
    delay(10);
  
    //Blynk.begin(auth, wifi, ssid, pass);
  }
  float sum = 0;
  float ph_val = -1;
  float tds_value = -1;
  void loop()
  {
    if (counter < 10)
    {
      sum = sum + analogRead(A0);
      counter++;
    }
    else
    {
      sum = sum / 10;
      counter = 0;
      float volt = (float)sum * 5;
      volt = volt / 1024/6;
       ph_val= (-5.70 * volt + calibration);
     
      //Serial.println(ph_val);
    }
    int moist = analogRead(A1)*100;
    moist = moist/1024;
    sensors.requestTemperatures();
    float temp =  sensors.getTempCByIndex(0);


    double wTemp = temp* 0.0625;  // conversion accuracy is 0.0625 / LSB
    float V_level= 5 / 1024.0;
    float rawEc = analogRead(TDS_Sensor) * V_level;  // Raw  data of EC
    float T_Cof = 1.0 + 0.02 * (wTemp - 25.0);  // Temperature Coefficient
    
    ec_Val = (rawEc / T_Cof) * ecCal;// temperature and calibration compensation
    tds_value = (133.42 * pow(ec_Val, 3) - 255.86 * ec_Val * ec_Val + 857.39 * ec_Val) * 0.5; 
    
  
    //Blynk.run();
    if(ph_val!=-1){
      Serial.print("PH: ");
      Serial.print(ph_val);
      //Blynk.virtualWrite(V1, ph_val);
    }
    if(tds_value!=-1){
      Serial.print("\t");
      Serial.print("TDS: ");
      Serial.print(tds_value);
      //Blynk.virtualWrite(V2, tds_value);
    }
    if(temp){
      Serial.print("\t");
      Serial.print("TEMP: ");
      Serial.print(temp);
      //Blynk.virtualWrite(V3, temp); 
    }
    Serial.println();
  }
