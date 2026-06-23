#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include <iostream>
#include "Game_Menu.h"
using namespace std;
#include "SpaceShip.h"
#include "enemy.h"
#include "Level.h"
#include "Score.h"

const char title[] = "Spaceshooter";
using namespace sf;

class Game {
public:
	Sprite background; // Game background sprite
	Texture bg_texture; // Texture for the background
	SpaceShip* p; // Pointer to the player object
	// add other game attributes
	Texture explosionTexture; // Texture for explosion effect
	Sprite explosionSprite; // Sprite for explosion effect
	
	Level* levels[3]; // Array of level pointers
	Level* currentLevel; // Pointer to the current level
	int currentLevelIndex; // Index of the current level

	Texture heartTexture; // Texture for heart icons
	Sprite hearts[3]; // Array of heart sprites
	float timeSinceLastHit; // Time since the player was last hit
	string enteredName; // Name entered by the player
	int phases[3] = { 3, 3, 6 }; // Number of phases for each level
	Clock hitClock; // Clock for tracking hit timing

	bool shake; // Flag for screen shake effect
	Clock shakeClock; // Clock for screen shake timing
	Sound firesound; // Sound for firing
	Sound monsterbeam; // Sound for monster beam
	SoundBuffer buffer; // Buffer for sound

	SoundBuffer buffer2; // Buffer for second sound
	Sound destroyed; // Sound for destruction
	SoundBuffer buffer3; // Buffer for third sound

	Texture playerShipOriginal; // Original player ship texture
	Texture playerShipUpRight; // Texture for player ship moving up-right
	Texture playerShipUpLeft; // Texture for player ship moving up-left
	Texture playerShipDownLeft; // Texture for player ship moving down-left
	Texture playerShipDownRight; // Texture for player ship moving down-right
	Texture playerShipDown; // Texture for player ship moving down
	Texture playerShipLeft; // Texture for player ship moving left
	Texture playerShipRight; // Texture for player ship moving right
	Monster* monster; // Pointer to the monster object
	bool monsterDefeated; // Flag for monster defeat
	int monsterhits; // Number of hits on the monster
	bool musicStarted; // Flag for music start

	// Cooldown variables for shooting
	float dragonShootCooldown; // Cooldown for dragon shooting
	float monsterShootCooldown; // Cooldown for monster shooting
	const float MONSTER_SHOOT_INTERVAL = 0.5f; // Interval for monster shooting
	const int MAX_DRAGON_BULLETS = 15; // Maximum number of dragon bullets
	const int MAX_MONSTER_BULLETS = 8; // Maximum number of monster bullets

	const int MENU = 0; // Menu state
	const int PLAYING = 1; // Playing state
	const int PAUSED = 2; // Paused state
	float delay; // Delay between key presses
	static const int GAME_OVER = 3; // Game over state
	const int HIGH_SCORES = 4; // High scores state
	const int INSTRUCTIONS = 5; // Instructions state
	Dragon* dragon; // Pointer to the dragon object
	sf::Clock dragonClock; // Clock for dragon timing
	int dragonhits; // Number of hits on the dragon
	Menu menu; // Menu object
	int gameState; // Current game state
	Menu pauseMenu; // Pause menu object
	sf::Font font; // Font for text
	sf::Texture gameOverBackgroundTexture; // Texture for game over background
	sf::Sprite gameOverBackgroundSprite; // Sprite for game over background


	HighScore highScore; // High score object
	string playerName; // Player's name
	Sprite background1; // First background sprite
	Sprite background2; // Second background sprite
	bool nameEntered; // Flag for name entry
	bool highScoreAdded; // Flag for high score addition
	float dragonDelay = 2.0f; // Delay for dragon appearance
	int score; // Player's score
	sf::Text levelText; // Text for level display

	Text scoreText; // Text for score display
	sf::Clock monsterClock; // Clock for monster timing
	Music music; // Music object
	Clock explosionClock; // Clock for explosion timing
	bool explode; // Flag for explosion

	const int WINDOW_WIDTH = 780;
	const int WINDOW_HEIGHT = 780;

	bool moved = false;

	int monsterWavesDefeated = 0; // Counter for defeated monster waves

	sf::RenderWindow window; // Game window
	sf::Texture backgroundTexture, playerTexture, enemyTexture, bulletTexture, bombTexture; // Textures
	sf::Sprite player, enemy, bullet, bomb; // Sprites

	Game() : highScore("assets/highscores.txt")
	{
		// Initialize the game window
		//window.create(sf::VideoMode(800, 600), title); // Create the game window
		window.setFramerateLimit(60); // Set the frame rate limit

		// Load textures
		backgroundTexture.loadFromFile("img/b.jpg"); // Load the background texture
		playerTexture.loadFromFile("img/player_ship.png"); // Load the player texture
		enemyTexture.loadFromFile("img/enemy_1.png"); // Load the enemy texture
		bulletTexture.loadFromFile("img/enemy_laser.png"); // Load the bullet texture
		bombTexture.loadFromFile("img/bomb.png"); // Load the bomb texture

		// Set textures to sprites
		background.setTexture(backgroundTexture); // Set the background texture
		player.setTexture(playerTexture); // Set the player texture
		enemy.setTexture(enemyTexture); // Set the enemy texture
		bullet.setTexture(bulletTexture); // Set the bullet texture
		bomb.setTexture(bombTexture); // Set the bomb texture

		// Set initial positions
		player.setPosition(400, 500); // Set the player's initial position
		enemy.setPosition(400, 100); // Set the enemy's initial position

		p = new SpaceShip("img/player_ship.png");
		bg_texture.loadFromFile("img/b.jpg");
		background1.setTexture(bg_texture);
		background2.setTexture(bg_texture);
		background1.setPosition(0, 0); //set first sprite at top
		background2.setPosition(0, -780); //set second sprite above first
		buffer.loadFromFile("audio/shot.wav"); //set music
		firesound.setBuffer(buffer);

		buffer2.loadFromFile("audio/beam.wav");
		monsterbeam.setBuffer(buffer2);

		buffer3.loadFromFile("audio/destroyed.wav");
		destroyed.setBuffer(buffer3);
		explosionTexture.loadFromFile("img/explosion.png");
		explosionSprite.setTexture(explosionTexture);
		playerShipOriginal.loadFromFile("img/player_ship.png");
		playerShipUpRight.loadFromFile("img/1.png");
		playerShipUpLeft.loadFromFile("img/2.png");
		playerShipDownRight.loadFromFile("img/3.png");
		playerShipDownLeft.loadFromFile("img/4.png");
		playerShipDown.loadFromFile("img/5.png");
		playerShipRight.loadFromFile("img/6.png");
		playerShipLeft.loadFromFile("img/7.png");

		// Initialize cooldowns
		dragonShootCooldown = 0.0f;
		monsterShootCooldown = 0.0f;

		// Initialize and start music
		music.openFromFile("audio/background_music.ogg");
		music.play();
		musicStarted = true;

		levels[0] = new Level(1);  // Level 1
		levels[1] = new Level(2);  // Level 2
		levels[2] = new Level(3);  // Level 3
		currentLevelIndex = 0;
		currentLevel = levels[currentLevelIndex];	
		currentLevel = levels[currentLevelIndex];	

		heartTexture.loadFromFile("img/heart.png");
		for (int i = 0; i < 3; i++) {
			hearts[i].setTexture(heartTexture);
			hearts[i].setPosition(700 - i * 50 + 20, 10);
		}
		timeSinceLastHit = 0;
		shake = false;
		gameState = MENU;
		delay = 0.2;
		pauseMenu.options[1].setString("High Scores");
		font.loadFromFile("assets/Poppins-Regular.ttf");

		score = 0;

		scoreText.setFont(font);
		scoreText.setCharacterSize(24);
		scoreText.setFillColor(Color::White);
		scoreText.setPosition(10, 10);

		levelText.setFont(font);
		levelText.setCharacterSize(24);
		levelText.setFillColor(Color::White);
		levelText.setPosition(10, 40); // Below the score

		highScore.loadHighScores();
		nameEntered = false;
		highScoreAdded = false;

		monster = new Monster(50.0f, 50.0f);
		monsterDefeated = false;
		monsterhits = 0;

		dragon = new Dragon(250.0f, 50.0f, p);
		dragonhits = 0;
		explode = false;
	}

	float generateRandomInterval() {
		return 0.5f + static_cast<float>(rand() % 150) / 100.0f;  // 0.5 - 2.0s range
	}

	bool checkIntersection(Sprite s1, Sprite s2)
	{
		float s1PositionX = s1.getPosition().x;
		float s1PositionY = s1.getPosition().y;
		float s2PositionX = s2.getPosition().x;
		float s2PositionY = s2.getPosition().y;
		float s1SizeX = s1.getTexture()->getSize().x;
		float s1SizeY = s1.getTexture()->getSize().y;
		float s2SizeX = s2.getTexture()->getSize().x;
		float s2SizeY = s2.getTexture()->getSize().y;

		if (s1PositionX < s2PositionX + s2SizeX &&
			s1PositionX + s1SizeX > s2PositionX &&
			s1PositionY < s2PositionY + s2SizeY &&
			s1PositionY + s1SizeY > s2PositionY) {
			return true;
		}
		return false;
	}

	void handleMenuSelection(int selected) {
		if (selected == 0) { // "Start Game" 
			resetGame();
			gameState = PLAYING;
		}
		else if (selected == 1) { // "Resume Game"
			gameState = PLAYING;
		}
		else if (selected == 2) { // "High Scores"
			gameState = HIGH_SCORES;
		}
		else if (selected == 3) { // "Instructions"
			gameState = INSTRUCTIONS;
		}
		else if (selected == 4) { // "Exit"
			window.close();
			return;
		}
	}

	void handlePauseMenuSelection(int selected) {
		if (selected == 0) { // "Resume"
			gameState = PLAYING;
		}
		else if (selected == 1) { // "High Scores"
			gameState = HIGH_SCORES;
		}
		else if (selected == 2) { // "Quit"
			resetGame();
			gameState = MENU;
		}
	}

	void resetGame() {
		// Reset player
		delete p;
		p = new SpaceShip("img/player_ship.png");

		// Reset levels
		for (int i = 0; i < 3; i++) {
			delete levels[i];
			levels[i] = new Level(i + 1);
		}
		currentLevelIndex = 0;
		currentLevel = levels[currentLevelIndex];

		// Reset monsters
		delete monster;
		monster = new Monster(50.0f, 50.0f);
		monsterDefeated = false;
		monsterhits = 0;

		delete dragon;
		dragon = new Dragon(250.0f, 50.0f, p);
		dragonhits = 0;

		// Reset game state variables
		score = 0;
		timeSinceLastHit = 0;
		shake = false;
		explode = false;
		nameEntered = false;
		highScoreAdded = false;
		musicStarted = false;
		monsterWavesDefeated = 0;

		// Reset cooldowns
		dragonShootCooldown = 0.0f;
		monsterShootCooldown = 0.0f;

		// Reset clocks
		hitClock.restart();
		shakeClock.restart();
		explosionClock.restart();
		dragonClock.restart();
		monsterClock.restart();

		// Reset player name for new game
		playerName = "";
		enteredName = "";

		// Restart music if it was playing
		if (!musicStarted) {
			music.play();
			musicStarted = true;
		}

		// Reset hearts display
		for (int i = 0; i < 3; i++) {
			hearts[i].setTexture(heartTexture);
			hearts[i].setPosition(700 - i * 50 + 20, 10);
		}

		// Reset score display
		scoreText.setString("Score: 0");
		scoreText.setPosition(10, 10);
	}

	void handleMonsterCollisions() {
		if (monster->isOnScreen && !monsterDefeated) {
			// Check player bullets hitting monster
			for (int j = 0; j < p->bullet->fireCount; j++) {
				if (checkIntersection(p->bullet->fireSprites[j], monster->sprite)) {
					monsterhits++;
					score = score + 5;
					if (monsterhits >= 8) {
						monsterDefeated = true;
						monster->isOnScreen = false;
						monsterhits = 0;
						monster->fireCount = 0; // Clear all monster bullets when defeated
					}
					// Remove the bullet that hit
					for (int k = j; k < p->bullet->fireCount - 1; k++) {
						p->bullet->fireSprites[k] = p->bullet->fireSprites[k + 1];
					}
					p->bullet->fireCount--;
					j--;
				}
			}

			// Check monster colliding with player
			if (checkIntersection(p->sprite, monster->sprite)) {
				if (timeSinceLastHit > 0.5) {
					destroyed.play();
					p->decreaseLives();
					shake = 1;
					shakeClock.restart();
					std::cout << "Lives: " << p->getLives() << std::endl;
					timeSinceLastHit = 0;
				}
			}

			// Check monster bullets hitting player
			for (int i = 0; i < monster->fireCount; i++) {
				if (checkIntersection(p->sprite, (monster->fireSprites[i]))) {
					if (timeSinceLastHit > 1) {
						destroyed.play();
						p->decreaseLives();
						shake = 1;
						shakeClock.restart();
						std::cout << "Lives: " << p->getLives() << std::endl;
						timeSinceLastHit = 0;
					}
				}
			}
		}
	}

	void handleDragonCollisions() {
		if (dragon->isOnScreen) {
			// Check dragon beam hitting player
			for (int i = 0; i < dragon->fireCount; i++) {
				if (checkIntersection(p->sprite, (dragon->fireSprites[i]))) {
					if (timeSinceLastHit > 0.5) {
						destroyed.play();
						p->decreaseLives();
						shake = 1;
						shakeClock.restart();
						std::cout << "Lives: " << p->getLives() << std::endl;
						timeSinceLastHit = 0;
					}
				}
			}

			// Check player bullets hitting dragon
			for (int j = 0; j < p->bullet->fireCount; j++) {
				if (checkIntersection(p->bullet->fireSprites[j], dragon->sprite)) {
					dragonhits++;
					score = score + 10;
					if (dragonhits >= 5) {
						dragon->isOnScreen = false;
						monster->isOnScreen = false;
						dragonhits = 0;
						dragon->fireCount = 0; // Clear all dragon bullets when defeated
					}
					// Remove the bullet that hit
					for (int k = j; k < p->bullet->fireCount - 1; k++) {
						p->bullet->fireSprites[k] = p->bullet->fireSprites[k + 1];
					}
					p->bullet->fireCount--;
					j--;
				}
			}
		}
	}

	void handleRegularEnemyCollisions() {
		for (int i = 0; i < currentLevel->enemyCount; i++) {
			if (!monster->isOnScreen && currentLevel->showEnemies == true && currentLevel->enemies[i]->isAlive) {
				// Check player bullets hitting enemy
				for (int j = 0; j < p->bullet->fireCount; j++) {
					if (checkIntersection(p->bullet->fireSprites[j], currentLevel->enemies[i]->sprite)) {
						// Delete the bomb if enemy dies
						if (currentLevel->enemies[i]->bomb != nullptr) {
							delete currentLevel->enemies[i]->bomb;
							currentLevel->enemies[i]->bomb = nullptr;
						}
						int earnedScore = currentLevel->enemies[i]->score;
						currentLevel->removeEnemy(i);
						score += earnedScore;
						if (!checkIntersection(p->bullet->fireSprites[j], p->sprite)) {
							for (int k = j; k < p->bullet->fireCount - 1; k++) {
								p->bullet->fireSprites[k] = p->bullet->fireSprites[k + 1];
							}
							p->bullet->fireCount--;
							j--;
						}
						break;
					}
				}

				// Check enemy bombs hitting player
				if (currentLevel->enemies[i]->bomb != nullptr && currentLevel->showEnemies) {
					if (checkIntersection(currentLevel->enemies[i]->bomb->sprite, p->sprite)) {
						if (timeSinceLastHit > 0.5) {
							explosionClock.restart();
							hitClock.restart();
							shake = 1;
							shakeClock.restart();
							std::cout << "Lives: " << p->getLives() << std::endl;
							timeSinceLastHit = 0;
						}
						delete currentLevel->enemies[i]->bomb;
						currentLevel->enemies[i]->bomb = nullptr;
					}
				}

				// Check enemy colliding with player
				if (currentLevel->showEnemies && currentLevel->enemies[i]->isAlive) {
					if (checkIntersection(p->sprite, currentLevel->enemies[i]->sprite)) {
						if (timeSinceLastHit > 0.5) {
							destroyed.play();
							p->decreaseLives();
							shake = 1;
							shakeClock.restart();
							std::cout << "Lives: " << p->getLives() << std::endl;
							timeSinceLastHit = 0;
						}
					}
				}
			}
		}
	}

	void checkCollisions() {
		handleRegularEnemyCollisions();
		handleMonsterCollisions();
		handleDragonCollisions();
	}

	void checkAddonCollisions() {
		for (int i = 0; i < p->addonCount; i++) {
			if (checkIntersection(p->sprite, p->addons[i]->sprite)) {
				if (p->addons[i]->type == "PowerUp") {
					p->powerUp = true;
					p->invulnerable = true;
					p->powerUpClock.restart();
				}
				else if (p->addons[i]->type == "Fire") {
					p->fireAdd = true;
					p->fireAddClock.restart();
				}
				else if (p->addons[i]->type == "Danger")
				{
					if (timeSinceLastHit > 0.5) {
						p->decreaseLives();
						shake = 1;
						shakeClock.restart();
						std::cout << "Lives: " << p->getLives() << std::endl;
						timeSinceLastHit = 0;
					}
				}
				else if (p->addons[i]->type == "LivesAddon")
				{
					if (p->getLives() < 3)
						p->increaseLives();
				}

				// Remove addon from array
				for (int j = i; j < p->addonCount - 1; j++) {
					p->addons[j] = p->addons[j + 1];
				}
				p->addonCount--;
				i--;
			}
		}
	}

	void nextLevel() {
		currentLevelIndex++;
		if (currentLevelIndex < 3) {
			currentLevel = levels[currentLevelIndex];
			// Reset monster state for new level
			monsterDefeated = false;
			monster->isOnScreen = false;
		}
		else {
			gameState = GAME_OVER;
		}
	}

	string getUserName(sf::RenderWindow& window)
	{
		sf::Texture backgroundTexture;
		backgroundTexture.loadFromFile("img/menu.jpg");

		// create background sprite
		sf::Sprite background(backgroundTexture);
		// draw background
		std::string name;
		sf::Font font;
		font.loadFromFile("assets/Poppins-Regular.ttf");
		sf::Text text("", font);
		text.setCharacterSize(56);
		text.setFillColor(sf::Color::White);
		text.setPosition(100, 250);
		gameOverBackgroundTexture.loadFromFile("img/background.PNG");
		gameOverBackgroundSprite.setTexture(gameOverBackgroundTexture);
		sf::Vector2u windowSize = window.getSize();
		sf::Vector2u textureSize = gameOverBackgroundTexture.getSize();
		gameOverBackgroundSprite.setScale(
			float(windowSize.x) / textureSize.x,
			float(windowSize.y) / textureSize.y
		);
		while (window.isOpen())
		{
			sf::Event event;
			while (window.pollEvent(event))
			{
				if (event.type == sf::Event::Closed)
					window.close();
				if (event.type == sf::Event::TextEntered)
				{
					if (event.text.unicode == '\b' && name.size() > 0)
						name.erase(name.size() - 1, 1);
					else if (event.text.unicode < 128 && event.text.unicode != '\b')
						name += static_cast<char>(event.text.unicode);
				}
				if (event.type == sf::Event::KeyPressed)
				{
					if (event.key.code == sf::Keyboard::Enter)
					{
						return name;
					}
				}
			}
			text.setString("Enter username: ""\n" "\t" + name);
			window.clear();
			window.draw(background);

			window.draw(text);
			window.display();
		}
		return name;
	}


	void Instructions(RenderWindow& window)
	{
		Texture backgroundTexture;
		if (!backgroundTexture.loadFromFile("img/menu.jpg")) {
			// Handle error
		}

		// Create background sprite
		Sprite background(backgroundTexture);

		// Load font
		Font font;
		if (!font.loadFromFile("assets/Poppins-Regular.ttf")) {
			// Handle error
		}

		// Set up text
		sf::Text text("", font);
		text.setCharacterSize(20);
		text.setFillColor(sf::Color::White);
		text.setPosition(20, 10);

		string instructions =
			"Control a spaceship in a wrap-around galaxy and destroy enemy ships:\n"
			"Invaders, Monsters, and Dragons.\n"
			"Move in all directions and fire bullets automatically.\n"
			"\n"
			"Add-Ons drop randomly:\n"
			"- Power-Up: 5s invincibility + 7-direction fire\n"
			"- Fire: Destroys multiple enemies\n"
			"- Danger: Avoid for bonus points (can't destroy)\n"
			"- Life: +1 life\n"
			"\n"
			"You start with 3 lives. Collisions or enemy bombs cost a life\n"
			"(unless powered up).\n"
			"\n"
			"Enemies:\n"
			"- Invaders (Alpha, Beta, Gamma): Drop bombs at different speeds\n"
			"- Monster: Slides left/right, fires beam every 2s (Dodge = +40)\n"
			"- Dragon: Fires in 3 directions based on your zone (Dodge = +50)\n"
			"\n"
			"Levels:\n"
			"3 levels with 3 phases each. Enemies get faster as you progress.\n"
			"Score points by shooting enemies and dodging their attacks.\n"
			"\n\n\n\n\n\n\n"
			"\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\tHave fun.";

		text.setString(instructions);

		while (window.isOpen()) {
			sf::Event event;
			while (window.pollEvent(event)) {
				if (event.type == sf::Event::Closed) {
					window.close();
					return;  // Exit the function if window is closed
				}
				if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
					return;  // Return to the menu if Escape is pressed
				}
			}

			window.clear();
			window.draw(background);
			window.draw(text);
			window.display();
		}
	}



	void start_game() {
		srand(time(0));
		RenderWindow window(VideoMode(780, 780), title);
		Clock clock;
		Clock clock2;
		float timer = 0;

		while (window.isOpen()) {
			float time = clock.getElapsedTime().asSeconds();
			clock.restart();
			timer += time;

			Event e;
			while (window.pollEvent(e)) {
				if (e.type == Event::Closed)
					window.close();
			}

			if (gameState == MENU) {
				// Handle menu navigation with keyboard
				if (clock2.getElapsedTime().asSeconds() > delay) {
					if (Keyboard::isKeyPressed(Keyboard::Up)) {
						menu.moveUp();
						clock2.restart();
					}
					if (Keyboard::isKeyPressed(Keyboard::Down)) {
						menu.moveDown();
						clock2.restart();
					}
				}

				// Handle menu selection with keyboard
				if (Keyboard::isKeyPressed(Keyboard::Return)) {
					int selected = menu.select();
					if (selected == 0) { // Start Game
						resetGame();
						gameState = PLAYING;
					}
					else if (selected == 1) { // Resume (disabled in main menu)
						// No action - resume shouldn't be available in main menu
					}
					else if (selected == 2) { // High Scores
						gameState = HIGH_SCORES;
					}
					else if (selected == 3) { // Instructions
						gameState = INSTRUCTIONS;
					}
					else if (selected == 4) { // Exit
						window.close();
						return; // Ensure immediate exit
					}
				}
			}

			if (gameState == PLAYING && nameEntered == false) {
				playerName = getUserName(window);
				nameEntered = true;
			}
			else if (gameState == PLAYING && nameEntered == true) {
				// Player movement controls
				if (Keyboard::isKeyPressed(Keyboard::Left)) { p->move("l"); moved = true; }
				if (Keyboard::isKeyPressed(Keyboard::Right)) { p->move("r"); moved = true; }
				if (Keyboard::isKeyPressed(Keyboard::Up)) { p->move("u"); moved = true; }
				if (Keyboard::isKeyPressed(Keyboard::Down)) { p->move("d"); moved = true; }

				if (moved)
					p->sprite.setTexture(playerShipOriginal);

				// Diagonal movement
				if (Keyboard::isKeyPressed(Keyboard::Down) && Keyboard::isKeyPressed(Keyboard::Right)) {
					p->sprite.setTexture(playerShipOriginal);
					p->move("dr");
				}
				else if (Keyboard::isKeyPressed(Keyboard::Down) && Keyboard::isKeyPressed(Keyboard::Left)) {
					p->sprite.setTexture(playerShipOriginal);
					p->move("dl");
				}

				// Pause game
				if (Keyboard::isKeyPressed(Keyboard::Escape)) {
					gameState = PAUSED;
				}

				// Game over check
				if (p->getLives() == 0) {
					gameState = GAME_OVER;
				}

				// Reset to default ship texture when no keys pressed
				if (!Keyboard::isKeyPressed(Keyboard::Left) &&
					!Keyboard::isKeyPressed(Keyboard::Right) &&
					!Keyboard::isKeyPressed(Keyboard::Up) &&
					!Keyboard::isKeyPressed(Keyboard::Down)) {
					p->sprite.setTexture(playerShipOriginal);
				}

				// Level progression logic
				bool allEnemiesDefeated = true;
				for (int i = 0; i < currentLevel->enemyCount; i++) {
					if (currentLevel->enemies[i]->isAlive) {
						allEnemiesDefeated = false;
						break;
					}
				}

				if (allEnemiesDefeated) {
					int maxPhases = (currentLevelIndex == 2) ? 6 : 3;
					if (currentLevel->phase < maxPhases) {
						currentLevel->nextPhase();
					}
					else {
						nextLevel();
					}
				}

				// Game update logic
				float deltaTime = clock.restart().asSeconds();
				if (timeSinceLastHit < 0.5f) {
					timeSinceLastHit += deltaTime;
				}

				if (!monster->isOnScreen && currentLevel->showEnemies) {
					currentLevel->updateEnemies(deltaTime);
				}

				// Bomb movement and collision
				for (int i = 0; i < currentLevel->enemyCount; i++) {
					if (currentLevel->enemies[i]->bomb != nullptr) {
						currentLevel->enemies[i]->bomb->move(deltaTime);
						if (currentLevel->enemies[i]->bomb->position.y > 780) {
							delete currentLevel->enemies[i]->bomb;
							currentLevel->enemies[i]->bomb = nullptr;
						}
					}
				}

				p->wrapAround();
				p->dropAddons();
				checkCollisions();
				checkAddonCollisions();

				// Addon movement
				for (int i = 0; i < p->addonCount; i++) {
					p->addons[i]->move(deltaTime);
					if (p->addons[i]->positionY > WINDOW_HEIGHT) {
						for (int j = i; j < p->addonCount - 1; j++) {
							p->addons[j] = p->addons[j + 1];
						}
						p->addonCount--;
						i--;
					}
				}

				// Dragon logic
				if (monsterWavesDefeated >= 2 && !dragon->isOnScreen && currentLevel->showEnemies) {
					dragon->isOnScreen = true;
					currentLevel->showEnemies = false;
				}

				if (dragon->isOnScreen) {
					if (dragon->fireCount < MAX_DRAGON_BULLETS) {
						float posX = dragon->sprite.getPosition().x;
						float posY = dragon->sprite.getPosition().y;
						posX += dragon->sprite.getGlobalBounds().width / 2 + 20;
						posY += (dragon->sprite.getGlobalBounds().height / 2) + 100;

						float playerPosX = p->sprite.getPosition().x;
						float playerPosY = p->sprite.getPosition().y;
						float diffX = playerPosX - posX;
						float diffY = playerPosY - posY;
						float magnitude = sqrt(diffX * diffX + diffY * diffY);
						if (magnitude == 0) magnitude = 1;

						float angle = atan2(diffY, diffX) * (180 / 3.14159);
						dragon->fireTexture.loadFromFile("img/enemy_laser.png");
						dragon->fireSprites[dragon->fireCount].setTexture(dragon->fireTexture);
						dragon->fireSprites[dragon->fireCount].setPosition(posX, posY);
						dragon->fireSprites[dragon->fireCount].setRotation(angle);
						dragon->fireCount++;
					}
					dragon->firemove();
					dragon->updateFlash();
				}

				// Monster logic
				if (monster->isOnScreen) {
					if (monsterShootCooldown >= MONSTER_SHOOT_INTERVAL && monster->fireCount < MAX_MONSTER_BULLETS) {
						monster->dropBomb();
						monsterShootCooldown = 0.0f;
					}
					monster->firemove();
					monster->updateFlash();

					// Clean up off-screen bullets
					for (int i = 0; i < monster->fireCount; i++) {
						if (monster->fireSprites[i].getPosition().y > WINDOW_HEIGHT ||
							monster->fireSprites[i].getPosition().y < 0 ||
							monster->fireSprites[i].getPosition().x > WINDOW_WIDTH ||
							monster->fireSprites[i].getPosition().x < 0) {
							for (int j = i; j < monster->fireCount - 1; j++) {
								monster->fireSprites[j] = monster->fireSprites[j + 1];
							}
							monster->fireCount--;
							i--;
						}
					}
				}

				// Update cooldowns
				dragonShootCooldown += deltaTime;
				monsterShootCooldown += deltaTime;

				// Screen shake effect
				if (shake) {
					if (shakeClock.getElapsedTime().asSeconds() >= 0.2f) {
						shake = false;
						window.setView(window.getDefaultView());
					}
					else {
						int randomX = rand() % 20 - 10;
						int randomY = rand() % 20 - 10;
						sf::View view;
						view.setCenter(400 + randomX, 400 + randomY);
						view.setSize(800, 800);
						window.setView(view);
					}
				}

				// Fire direction logic
				std::string fireDirection = "u";
				bool up = Keyboard::isKeyPressed(Keyboard::Up) || Keyboard::isKeyPressed(Keyboard::W);
				bool down = Keyboard::isKeyPressed(Keyboard::Down) || Keyboard::isKeyPressed(Keyboard::S);
				bool left = Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::A);
				bool right = Keyboard::isKeyPressed(Keyboard::Right) || Keyboard::isKeyPressed(Keyboard::D);

				if (up && right) fireDirection = "ur";
				else if (up && left) fireDirection = "ul";
				else if (down && right) fireDirection = "dr";
				else if (down && left) fireDirection = "dl";
				else if (up) fireDirection = "u";
				else if (down) fireDirection = "d";
				else if (left) fireDirection = "l";
				else if (right) fireDirection = "r";

				// Damage effects
				if (timeSinceLastHit < 0.1 && p->getLives() < 3) {
					p->sprite.setTexture(explosionTexture);
					destroyed.play();
				}

				if (timeSinceLastHit == 0.1) {
					p->sprite.setTexture(playerShipOriginal);
				}

				// Power-up timers
				if (p->powerUp) {
					if (p->powerUpClock.getElapsedTime().asSeconds() >= 5) {
						p->powerUp = false;
						p->invulnerable = false;
					}
					p->bullet->firePowerUp(time, p->sprite, 0.6);
					p->bullet->firemovePowerUp(0.5);
				}
				else if (p->fireAdd) {
					if (p->fireAddClock.getElapsedTime().asSeconds() >= 5) {
						p->fireAdd = false;
					}
					p->bullet->fireAddEffect(time, p->sprite, fireDirection);
					p->bullet->firemove();
				}
				else {
					p->bullet->fire(time, p->sprite, fireDirection);
					p->bullet->firemove();
				}

				// Update UI
				scoreText.setString("Score: " + to_string(score));
				levelText.setString("Level: " + to_string(currentLevelIndex + 1) + " - Phase: " + to_string(currentLevel->phase + 1));

				// Monster appearance logic
				int finalPhase = (currentLevelIndex == 2) ? 6 : 3;
				if (currentLevel->phase == finalPhase && !monsterDefeated) {
					monster->isOnScreen = true;
					currentLevel->showEnemies = false;
				}

				if (monsterDefeated && currentLevelIndex < 3) {
					currentLevel->nextPhase();
					monsterDefeated = false;
					currentLevel->showEnemies = true;
					monsterWavesDefeated++;
				}

				if (monster->isOnScreen) {
					monster->move(0.015);
					currentLevel->showEnemies = false;
				}

				// Enemy movement
				for (int i = 0; i < currentLevel->enemyCount; i++) {
					if (!monster->isOnScreen) {
						currentLevel->enemies[i]->move(deltaTime);
					}
				}
			}
			else if (gameState == PAUSED) {
				// Pause menu navigation
				pauseMenu.options[0].setString("Resume");
				pauseMenu.options[2].setString("Quit");

				if (clock2.getElapsedTime().asSeconds() > delay) {
					if (Keyboard::isKeyPressed(Keyboard::Up)) {
						pauseMenu.moveUp();
						clock2.restart();
					}
					if (Keyboard::isKeyPressed(Keyboard::Down)) {
						pauseMenu.moveDown();
						clock2.restart();
					}
				}

				// Pause menu selection
				if (Keyboard::isKeyPressed(Keyboard::Return)) {
					int selected = pauseMenu.select();
					if (selected == 0) { // Resume
						gameState = PLAYING;
					}
					else if (selected == 1) { // High Scores
						gameState = HIGH_SCORES;
					}
					else if (selected == 2) { // Quit
						window.close();
						return;
					}
				}
			}

			// Rendering
			window.clear(Color::Black);

			if (gameState == MENU) {
				menu.draw(window);
			}
			else if (gameState == PLAYING) {
				// Scrolling background
				float bgSpeed = 100;
				background1.move(0, bgSpeed * time);
				background2.move(0, bgSpeed * time);

				if (background1.getPosition().y > 780) background1.setPosition(0, -780);
				if (background2.getPosition().y > 780) background2.setPosition(0, -780);

				window.draw(background1);
				window.draw(background2);

				// Draw player
				window.draw(p->sprite);

				// Draw bullets
				for (int i = 0; i < p->bullet->fireCount; i++) {
					window.draw(p->bullet->fireSprites[i]);
					firesound.play();
				}

				// Draw monster
				if (monster->isOnScreen) {
					if (monster->isFlashing) {
						monster->sprite.setColor(sf::Color::Red);
					}
					else {
						monster->sprite.setColor(sf::Color::White);
					}
					window.draw(monster->sprite);
					for (int i = 0; i < monster->fireCount; i++) {
						window.draw(monster->fireSprites[i]);
					}
				}
				else {
					// Draw enemies
					for (int i = 0; i < currentLevel->enemyCount; i++) {
						if (currentLevel->enemies[i]->isAlive && currentLevel->showEnemies == 1)
							window.draw(currentLevel->enemies[i]->sprite);
						if (currentLevel->enemies[i]->bomb != nullptr && currentLevel->showEnemies == 1) {
							window.draw(currentLevel->enemies[i]->bomb->sprite);
						}
					}
				}

				// Draw lives
				for (int i = 0; i < p->getLives(); i++) {
					hearts[i].setScale(0.75, 0.75);
					window.draw(hearts[i]);
				}

				// Draw addons
				for (int i = 0; i < p->addonCount; i++) {
					window.draw(p->addons[i]->sprite);
				}

				// Draw UI
				window.draw(scoreText);
				window.draw(levelText);

				// Draw badge if player is in top 3
				if (!playerName.empty()) {
					int playerPosition = highScore.getPlayerPosition(playerName);
					if (playerPosition >= 1 && playerPosition <= 3) {
						sf::Sprite badgeSprite;
						switch (playerPosition - 1) {
						case 0: badgeSprite = highScore.goldBadge.sprite; break;
						case 1: badgeSprite = highScore.silverBadge.sprite; break;
						case 2: badgeSprite = highScore.bronzeBadge.sprite; break;
						}
						badgeSprite.setPosition(15, 40);
						window.draw(badgeSprite);
					}
				}

				// Draw dragon
				if (dragon->isOnScreen) {
					if (dragon->isFlashing) {
						dragon->sprite.setColor(sf::Color::Red);
					}
					else {
						dragon->sprite.setColor(sf::Color::White);
					}
					window.draw(dragon->sprite);
					for (int i = 0; i < dragon->fireCount; i++) {
						window.draw(dragon->fireSprites[i]);
					}
				}
				else {
					for (int i = 0; i < currentLevel->enemyCount; i++) {
						currentLevel->showEnemies = true;
					}
				}
			}
			else if (gameState == PAUSED) {
				pauseMenu.draw(window);
			}
			else if (gameState == HIGH_SCORES) {
				highScore.displayHighScores(window);
				if (Keyboard::isKeyPressed(Keyboard::Escape)) {
					gameState = MENU;
				}
			}
			else if (gameState == INSTRUCTIONS) {
				Instructions(window);
				if (Keyboard::isKeyPressed(Keyboard::Escape)) {
					gameState = MENU;
				}
			}
			else if (gameState == GAME_OVER) {
				if (!playerName.empty() && !highScoreAdded && highScore.isHighScore(score)) {
					highScore.addHighScore(playerName, score);
					highScoreAdded = true;
				}

				window.clear(sf::Color::Black);
				window.draw(gameOverBackgroundSprite);

				scoreText.setCharacterSize(48);
				scoreText.setPosition(280.0f, 10.0f);
				scoreText.setFillColor(sf::Color::White);
				window.draw(scoreText);

				sf::Text restartText;
				restartText.setFont(font);
				restartText.setString("Press R to Restart or ESC for Menu");
				restartText.setCharacterSize(24);
				restartText.setFillColor(sf::Color::Yellow);
				restartText.setPosition(200.0f, 720.0f);
				window.draw(restartText);

				if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
					resetGame();
					gameState = PLAYING;
				}
				else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
					resetGame();
					gameState = MENU;
				}
			}

			window.display();
		}
	}
	void update(float deltaTime) {
		// ... existing code ...
		if (dragon->isOnScreen) {
			if (dragonClock.getElapsedTime().asSeconds() >= dragonDelay) {
				if (dragonShootCooldown >= dragon->fireCount < MAX_DRAGON_BULLETS) {
					dragon->dropBomb();
					dragonShootCooldown = 0.0f;
				}
			}
			dragon->firemove();
			dragon->updateFlash();

			// Clean up bullets that go off screen
			for (int i = 0; i < dragon->fireCount; i++) {
				if (dragon->fireSprites[i].getPosition().y > WINDOW_HEIGHT ||
					dragon->fireSprites[i].getPosition().y < 0 ||
					dragon->fireSprites[i].getPosition().x > WINDOW_WIDTH ||
					dragon->fireSprites[i].getPosition().x < 0) {
					// Remove bullet from array
					for (int j = i; j < dragon->fireCount - 1; j++) {
						dragon->fireSprites[j] = dragon->fireSprites[j + 1];
					}
					dragon->fireCount--;
					i--;
				}
			}
		}

		if (monster->isOnScreen) {
			if (monsterShootCooldown >= MONSTER_SHOOT_INTERVAL && monster->fireCount < MAX_MONSTER_BULLETS) {
				monster->dropBomb();
				monsterShootCooldown = 0.0f;
			}
			monster->firemove();
			monster->updateFlash();

			// Clean up bullets that go off screen
			for (int i = 0; i < monster->fireCount; i++) {
				if (monster->fireSprites[i].getPosition().y > WINDOW_HEIGHT ||
					monster->fireSprites[i].getPosition().y < 0 ||
					monster->fireSprites[i].getPosition().x > WINDOW_WIDTH ||
					monster->fireSprites[i].getPosition().x < 0) {
					// Remove bullet from array
					for (int j = i; j < monster->fireCount - 1; j++) {
						monster->fireSprites[j] = monster->fireSprites[j + 1];
					}
					monster->fireCount--;
					i--;
				}
			}
		}

		// Update cooldowns
		dragonShootCooldown += deltaTime;
		monsterShootCooldown += deltaTime;
		// ... existing code ...
	}
};