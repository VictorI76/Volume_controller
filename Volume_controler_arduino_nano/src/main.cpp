#include <Arduino.h>
#include <util/atomic.h>

#define MAX_BRIGHTNESS 130
#define MIN_BRIGHTNESS 0
#define BUTTON_DEBOUNCE 200

// INPUT
#define SA 5
#define SB 6
#define SW 3

// OUTPUT
#define GREEN A5
#define RED A4
#define BLUE A3


// Variables
volatile int volume = 0;
volatile int last_volume = 0;
volatile int color = 0;
volatile int sa_state = 0;
volatile int sa_last_state = 0;
volatile bool button_press = false;
volatile int last_press = 0;

// Interrupts
void isr_button();

// Functions
void setVolumeValue(void);
void setRGBColor(void);



void setup() {
    Serial.begin(9600);

    // Initialize pins
    // Input
    pinMode(SA, INPUT);
    pinMode(SB, INPUT);
    pinMode(SW, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(SW), isr_button, FALLING);

    // Output
    pinMode(RED, OUTPUT);
    pinMode(GREEN, OUTPUT);
    pinMode(BLUE, OUTPUT);

}

void loop() {
    setVolumeValue();

    noInterrupts();
    bool button_press_copy = button_press;
    button_press = false;
    interrupts();

    int press_time = millis();

    if (button_press_copy == true && press_time - last_press > BUTTON_DEBOUNCE) {
        Serial.println("201");
        last_press = millis();
    }
}


// ISR
void isr_button() {
    button_press = true;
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
        setRGBColor();
        last_volume = volume;
    }
}

void setRGBColor(void) {

    if (volume >= 0 && volume < 33 && color != 1) {
        analogWrite(BLUE, MAX_BRIGHTNESS);
        analogWrite(RED, MIN_BRIGHTNESS);
    } else if (volume >= 33 && volume < 66 && color != 2) {
        analogWrite(BLUE, MAX_BRIGHTNESS);
        analogWrite(RED, MAX_BRIGHTNESS);
    } else if (volume >= 66 && volume <= 100 && color != 3) {
        analogWrite(BLUE, MIN_BRIGHTNESS);
        analogWrite(RED, MAX_BRIGHTNESS);
    }
}





