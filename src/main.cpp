#include <Arduino.h>
#include <M5Unified.h>

const float EYE_RADIUS = 22;
uint32_t blink_cycle_start = 0;
uint32_t blink_period = 6000;
constexpr uint32_t BLINK_DURATION = 300;

float last_openness = -1;

M5Canvas canvas(&M5.Display);

float compute_openness(uint32_t elapsed, uint32_t blink_period) {
	
	if ( elapsed < blink_period - BLINK_DURATION) {
		return 1.0f;
	} 

	float phase = float( elapsed - (blink_period - BLINK_DURATION)) / BLINK_DURATION;
	float x = fabsf(2.0f * phase - 1.0f);
	return x*x;
}

void draw_eyes(float openness) {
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
	);

	canvas.fillScreen(TFT_BLACK);
	draw_eyes(1);
}

void loop() {
	M5.update();

	uint32_t now = millis();
	uint32_t elapsed = now - blink_cycle_start;

	if ( elapsed >= blink_period) {
		blink_cycle_start = now;
		blink_period = random(2000, 6000);
		elapsed = 0;
	}

	float openness = compute_openness(elapsed, blink_period);

	if ( openness != last_openness) {
		last_openness = openness;
		canvas.fillScreen(TFT_BLACK);
		draw_eyes(openness);
		canvas.pushSprite(0,0);
	}

	

}