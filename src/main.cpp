#include <Arduino.h>

const int pinOutp = 21;   // SW1
const int pinIncr = 22;   // SW2
const int pinRset = 23;   // SW3

const int pinGrn  = 18;   // Green LED
const int pinYlw  = 19;   // Yellow LED
const int pinRed  = 25;   // Red LED

const char initBit = 'a';
char currBit = initBit;

char serMonitor(char bitData);
char incrBit(char bitData);
char rsetBit(char bitData);

void setup()
{
    Serial.begin(115200);

    // switches (wired to GND)
    pinMode(pinOutp, INPUT_PULLUP);
    pinMode(pinIncr, INPUT_PULLUP);
    pinMode(pinRset, INPUT_PULLUP);

    // LEDs
    pinMode(pinGrn, OUTPUT);
    pinMode(pinYlw, OUTPUT);
    pinMode(pinRed, OUTPUT);

    digitalWrite(pinGrn, LOW);
    digitalWrite(pinYlw, LOW);
    digitalWrite(pinRed, LOW);
}

void loop()
{
    // turn LEDs off every loop
    digitalWrite(pinGrn, LOW);
    digitalWrite(pinYlw, LOW);
    digitalWrite(pinRed, LOW);

    if (digitalRead(pinOutp) == LOW)   // pressed
    {
        currBit = serMonitor(currBit);
        delay(200);
    }
    else if (digitalRead(pinIncr) == LOW)
    {
        currBit = incrBit(currBit);
        delay(200);
    }
    else if (digitalRead(pinRset) == LOW)
    {
        currBit = rsetBit(currBit);
        delay(200);
    }
}

char serMonitor(char bitData)
{
    Serial.print("Current char: ");
    Serial.println(bitData);

    digitalWrite(pinGrn, HIGH);
    return bitData;
}

char incrBit(char bitData)
{
    bitData++;

    // wrap around after z
    if (bitData > 'z')
        bitData = 'a';

    digitalWrite(pinYlw, HIGH);
    return bitData;
}

char rsetBit(char bitData)
{
    bitData = initBit;

    digitalWrite(pinRed, HIGH);
    return bitData;
}