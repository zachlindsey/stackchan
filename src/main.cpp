#include <Arduino.h>
#include <M5Unified.h>

void setup() {
	auto cfg = M5.config();
	M5.begin(cfg);

	M5.Display.fillScreen(TFT_BLACK);
	M5.Display.fillCircle(100, 100, 15, TFT_WHITE);
	M5.Display.fillCircle(220, 100, 15, TFT_WHITE); 
}

void loop() {
	M5.update();
}