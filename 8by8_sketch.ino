
#include <MD_Parola.h>
#include <MD_MAX72XX.h>
#include <SPI.h>

// =====================================================
// MAX7219 SETTINGS
// =====================================================

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 10

MD_Parola display = MD_Parola(
  HARDWARE_TYPE,
  CS_PIN,
  MAX_DEVICES
);

// =====================================================
// SERIAL MESSAGE
// =====================================================

String message = "DNA3D";

bool newMessage = true;

// =====================================================
// SETUP
// =====================================================

void setup()
{
  // Serial communication with Java
  Serial.begin(9600);

  // Initialize display
  display.begin();

  // Brightness: 0 - 15
  display.setIntensity(5);

  // Clear display
  display.displayClear();

  // Initial message
  display.displayText(
    message.c_str(),
    PA_CENTER,
    80,       // speed
    0,        // pause
    PA_SCROLL_LEFT,
    PA_SCROLL_LEFT
  );
}

// =====================================================
// LOOP
// =====================================================

void loop()
{
  // ---------------------------------------------------
  // CHECK FOR NEW MESSAGE FROM JAVA
  // ---------------------------------------------------

  if (Serial.available())
  {
    String incoming = Serial.readStringUntil('\n');

    incoming.trim();

    if (incoming.length() > 0)
    {
      message = incoming;

      // Tell Java that Arduino received the message
      Serial.println("OK");

      // Clear current display
      display.displayClear();

      // Display new message
      display.displayText(
        message.c_str(),
        PA_CENTER,
        80,
        0,
        PA_SCROLL_LEFT,
        PA_SCROLL_LEFT
      );
    }
  }

  // ---------------------------------------------------
  // RUN DISPLAY ANIMATION
  // ---------------------------------------------------

  if (display.displayAnimate())
  {
    // Restart scrolling continuously
    display.displayReset();
  }
}

