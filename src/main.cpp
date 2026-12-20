#include <Arduino.h>
#include <M5Unified.h>

float EYE_RADIUS = 22;
bool dirty = false;

void drawEyes(float openness) {
	int ry = max(1, int(EYE_RADIUS * openness));

	M5.Display.fillEllipse(100, 100, EYE_RADIUS, ry, TFT_WHITE);
	M5.Display.fillEllipse(220, 100, EYE_RADIUS, ry, TFT_WHITE);
}

void setup() {
	auto cfg = M5.config();
	M5.begin(cfg);

	M5.Display.fillScreen(TFT_BLACK);
	drawEyes(0.7);
}

void loop() {
	M5.update();

	uint32_t t = millis() % 3000;
	float openness = 1;
	if ((2700 <= t) & (t < 2850)) {
		openness = (2850 - t)/150;
		dirty = true;
	} else if (( 2850 <= t) & ( t <= 3000)) {
		openness = (t - 2850)/150;
		dirty = true;
	} else if ( t < 100 ) {
		dirty = true;
	}

	if ( dirty ) {
		M5.Display.fillScreen(TFT_BLACK);
		drawEyes(openness);
		dirty = false;
	}

}