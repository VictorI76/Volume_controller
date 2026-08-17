#include <Arduino.h>

// INPUT
#define SA 5
#define SB 6
#define SW 7

// OUTPUT
#define RED A5
#define GREEN A4
#define BLUE A3


// Variables
volatile int volume = 0;
volatile int last_volume = 0;
volatile int color = 0;
volatile int sa_state = 0;
volatile int sa_last_state = 0;

// Functions
void setVolumeValue(void);
void setRGBColor(void);


void setup() {
    Serial.begin(9600);

    // Initialize pins
    // Input
    pinMode(SA, INPUT);
    pinMode(SB, INPUT);
    pinMode(SW, INPUT);

    // Output
    pinMode(RED, OUTPUT);
    pinMode(GREEN, OUTPUT);
    pinMode(BLUE, OUTPUT);

}

void loop() {
    setVolumeValue();
    setRGBColor();
}


void setVolumeValue(void) {
    sa_state = digitalRead(SA); 
    if (sa_state != sa_last_state) {
        if (digitalRead(SB) != sa_state) {
            volume++;
        } else {
            volume--;
        }

    }
    sa_last_state = sa_state;

    if (volume > 100) {
        volume = 100;
    }

    if (volume < 0) {
        volume = 0;
    }

    if (volume != last_volume) {
        Serial.println(volume);
        last_volume = volume;
    }
}

void setRGBColor(void) {
    if (volume >= 0 && volume < 33 && color != 1) {
        analogWrite(BLUE, 255);
        analogWrite(GREEN, 0);
        analogWrite(RED, 0);
    } else if (volume >= 33 && volume < 66 && color != 2) {
        analogWrite(BLUE, 0);
        analogWrite(GREEN, 255);
        analogWrite(RED, 0);
    } else if (volume >= 66 && volume <= 100 && color != 3) {
        analogWrite(BLUE, 0);
        analogWrite(GREEN, 0);
        analogWrite(RED, 255);
    }
}


