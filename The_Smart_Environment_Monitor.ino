#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h" // for DHT11

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define DHTPIN 4
#define DHTTYPE DHT11


// Declaration for an SSD1306 display connected to I2C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Initialize Serial and OLED display
  Serial.begin(115200);// je devrais probablement mettre 9600 mais pas sur
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  dht.begin();
}


void loop() {
  // Leave empty or add continuous updates

    delay(2000);
    // Reading temperature or humidity takes about 250 milliseconds!
    // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
    float h = dht.readHumidity();
    // Read temperature as Celsius (the default)
    float t = dht.readTemperature();
    // Read temperature as Fahrenheit (isFahrenheit = true)
    float f = dht.readTemperature(true);
    
    if (isnan(h) || isnan(t) || isnan(f)) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 20);
    display.print( "Failed to read from DHT sensor!" );
    display.display();
    return;
    }

    float hif = dht.computeHeatIndex(f, h);
    // Compute heat index in Celsius (isFahreheit = false)
    float hic = dht.computeHeatIndex(t, h, false);

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.print( "Humidity: " );
    display.print(h);
    display.print(F("%"));
     
    display.setCursor(0, 16);
    display.print( "Temp: " );
    display.print(t);
    display.print(F(" C "));
    display.print(f);
    display.print(F(" F"));


    display.setCursor(0, 32);
    display.print( "Heat: " );
    display.print( hic );
    display.print(F(" C "));
    display.print( hif );
    display.println(F(" F"));
    display.display();
  
}   