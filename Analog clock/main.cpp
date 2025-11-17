#include <iostream>
#include <raylib.h>
#include <ctime>

constexpr int WINDOW_WIDTH{ 750 };
constexpr int WINDOW_HEIGHT{ 750 };
constexpr int FPS{ 15 };
constexpr Color LIGHT_BLUE{ 225,239,240,255 };
constexpr Color LIGHT_GREY{ 229,229,229,255 };
constexpr Color DARK_GREY{ 45,45,45,255 };


class AnalogClock
{
private:
	float m_size{};
	Vector2 m_position{};
	int m_hour{};
	int m_minute{};
	int m_second{};

	void drawFace() const
	{
		DrawCircleV(m_position, m_size, DARK_GREY);
		DrawCircleV(m_position, m_size - 30, LIGHT_GREY);
		DrawCircleV(m_position, m_size - 40, RAYWHITE);
	}

	void drawHourMarkers() const
	{
		float rectWidth{ 10 };
		float rectHeight{ m_size };
		Rectangle m_rect{ m_position.x, m_position.y, rectWidth, rectHeight };
		for (int i = 0; i < 12; i++)
		{
			DrawRectanglePro(m_rect, { rectWidth / 2, rectHeight }, i * 30, DARK_GREY);
			DrawCircleV(m_position, m_size - 50, RAYWHITE);
		}
	}

	void drawHand(float handWidth, float handHeight, float angle, Color color, float offset)
	{
		Rectangle MinuteHand{ m_position.x, m_position.y, handWidth, handHeight };
		DrawRectanglePro(MinuteHand, { handWidth / 2, handHeight - offset }, angle, color);
	}

	void drawMinuteHand(float minute)
	{
		float handWidth{ 10 };
		float handHeight = m_size * 0.7;
		float angle = minute * 6;
		drawHand(handWidth, handHeight, angle, DARK_GREY, 0);
	}

	void drawHourHand(float hour, float minute)
	{
		float handWidth{ 15 };
		float handHeight = m_size * 0.6;
		float angle = 30 * hour + (minute / 60.0) * 30;
		drawHand(handWidth, handHeight, angle, DARK_GREY, 0);
	}

	void drawSecondHand(float second)
	{
		float handWidth{ 5 };
		float handHeight = m_size * 1.05;
		float angle = second * 6;
		drawHand(handWidth, handHeight, angle, RED, 55);
	}

public:
	AnalogClock(float size, Vector2 position)
		: m_size{ size }, m_position{ position }
	{
	}

	void update()
	{
		std::time_t t = std::time(nullptr);
		std::tm now;

		localtime_s(&now, &t);

		m_hour = now.tm_hour % 12;
		m_minute = now.tm_min;
		m_second = now.tm_sec;
	}

	void draw()
	{
		drawFace();
		drawHourMarkers();
		drawMinuteHand(m_minute);
		drawHourHand(m_hour, m_minute);
		drawSecondHand(m_second);
		DrawCircleV(m_position, 15, DARK_GREY);
	}
};

int main()
{
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Analog clock");

	SetTargetFPS(FPS);
	AnalogClock clock{ 375,{375,375} };

	while (!WindowShouldClose())
	{
		clock.update();

		BeginDrawing();
		ClearBackground(LIGHT_BLUE);
		clock.draw();

		EndDrawing();
	}

	CloseWindow();

	return 0;
}