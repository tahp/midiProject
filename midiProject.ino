/*
  ESP32-S2 MIDI Host with OLED Display

  This sketch turns an ESP32-S2 into a USB MIDI host. It displays a welcome
  message on an OLED screen and then shows the connection status of a MIDI device.

  Hardware:
  - WEMOS LOLIN S2 Mini
  - 128x32 I2C OLED Display (connected to the default I2C pins)
  - USB OTG cable with power delivery

  Instructions for Arduino IDE:
  1.  Install the ESP32 board definitions for your Arduino IDE.
      You can find instructions here: 
      https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html

  2.  Go to Sketch > Include Library > Manage Libraries...
  3.  Install the following libraries:
      - "Adafruit GFX Library"
      - "Adafruit SSD1306"
      - "Adafruit TinyUSB Library"

  4.  Go to Tools > Board and select your ESP32-S2 board. 
      (e.g., "WEMOS LOLIN S2 Mini")

  5.  Connect your OLED display to the I2C pins. On the LOLIN S2 Mini, 
      the default I2C pins are:
      - SDA: GPIO 33
      - SCL: GPIO 34
      You may need to check your board's pinout diagram.

  6.  Connect your MIDI keyboard to the ESP32-S2's USB-C port using an
      OTG adapter that also provides power.

  7.  Upload the sketch to your board.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Adafruit_TinyUSB.h"

// OLED display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// USB Host MIDI object
// To use host stack, we need to pass the port number
// 0 for ESP32-S2, 1 for ESP32-S3
Adafruit_USBH_Host USBHost(0);

// MIDI object
Adafruit_USBD_MIDI USB_MIDI;

// Helper function to display messages on the OLED
void displayText(const char* text) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(text);
  display.display();
}

void setup() {
  Serial.begin(115200);

  // Initialize OLED display
  // The address 0x3C is a common default for these displays. 
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Show welcome message
  displayText("Welcome!");
  delay(2000);

  // Initialize USB Host stack
  USBHost.begin(0);
}

void loop() {
  // This is required to keep the USB host stack running
  USBHost.task();

  // Check if a USB device is connected
  if (USBHost.connected()) {
    // Get device descriptor
    tusb_desc_device_t const* desc_dev = USBHost.getDeviceDescriptor();

    if (desc_dev) {
      char buffer[128];
      // Display the Vendor ID and Product ID of the connected device
      sprintf(buffer, "Device connected:\nVID: %04x PID: %04x", desc_dev->idVendor, desc_dev->idProduct);
      displayText(buffer);
    } else {
      displayText("Device connected");
    }

    //
    // --- Placeholder for Synthesizer Logic ---
    //
    // Here, you would check for incoming MIDI messages and trigger your
    // synthesizer to play notes. For example:
    //
    // if (USB_MIDI.available()) {
    //   uint8_t packet[4];
    //   USB_MIDI.read(packet, 4);
    //   // Process MIDI packet...
    // }
    //
    
  } else {
    displayText("Please connect device");
  }

  // Add a small delay to prevent the screen from flickering
  delay(1000);
}
