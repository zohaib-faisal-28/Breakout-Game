#include<iostream>
using namespace std;
#include<vector>
#include<cmath>
#include<SFML/Audio.hpp>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const float BRICKS_WIDTH = 60.0f;
const float BRICKS_HEIGHT = 20.0f;
const float PI = 3.14159265f;

class Brick {
public:
	float x, y;
	float width, height;
	bool isDestroyed;

	Brick(float fx, float fy) {
		x = fx;
		y = fy;
		width = BRICKS_WIDTH;
		height = BRICKS_HEIGHT;
		isDestroyed = false;
	}

	float left() { return x; }
	float right() { return x + width; }
	float top() { return y; }
	float bottom() { return y + height; }
};

class PowerUp {
public:
	float x, y;
	float width, height;
	float speed;
	int type;
	bool isActive;
	bool isCollected;

	PowerUp(float fx, float fy, int t) {
		x = fx;
		y = fy;
		type = t;
		width = 60.0f;
		height = 20.0f;
		isActive = true;
		isCollected = false;
		speed = 3.0f;
	}

	void isFalling() {
		if (!isActive) return;
		y += speed;
	}

	float left() { return x; }
	float right() { return x + width; }
	float top() { return y; }
	float bottom() { return y + height; }
};

class Slider {
public:
	float x, y;
	float width, height;
	float speed;

	Slider(float startX, float startY) {
		width = 120.0f;
		height = 20.0f;
		x = startX - width / 2.0f;
		y = startY;
		speed = 9.0f;
	}

	void moveLeft() { x -= speed; }
	void moveRight() { x += speed; }

	void clamp() {
		if (x < 0)                    x = 0;
		if (x + width > WINDOW_WIDTH) x = WINDOW_WIDTH - width;
	}

	float left() { return x; }
	float right() { return x + width; }
	float top() { return y; }
	float bottom() { return y + height; }
	float centerX() { return x + width / 2.0f; }
};

class Ball {
public:
	float x, y;
	float vx, vy;
	float radius;
	float speed;
	float originalSpeed;
	bool hasLaunched;

	Ball(float fx, float fy) {
		radius = 10.0f;
		x = fx - radius;
		y = fy - radius;
		speed = 8.0f;
		originalSpeed = speed;
		vx = 0.0f;
		vy = -speed;
		hasLaunched = false;
	}

	void setDirection(float angle) {
		vx = speed * sin(angle);
		vy = -speed * cos(angle);
	}

	void launch() {
		hasLaunched = true;
		setDirection(0.0f);
	}

	void moveBall() {
		if (!hasLaunched) return;
		x += vx;
		y += vy;
	}

	void bounceX() { vx = -vx; }
	void bounceY() { vy = -vy; }

	float left() { return x; }
	float right() { return x + radius * 2; }
	float top() { return y; }
	float bottom() { return y + radius * 2; }
	float centerX() { return x + radius; }
	float centerY() { return y + radius; }
};

class Collisions {
public:

	bool overlap_Edges(float al, float ar, float at, float ab,
		float bl, float br, float bt, float bb) {
		return (ar > bl && al < br && ab > bt && at < bb);
	}

	void check_Wall_Collisions(Ball& ball, sf::Sound& bounce) {
		if (ball.left() <= 0) {
			ball.x = 0;
			ball.bounceX();
			bounce.play();
		}
		if (ball.right() >= WINDOW_WIDTH) {
			ball.x = WINDOW_WIDTH - ball.radius * 2;
			ball.bounceX();
			bounce.play();
		}
		if (ball.top() <= 0) {
			ball.y = 0;
			ball.bounceY();
			bounce.play();
		}
	}

	void sliderCollision(Ball& ball, Slider& slider, sf::Sound& bounceSound) {
		if (!overlap_Edges(ball.left(), ball.right(), ball.top(), ball.bottom(),
			slider.left(), slider.right(), slider.top(), slider.bottom()))
			return;

		if (ball.vy <= 0)
			return;

		float overlapL = ball.right() - slider.left();
		float overlapR = slider.right() - ball.left(); 

		float overlapT = ball.bottom() - slider.top();
		float overlapB = slider.bottom() - ball.top();

		float minX = min(overlapL, overlapR);
		float minY = min(overlapT, overlapB);

		if (minY < minX) {
			ball.y = slider.top() - ball.radius * 2;
			float hitPos = (ball.centerX() - slider.left()) / slider.width;
			float angle = (hitPos - 0.5f) * (PI * 0.75f);
			ball.setDirection(angle);
		}
		else {
			ball.bounceX();
			if (overlapL < overlapR)
				ball.x = slider.left() - ball.radius * 2;
			else
				ball.x = slider.right();
		}

		bounceSound.play();
	}

	void brick_Collisions(Ball& ball, vector<Brick>& bricks, int& score,
		sf::Sound& destroySound, vector<PowerUp>& powerUps) {
		for (auto& b : bricks) {
			if (b.isDestroyed) continue;

			if (!overlap_Edges(ball.left(), ball.right(), ball.top(), ball.bottom(),
				b.left(), b.right(), b.top(), b.bottom()))
				continue;

			b.isDestroyed = true;
			score += 10;
			destroySound.play();

			float overlapL = ball.right() - b.left();
			float overlapR = b.right() - ball.left();
			float overlapT = ball.bottom() - b.top();
			float overlapB = b.bottom() - ball.top();

			float minX = min(overlapL, overlapR);
			float minY = min(overlapT, overlapB);

			if (minX < minY) {
				ball.bounceX();
				if (overlapL < overlapR)
					ball.x = b.left() - ball.radius * 2;
				else
					ball.x = b.right();
			}
			else {
				ball.bounceY();
				if (overlapT < overlapB)
					ball.y = b.top() - ball.radius * 2;
				else
					ball.y = b.bottom();
			}

			int chance = rand() % 100;
			if (chance < 20) {
				int type = rand() % 2;
				powerUps.push_back(PowerUp(b.x, b.y, type));
			}

			break;
		}
	}

	void powerupCollision(Slider& slider, Ball& ball, vector<PowerUp>& powerUps,
		float& sliderTimer, float& ballTimer,
		bool& sliderActive, bool& ballActive) {
		for (auto& p : powerUps) {
			if (!p.isActive || p.isCollected) continue;

			if (overlap_Edges(p.left(), p.right(), p.top(), p.bottom(),
				slider.left(), slider.right(), slider.top(), slider.bottom())) {
				p.isCollected = true;
				p.isActive = false;

				if (p.type == 0) {
					if (!sliderActive)
						slider.width += 40.0f;
					sliderTimer = 10.0f;
					sliderActive = true;
				}
				else if (p.type == 1) {
					if (!ballActive) {
						ball.speed -= 4.0f;
						float angle = atan2(ball.vx, -ball.vy);
						ball.setDirection(angle);
					}
					ballTimer = 10.0f;
					ballActive = true;
				}
			}
			else if (p.bottom() >= slider.top() + 40.0f) {
				p.isActive = false;
			}
		}
	}

	bool allDestroyed(const vector<Brick>& bricks) {
		for (auto& b : bricks)
			if (!b.isDestroyed) return false;
		return true;
	}
};