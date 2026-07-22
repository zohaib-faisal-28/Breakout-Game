#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include "Logic.hpp"
#include<ctime>

const int BRICKS_ROWS = 5;
const int BRICKS_COLS = 10;

enum class GameState { READY, PLAYING, GAME_OVER, WIN };

class GameData {
public:
	Slider slider;
	Ball ball;
	vector<Brick> bricks;
	vector<PowerUp> powerUps;
	Collisions collide;
	GameState state;

	float sliderTimer = 0.0f;
	float ballTimer = 0.0f;
	bool sliderActive = false;
	bool ballActive = false;

	int lives = 3;
	int score = 0;

	GameData() : slider(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 50.0f),ball(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 70.0f),collide(), state(GameState::READY) {}

	void reset() {
		slider = Slider(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 50.0f);
		ball = Ball(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 70.0f);
		lives = 3;
		score = 0;
		state = GameState::READY;
		sliderTimer = 0.0f;
		ballTimer = 0.0f;
		sliderActive = false;
		ballActive = false;
		slider.width = 120.0f;

		bricks.clear();
		powerUps.clear();

		float gridWidth = BRICKS_COLS * (BRICKS_WIDTH + 5.0f) - 5.0f;
		float startX = (WINDOW_WIDTH - gridWidth) / 2.0f;

		for (int row = 0; row < BRICKS_ROWS; row++) {
			for (int col = 0; col < BRICKS_COLS; col++) {
				float bx = startX + col * (BRICKS_WIDTH + 5.0f);
				float by = row * (BRICKS_HEIGHT + 5.0f) + 60.0f;
				bricks.push_back(Brick(bx, by));
			}
		}
	}

	void resetBall() {
		ball = Ball(slider.centerX(), slider.top() - 22.0f);
		powerUps.clear();
		sliderTimer = 0.0f;
		ballTimer = 0.0f;
		sliderActive = false;
		ballActive = false;
		slider.width = 120.0f;
		ball.speed = ball.originalSpeed;
		state = GameState::READY;

	}
};

void drawBall(sf::RenderWindow& window, Ball& ball) {
	sf::CircleShape circle(ball.radius);
	circle.setPosition({ ball.x, ball.y });
	circle.setFillColor(sf::Color(255, 248, 235));
	circle.setOutlineThickness(2.0f);
	circle.setOutlineColor(sf::Color::Black);
	window.draw(circle);
}

void drawBricks(sf::RenderWindow& window, vector<Brick>& bricks, sf::Texture& brickTexture) {
	sf::Sprite rect(brickTexture);

	sf::Vector2u texSize = brickTexture.getSize();
	float scaleX = BRICKS_WIDTH / (float)texSize.x;
	float scaleY = BRICKS_HEIGHT / (float)texSize.y;
	rect.setScale({ scaleX, scaleY });

	for (auto& b : bricks) {
		if (b.isDestroyed) continue;
		rect.setPosition({ b.x + 1.0f, b.y + 1.0f });
		window.draw(rect);
	}
}

void drawSlider(sf::RenderWindow& window, Slider& slider) {
	sf::RectangleShape rect;
	rect.setSize({ slider.width, slider.height });
	rect.setPosition({ slider.x, slider.y });
	rect.setFillColor(sf::Color(55, 190, 255));
	rect.setOutlineThickness(1.5f);
	rect.setOutlineColor(sf::Color(255, 255, 255, 120));
	window.draw(rect);

	sf::RectangleShape strip;
	strip.setSize({ slider.width, 3.0f });
	strip.setPosition({ slider.x, slider.y });
	strip.setFillColor(sf::Color(255, 0, 0));
	window.draw(strip);
}

void drawCosmetics(sf::RenderWindow& window, sf::Font& font, int& score, int lives, sf::Texture& heartTexture) {
	sf::Text Score(font, "SCORE  " + to_string(score), 18);
	Score.setFillColor(sf::Color::White);
	Score.setOutlineColor(sf::Color::Black);
	Score.setPosition({ 10.f, 10.f });
	window.draw(Score);

	sf::Sprite heart(heartTexture);
	heart.setScale({ 0.05f, 0.05f });

	for (int i = 0; i < lives; i++) {
		heart.setPosition({ WINDOW_WIDTH - (i + 1) * 35.f, 10.f });
		window.draw(heart);
	}
}

void drawPowerUps(sf::RenderWindow& window, vector<PowerUp>& powerUps) {
	for (auto& p : powerUps) {
		if (!p.isActive || p.isCollected) continue;

		sf::RectangleShape rect({ 60.0f, 20.0f });
		rect.setPosition({ p.x, p.y });

		if (p.type == 0) rect.setFillColor(sf::Color(0, 255, 100));
		if (p.type == 1) rect.setFillColor(sf::Color(255, 200, 0));

		rect.setOutlineThickness(1.0f);
		rect.setOutlineColor(sf::Color::White);
		window.draw(rect);
	}
}

void drawOverlay(sf::RenderWindow& window, const sf::Font& font,const string& title, const string& sub) {
	sf::RectangleShape dim({ (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
	dim.setFillColor(sf::Color(0, 0, 0, 160));
	window.draw(dim);

	sf::Text t1(font, title, 48);
	t1.setFillColor(sf::Color::White);
	sf::FloatRect b1 = t1.getLocalBounds();
	t1.setOrigin({ b1.size.x / 2.f, b1.size.y / 2.f });
	t1.setPosition({ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f - 40.f });
	window.draw(t1);

	sf::Text t2(font, sub, 20);
	t2.setFillColor(sf::Color(180, 180, 180));
	sf::FloatRect b2 = t2.getLocalBounds();
	t2.setOrigin({ b2.size.x / 2.f, b2.size.y / 2.f });
	t2.setPosition({ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f + 20.f });
	window.draw(t2);
}

int main() {
	srand(time(0));

	sf::RenderWindow window(sf::VideoMode({(unsigned)WINDOW_WIDTH, (unsigned)WINDOW_HEIGHT }),"Breakout", sf::Style::Titlebar | sf::Style::Close);
	window.setFramerateLimit(60);

	sf::Font font;
	if (!font.openFromFile("assets/fonts/Minecraftia-Regular.ttf"))
		std::cerr << "Warning: could not load font\n";

	sf::Texture heartTexture;
	if (!heartTexture.loadFromFile("assets/images/heart.png"))
		std::cerr << "could not load heart.png\n";

	sf::Texture brickTexture;
	if (!brickTexture.loadFromFile("assets/images/brick.png"))
		std::cerr << "could not load brick.png\n";

	sf::Texture backgroundTexture;
	if (!backgroundTexture.loadFromFile("assets/images/background.jpg"))
		std::cerr << "could not load background.jpg\n";

	sf::Sprite background(backgroundTexture);
	sf::Vector2u bgSize = backgroundTexture.getSize();
	background.setScale({(float)WINDOW_WIDTH / bgSize.x,(float)WINDOW_HEIGHT / bgSize.y});

	sf::SoundBuffer bounceBuffer;
	sf::SoundBuffer destroyBuffer;
	sf::SoundBuffer gameOverBuffer;
	sf::SoundBuffer youWinBuffer;
	sf::SoundBuffer lostLifeBuffer;

	if (!bounceBuffer.loadFromFile("assets/audios/blipSelect.wav"))
		std::cerr << "could not load blipSelect.wav\n";
	if (!destroyBuffer.loadFromFile("assets/audios/hitHurt.wav"))
		std::cerr << "could not load hitHurt.wav\n";
	if (!gameOverBuffer.loadFromFile("assets/audios/gameOver.wav"))
		std::cerr << "could not load gameOver.wav\n";
	if (!youWinBuffer.loadFromFile("assets/audios/youWin.wav"))
		std::cerr << "could not load youWin.wav\n";
	if (!lostLifeBuffer.loadFromFile("assets/audios/lostLife.wav"))
		std::cerr << "could not load lostLife.wav\n";

	sf::Sound bounce(bounceBuffer);
	sf::Sound destroy(destroyBuffer);
	sf::Sound gameOver(gameOverBuffer);
	sf::Sound youWin(youWinBuffer);
	sf::Sound lostLife(lostLifeBuffer);

	bool gameOverPlayed = false;

	GameData game;
	game.reset();

	while (window.isOpen()) {

		while (auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>())
				window.close();

			if (auto* kp = event->getIf<sf::Event::KeyPressed>()) {
				if (kp->code == sf::Keyboard::Key::Escape)
					window.close();

				if (kp->code == sf::Keyboard::Key::Space)
					if (game.state == GameState::READY) {
						game.state = GameState::PLAYING;
						game.ball.launch();
					}

				if (kp->code == sf::Keyboard::Key::R)
					if (game.state == GameState::GAME_OVER || game.state == GameState::WIN) {
						game.reset();
						gameOverPlayed = false;
					}
			}
		}

		if (game.state == GameState::READY) {
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
				game.slider.moveLeft();
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
				game.slider.moveRight();
			game.slider.clamp();

			game.ball.x = game.slider.centerX() - game.ball.radius;
			game.ball.y = game.slider.top() - game.ball.radius * 2 - 2.0f;
		}

		if (game.state == GameState::PLAYING) {
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
				game.slider.moveLeft();
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
				game.slider.moveRight();
			game.slider.clamp();

			game.ball.moveBall();

			for (auto& p : game.powerUps)
				p.isFalling();

			game.collide.powerupCollision(game.slider, game.ball, game.powerUps,game.sliderTimer, game.ballTimer, game.sliderActive, game.ballActive);

			if (game.sliderTimer > 0) {
				game.sliderTimer -= 1.0f / 60.0f;
				if (game.sliderTimer <= 0) {
					game.slider.width = 120.0f;
					game.sliderActive = false;
					game.slider.clamp();
				}
			}

			if (game.ballTimer > 0) {
				game.ballTimer -= 1.0f / 60.0f;
				if (game.ballTimer <= 0) {
					game.ball.speed = game.ball.originalSpeed;
					float angle = atan2(game.ball.vx, -game.ball.vy);
					game.ball.setDirection(angle);
					game.ballActive = false;
				}
			}

			game.collide.check_Wall_Collisions(game.ball, bounce);
			game.collide.sliderCollision(game.ball, game.slider, bounce);
			game.collide.brick_Collisions(game.ball, game.bricks, game.score, destroy, game.powerUps);

			if (game.ball.bottom() >= WINDOW_HEIGHT) {
				game.lives--;
				lostLife.play();
				if (game.lives <= 0) {
					game.state = GameState::GAME_OVER;
					if (!gameOverPlayed) {
						gameOver.play();
						gameOverPlayed = true;
					}
				}
				else
					game.resetBall();
			}

			if (game.collide.allDestroyed(game.bricks)) {
				game.state = GameState::WIN;
				youWin.play();
			}
		}

		window.clear(sf::Color(18, 18, 28));
		window.draw(background);
		drawBricks(window, game.bricks, brickTexture);
		drawSlider(window, game.slider);
		drawBall(window, game.ball);
		drawCosmetics(window, font, game.score, game.lives, heartTexture);
		drawPowerUps(window, game.powerUps);

		if (game.state == GameState::READY)
			drawOverlay(window, font, "BREAKOUT", "Press SPACE to launch");
		if (game.state == GameState::GAME_OVER)
			drawOverlay(window, font, "GAME OVER", "Press R to restart");
		if (game.state == GameState::WIN)
			drawOverlay(window, font, "YOU WIN!", "Press R to play again");

		window.display();
	}

	return 0;
}