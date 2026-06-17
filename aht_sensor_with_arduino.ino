#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_AHTX0.h>

Adafruit_AHTX0 aht;
int buzzer=6;

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {

 Serial.begin(115200);
  Serial.println("Adafruit AHT10/AHT20 demo!");

  if (!aht.begin()) {
    Serial.println("Could not find AHT? Check wiring");
    while (1)
      delay(10);
  }
  Serial.println("AHT10 or AHT20 found");
  pinMode(buzzer,OUTPUT);

  
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  delay(2000);
  display.clearDisplay();
  display.setTextColor(WHITE);
  delay(10);
 
}
void loop() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity,&temp); // populate temp and humidity objects with fresh data
  Serial.print("Temperature: ");
  Serial.print(temp.temperature);
  Serial.println(" degrees C");
  Serial.print("Humidity: ");
  Serial.print(humidity.relative_humidity);
  Serial.println("% rH");
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 10);
  display.print("T= ");
  display.print(temp.temperature);
   display.print((char)247);
  display.print("C");
    display.setTextSize(2);
  display.setCursor(0, 40);
  display.print("H= ");
 display.print(humidity.relative_humidity); 
  display.print("%");
  display.display();
if(temp.temperature>42)
{
  digitalWrite(buzzer,HIGH);
  delay(2000);
  digitalWrite(buzzer,LOW);
  }
  else
  {
      digitalWrite(buzzer,LOW);
   }
   delay(1000);
}
