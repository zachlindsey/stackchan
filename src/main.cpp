#include <Arduino.h>
#include <M5Unified.h>

float EYE_RADIUS = 22;
float last_openness = -1;

M5Canvas canvas(&M5.Display)

void drawEyes(float openness) {
	int ry = max(1, int(EYE_RADIUS * openness));
	canvas.fillEllipse(100, 100, EYE_RADIUS, ry, TFT_WHITE);
	canvas.fillEllipse(220, 100, EYE_RADIUS, ry, TFT_WHITE);


}

void setup() {
	auto cfg = M5.config();
	M5.begin(cfg);

	canvas.createSprite(
		M5.Display.width(),
		M5.Display.height()
	)

	canvas.fillScreen(TFT_BLACK);
	drawEyes(1);
}

void loop() {
	M5.update();

	uint32_t t = millis() % 3000;
	float openness = 1;
	if ((2700 <= t) & (t < 2850)) {
		openness = (2850 - t)/150;
	} else if (( 2850 <= t) & ( t <= 3000)) {
		openness = (t - 2850)/150;
	}



	if ( openness != last_openness) {

		last_openness = openness;
		canvas.fillScreen(TFT_BLACK);
		drawEyes(openness);
		canvas.pushSprite(0,0);
	}

	

}