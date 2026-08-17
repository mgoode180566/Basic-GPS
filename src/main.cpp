#include <Arduino.h>
#include <EspUsbHost.h>

EspUsbHost usb;
EspUsbHostCdcSerial gpsSerial(usb);

void setup()
{
    Serial.begin(115200);

    delay(2000);

    Serial.println();
    Serial.println("==============================");
    Serial.println(" RaceSync USB GPS Test");
    Serial.println("==============================");

    // Start USB host
    if (!usb.begin())
    {
        Serial.print("USB host failed: ");
        Serial.println(usb.lastErrorName());

        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("USB host started");
    Serial.println("Waiting for GPS...");

    // Most generic GPS receivers use 9600 baud
    gpsSerial.begin(9600);
}

void loop()
{
    // Print GPS characters exactly as received
    while (gpsSerial.available())
    {
        char c = gpsSerial.read();
        Serial.write(c);
    }

    delay(1);
}