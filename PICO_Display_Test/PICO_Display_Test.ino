#include <PicoGFX_SSD1322.h>
#include "SPLASH.h"

// ============== CHANGE THESE TO MOVE PINS ==============
#define OLED_SCK     2   // GPIO18  ← Change this (was default)
#define OLED_MOSI    3   // GPIO19  ← Change this (was default)
#define CS_PIN        5   // GPIO5
#define DC_PIN        6   // GPIO6
#define RST_PIN       7   // GPIO7
// =======================================================

// Display size
#define SSD1322_WIDTH  256
#define SSD1322_HEIGHT 64

// Initialize display using hardware SPI
PicoGFX_SSD1322 display(SSD1322_WIDTH, SSD1322_HEIGHT, &SPI, DC_PIN, RST_PIN, CS_PIN);

void setup() {
  Serial.begin(115200);
  delay(500);

  // === CRITICAL: Set the SPI pins BEFORE begin() ===
  SPI.setSCK(OLED_SCK);
  SPI.setTX(OLED_MOSI);
  SPI.begin();

  Serial.print("Using SCK=GPIO");
  Serial.print(OLED_SCK);
  Serial.print("  MOSI=GPIO");
  Serial.println(OLED_MOSI);

  // Initialize the display
  if (!display.begin(0, true)) {
    Serial.println("SSD1322 initialization failed!");
    while (1);
  }

  display.setContrast(0xFF);

  display.clearDisplay();
  display.setDisplayCompleteCallback([] {
    Serial.println("Splash image fully transferred to display!");
  });

  // Draw the splash screen
  display.draw4bppBitmap(SPLASH_x_offset, SPLASH_y_offset,
                         SPLASH, SPLASH_width, SPLASH_height);

  display.display();  

  Serial.println("Splash should now be visible!");
}

void loop() {
  if (display.isTransferComplete()) {
    delay(10);
  }
}