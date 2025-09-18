#include <Arduino.h>
#define MICRO
#include <stdint.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME280 bme;

// Include the SparkFun qwiic OLED Library
#include <SparkFun_Qwiic_OLED.h>


#if defined(TRANSPARENT)
QwiicTransparentOLED myOLED;
const char * deviceName = "Transparent OLED";

#elif defined(NARROW)
QwiicNarrowOLED myOLED;
const char * deviceName = "Narrow OLED";

#else
QwiicMicroOLED myOLED;
const char * deviceName = "Micro OLED";

#endif

int yoffset;
float targetTemperature =20.0;
char degreeSys[] = "C";
int buttonPin1 = 11;
int buttonPin2 = 6;
int buttonPin3 = 5;
int LEDPIN= 12;

bool prevPressed = false;
bool prevPressed2 = false;
bool prevPressed3 = false;

enum MachineStates {
    DisplayTemp, //0
    SetTemp,     //1
    ChooseSystem //2
};

MachineStates currentState;

enum SystemStates {
  Celsius, //0
  Fahrenheit //1
};

SystemStates currentSystemState;

////////////////////////////////////////////////////////////////////////////////////////////////
// setup()
// 
// Standard Arduino setup routine

void setup()
{   
  pinMode(buttonPin1, INPUT_PULLDOWN);
  pinMode(buttonPin2, INPUT_PULLDOWN);
  pinMode(buttonPin3, INPUT_PULLDOWN);
  pinMode(LEDPIN, OUTPUT);

  currentState = DisplayTemp; 
  Serial.begin(9600);
  delay(3000);
  Serial.println("BME280 test");
    if (! bme.begin(0x77, &Wire)) {
        Serial.println("Could not find a valid BME280 sensor, check wiring!");
        while (1);
    }  
  
    delay(500);   //Give display time to power on

    

    Serial.println("\n\r-----------------------------------");

    Serial.print("Running Test #5 on: ");
    Serial.println(String(deviceName));

    if(!myOLED.begin()){

        Serial.println("- Device Begin Failed");
        while(1);
    }

    yoffset = (myOLED.getHeight() - myOLED.getFont()->height)/2;

    delay(1000);
}


////////////////////////////////////////////////////////////////////////////////////////////////
//
// Use an array of testing functions, with a title, to run the tests

typedef void (*testFn)(void);
typedef struct _testRoutines{
    void (*testFn)(void);
    const char *title;
} testRoutine;

// Standard Arduino loop routine

float cToF (float c) {
  return (c * 9.0 / 5.0) + 32.0;
}
float fToC(float f) {
  return (f - 32.0) * 5.0 / 9.0;
}
void loop()
{

bool btn1 = digitalRead(buttonPin1) == HIGH;
bool btn2 = digitalRead(buttonPin2) == HIGH;
bool btn3 = digitalRead(buttonPin3) == HIGH;


  if (btn1 && !prevPressed) {
    currentState= MachineStates(((int) currentState+1) % 3);
  }
  char myNewText [50];
float temp;
    if (currentSystemState == Celsius) {
        temp = bme.readTemperature();
    }
    else {
        temp = cToF(bme.readTemperature());
    }
if (temp < targetTemperature) {
    digitalWrite(LEDPIN, HIGH);
}
else {
    digitalWrite(LEDPIN, LOW);
}
    if (currentState == DisplayTemp) {
        if (currentSystemState == Celsius) {
            snprintf(myNewText, sizeof(myNewText), "T %s: %.1f", degreeSys, temp);
        } else {
            snprintf(myNewText, sizeof(myNewText), "T %s: %.1f", degreeSys, temp);
        }
        myOLED.erase();
        myOLED.text(3, yoffset, myNewText);
        myOLED.display();
        

    }else if (currentState == SetTemp) {
        if (btn2 && !prevPressed2) 
        {
          targetTemperature += 1;
        }
        if (btn3 && !prevPressed3) 
        {
          targetTemperature -= 1;
        }
          snprintf(myNewText, sizeof(myNewText), "Set T: %.1f %s", targetTemperature, degreeSys);
          myOLED.erase();
          myOLED.text(3,yoffset,myNewText);
          myOLED.display();

    }else if (currentState == ChooseSystem) {
          snprintf(myNewText, sizeof(myNewText), "System: %s", degreeSys);
          myOLED.erase();
          myOLED.text(3,yoffset,myNewText);
          myOLED.display();
            if (btn2 && !prevPressed2) {
                currentSystemState = SystemStates(((int) currentSystemState + 1) % 2);
                if (currentSystemState == Fahrenheit) {
                    targetTemperature = cToF(targetTemperature);
                    degreeSys[0] = 'F';
                    degreeSys[1] = '\0';
                } else {
                    targetTemperature = fToC(targetTemperature);
                    degreeSys[0] = 'C';
                    degreeSys[1] = '\0';
                }
            }
            if (btn3 && !prevPressed3) {
                currentSystemState = SystemStates(((int) currentSystemState + 1) % 2);
                if (currentSystemState == Fahrenheit) {
                    targetTemperature = cToF(targetTemperature);
                    degreeSys[0] = 'F';
                    degreeSys[1] = '\0';
                } else {
                    targetTemperature = fToC(targetTemperature);
                    degreeSys[0] = 'C';
                    degreeSys[1] = '\0';
                } 
            }
        }
  prevPressed= btn1;
  prevPressed2= btn2;
  prevPressed3= btn3;
  delay(50);
}