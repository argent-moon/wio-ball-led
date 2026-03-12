/*
Ball Movement
*/

#include "TFT_eSPI.h"       
#include "rpcWiFi.h"
#include "Seeed_FS.h"
#include "SD/Seeed_SD.h"

TFT_eSPI tft;

// Ball settings
int x = 120;           
int y = 120;
int radius = 8;
int stepSize = 5;

int ledPin = D0;

int buzzerPin = WIO_BUZZER; 

// 5-way switch pins
#define UP     WIO_5S_UP
#define DOWN   WIO_5S_DOWN
#define LEFT   WIO_5S_LEFT
#define RIGHT  WIO_5S_RIGHT
#define PRESS  WIO_5S_PRESS

bool edgeHit = false;

void drawBall(int cx, int cy, int color = TFT_WHITE) {
    tft.fillCircle(cx, cy, radius, color);
}

void clearBall(int cx, int cy) {
    tft.fillCircle(cx, cy, radius, TFT_BLACK);
}

void playBeep() {
    tone(buzzerPin, 800, 120); // Hz, ms
}

void lightLED(bool on) {
    digitalWrite(ledPin, on ? HIGH : LOW);
}

void setup() {
    // Screen
    tft.begin();
    tft.setRotation(3);
    tft.fillScreen(TFT_BLACK);

    // Input pins
    pinMode(UP, INPUT_PULLUP);
    pinMode(DOWN, INPUT_PULLUP);
    pinMode(LEFT, INPUT_PULLUP);
    pinMode(RIGHT, INPUT_PULLUP);
    pinMode(PRESS, INPUT_PULLUP);

    pinMode(ledPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);

    lightLED(false);
    drawBall(x, y);
}

void loop() {
    edgeHit = false;

    // Clear previous
    clearBall(x, y);

    // Move according to switch
    if (!digitalRead(UP))    y -= stepSize;
    if (!digitalRead(DOWN))  y += stepSize;
    if (!digitalRead(LEFT))  x -= stepSize;
    if (!digitalRead(RIGHT)) x += stepSize;

    // Edge collision detection
    bool hitTop    = (y - radius <= 0);
    bool hitBottom = (y + radius >= 240);
    bool hitLeft   = (x - radius <= 0);
    bool hitRight  = (x + radius >= 320);

    if (hitTop)    { y = radius;       edgeHit = true; }
    if (hitBottom) { y = 240-radius;   edgeHit = true; }
    if (hitLeft)   { x = radius;       edgeHit = true; }
    if (hitRight)  { x = 320-radius;   edgeHit = true; }

    // If hit edge: LED on + beep
    if (edgeHit) {
        lightLED(true);
        playBeep();
    } else {
        lightLED(false);
    }

    // Draw new position
    drawBall(x, y);

    delay(25);
}