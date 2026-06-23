#include <SFML/Graphics.hpp>
#include <string>
#include <cstdlib>
#include "Movement.h"
using namespace sf;
using namespace std;

class Bomb {
public:
	Sprite sprite; // Sprite for the bomb
	Texture texture; // Texture for the bomb
	Vector2f position; // Position of the bomb
	float speed; // Speed of the bomb

	Bomb(const std::string& texturePath, float x, float y, float speed)
		: position(x, y), speed(speed) {
		texture.loadFromFile(texturePath); // Load texture from file
		sprite.setTexture(texture); // Set texture for sprite
		sprite.setPosition(position); // Set position of sprite
	}

	virtual void move(float deltaTime) {
		position.y += speed * deltaTime; // Update Y position
		sprite.setPosition(position); // Set new position of sprite
	}
};

// Base class for all enemies
class Enemy { \
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	\zz\\
public:
	Sprite sprite; //sprite for the enemy
	Texture texture; //texture for the enemy
	float positionX; //X position of the enemy
	float positionY; //Y position of the enemy
	float speed; //speed of the enemy
	int score; //score value of the enemy
	bool isAlive; //flag to check if the enemy is alive
	//direction of movement
	float directionX; 
	float directionY; 
	float timeSinceLastMove; //time since the last move
	sf::Time timeInterval; //time interval for actions
	float timeSinceLastBomb; //time since the last bomb was dropped
	Bomb* bomb; //pointer to the bomb object

	Enemy() {} // Default constructor

	Enemy(const std::string& texturePath, float x, float y, float speed, int score)
		: positionX(x), positionY(y), speed(speed), score(score), directionX(0.20f), directionY(0.0f),
		timeSinceLastMove(0.0f), timeInterval(sf::seconds(1.0f)), timeSinceLastBomb(0.0f),
		bomb(nullptr) {
		texture.loadFromFile(texturePath); // Load texture from file
		sprite.setTexture(texture); // Set texture for sprite
		sprite.setPosition(positionX, positionY); // Set position of sprite
		isAlive = true; // Set enemy as alive
	}

	virtual void move(float deltaTime) {
		Movement::moveBasicEnemy(sprite, positionX, positionY, directionX, directionY,
			speed, deltaTime, timeSinceLastMove);

		timeSinceLastBomb += deltaTime;

		if (timeSinceLastMove == 0.0f) { // This happens when direction changes
			positionY += 1;
			dropBomb();
		}
	}

	virtual void dropBomb() = 0; // Pure virtual function for bomb dropping logic
};

// Class for basic invaders
class Invader : public Enemy {
public:
	sf::Clock clock1; // Clock for timing

	Invader(const std::string& texturePath, float x, float y, float speed, int score)
		: Enemy(texturePath, x, y, speed, score), clock1() {
	} // Constructor

	void dropBomb() override { // Override dropBomb function
		sf::Time elapsed = clock1.getElapsedTime(); // Get elapsed time

		if (elapsed >= timeInterval) { // Check if it's time to drop a bomb
			clock1.restart(); // Restart the clock

			int random = rand() % 4 + 1; // Generate random number
			if (isAlive) { // Check if invader is alive
				// Drop a bomb with a probability of random * 10%
				if (rand() % 100 < random * 10 && bomb == nullptr) {
					bomb = new Bomb("img/bomb.png", positionX + sprite.getGlobalBounds().width / 2,
						positionY + sprite.getGlobalBounds().height / 2 + 10,
						600.0f); // Create a new bomb
				}
			}
		}
	}
};

// Class for alpha invaders
class AlphaInvader : public Invader {
public:
	AlphaInvader(float x, float y)
		: Invader("img/enemy_1.png", x, y, 10.0f, 10) { // Constructor
		timeInterval = sf::seconds(5.0f); // Set time interval
	}
};

// Class for beta invaders
class BetaInvader : public Invader {
public:
	BetaInvader(float x, float y)
		: Invader("img/enemy_2.png", x, y, 25.0f, 20) { // Constructor
		timeInterval = sf::seconds(3.0f); // Set time interval
	}
	void move(float deltaTime) {
		Movement::moveBetaInvader(sprite, positionX, positionY, directionX, directionY,
			speed, deltaTime, timeSinceLastMove);

		timeSinceLastBomb += deltaTime;

		if (timeSinceLastMove == 0.0f) { // This happens when direction changes
			dropBomb();
		}
	}
};

// Class for gamma invaders
class GammaInvader : public Invader {
public:
	GammaInvader(float x, float y)
		: Invader("img/enemy_3.png", x, y, 35.0f, 30) { // Constructor
		timeInterval = sf::seconds(2.0f); // Set time interval
	}
	void move(float deltaTime) {
		Movement::moveGammaInvader(sprite, positionX, positionY, directionX, directionY,
			speed, deltaTime, timeSinceLastMove);

		timeSinceLastBomb += deltaTime;

		if (timeSinceLastMove == 0.0f) { // This happens when direction changes
			dropBomb();
		}
	}
};

// Class for monsters
class Monster : public Enemy {
public:
	sf::Clock mclock; // Clock for timing
	int beamCount; // Count of beams
	bool isOnScreen; // Flag to check if monster is on screen
	bool isFiring; // Flag to check if monster is firing
	Texture fireTexture; // Texture for fire
	Sprite fireSprites[100]; // Array of fire sprites
	int fireCount = 0; // Count of fires
	float fireTimer = 0.0; // Timer for fire
	float fireInterval = 0.6; // Interval between fires
	float fireSpeed = 0.3; // Speed of fire
	int i = 1; // Counter
	float timeSinceStartedFiring; // Time since firing started
	bool isFlashing; // Flag for flash effect
	sf::Clock flashClock; // Clock for flash duration

	Monster(float x, float y)
		: Enemy("img/monster1.png", x, y, 3.0f, 10), beamCount(0), isOnScreen(false), isFiring(false),
		timeSinceStartedFiring(0.0f), isFlashing(false) { // Constructor
		directionX = 10.0f; // Set direction X
		directionY = 0.0f; // Set direction Y
		fireTexture.loadFromFile("img/enemy_laser.png"); // Load fire texture
	}

	void move(float deltaTime) override {
		if (isOnScreen) {
			Movement::moveMonster(sprite, positionX, positionY, directionX, directionY,
				speed, deltaTime, timeSinceLastMove, isOnScreen, isFiring, timeSinceStartedFiring);

			if (!isFiring || timeSinceStartedFiring >= 4.0f) {
				// Movement logic is handled in Movement class
			}
			else {
				timeSinceStartedFiring += deltaTime;
			}

			sf::Time elapsed = mclock.getElapsedTime();
			if (elapsed.asSeconds() >= 6.0f) {
				dropBomb();
				mclock.restart();
			}

			if (timeSinceStartedFiring >= 4.0f) {
				isFiring = false;
				timeSinceStartedFiring = 0.0f;
			}
		}
	}

	void dropBomb() override { // Override dropBomb function
		if (fireCount >= 100) return; // Check if fire count is at maximum

		isFlashing = true; // Set flashing flag to true
		flashClock.restart(); // Restart the flash clock

		fireTexture.loadFromFile("img/enemy_laser.png"); // Load fire texture
		fireSprites[fireCount].setTexture(fireTexture); // Set texture for fire sprite

		float posX = sprite.getPosition().x; // Get X position of sprite
		float posY = sprite.getPosition().y; // Get Y position of sprite

		posX += sprite.getGlobalBounds().width / 2 - 13; // Calculate X position for fire
		posY += (sprite.getGlobalBounds().height / 2) + 70; // Calculate Y position for fire

		fireSprites[fireCount].setPosition(posX, posY); // Set position of fire sprite
		fireCount++; // Increment fire count
	}

	void updateFlash() { // Function to update flash effect
		if (isFlashing && flashClock.getElapsedTime().asSeconds() >= 0.1f) { // Check if flashing time is over
			isFlashing = false; // Set flashing flag to false
		}
	}

	void firemove() {
		Movement::moveMonsterFire(fireSprites, fireCount, fireSpeed, mclock);
	}
};

// Class for dragons
class Dragon : public Enemy {
public:
	sf::Clock dClock; // Clock for timing
	bool isOnScreen; // Flag to check if dragon is on screen
	bool isFiring; // Flag to check if dragon is firing
	Texture fireTexture; // Texture for fire
	Sprite fireSprites[100]; // Array of fire sprites
	int fireCount = 0; // Count of fires
	float fireTimer = 0.0; // Timer for fire
	float fireInterval = 0.6; // Interval between fires
	float fireSpeed = 1.0f; // Reduced bullet speed
	int i = 1; // Counter
	float timeSinceStartedFiring; // Time since firing started
	SpaceShip* Ship; // Pointer to the SpaceShip object
	bool isFlashing; // Flag for flash effect
	sf::Clock flashClock; // Clock for flash duration

	Dragon(float x, float y, SpaceShip* player) : Enemy("img/dragon.png", x, y, 3.0f, 10), isOnScreen(false), isFiring(false), timeSinceStartedFiring(0.0f), Ship(player), isFlashing(false) { // Constructor
		directionX = 10.0f; // Set direction X
		directionY = 0.0f; // Set direction Y
		fireTexture.loadFromFile("img/enemy_laser.png"); // Load fire texture
	}

	void dropBomb() override { // Override dropBomb function
		if (fireCount >= 100) return; // Check if fire count is at maximum

		isFlashing = true; // Set flashing flag to true
		flashClock.restart(); // Restart the flash clock

		float posX = sprite.getPosition().x; // Get X position of sprite
		float posY = sprite.getPosition().y; // Get Y position of sprite

		posX += sprite.getGlobalBounds().width / 2 + 20; // Calculate X position for fire
		posY += (sprite.getGlobalBounds().height / 2) + 100; // Calculate Y position for fire

		// Calculate initial direction towards player
		float playerPosX = Ship->sprite.getPosition().x;
		float playerPosY = Ship->sprite.getPosition().y;
		float diffX = playerPosX - posX;
		float diffY = playerPosY - posY;
		float magnitude = sqrt(diffX * diffX + diffY * diffY);

		if (magnitude == 0) magnitude = 1;  // Avoid division by zero

		// Set initial rotation to face player
		float angle = atan2(diffY, diffX) * (180 / 3.14159);

		fireTexture.loadFromFile("img/enemy_laser.png"); // Load fire texture
		fireSprites[fireCount].setTexture(fireTexture); // Set texture for fire sprite
		fireSprites[fireCount].setPosition(posX, posY); // Set position of fire sprite
		fireSprites[fireCount].setRotation(angle); // Set rotation of fire sprite
		fireCount++; // Increment fire count
	}

	void updateFlash() { // Function to update flash effect
		if (isFlashing && flashClock.getElapsedTime().asSeconds() >= 0.1f) { // Check if flashing time is over
			isFlashing = false; // Set flashing flag to false
		}
	}

	void firemove() { // Function to move fire
		int j = 0; // Counter
		for (int i = 0; i < fireCount; i++) { // Loop through fire sprites
			float posX = fireSprites[i].getPosition().x; // Get X position of fire sprite
			float posY = fireSprites[i].getPosition().y; // Get Y position of fire sprite

			// Calculate direction towards player
			float ShipPosX = Ship->sprite.getPosition().x;
			float ShipPosY = Ship->sprite.getPosition().y;

			float diffX = ShipPosX - posX;
			float diffY = ShipPosY - posY;
			float magnitude = sqrt(diffX * diffX + diffY * diffY);

			if (magnitude == 0) magnitude = 1;  // Avoid division by zero

			float dirX = (diffX / magnitude) * fireSpeed;
			float dirY = (diffY / magnitude) * fireSpeed;

			posX += dirX;
			posY += dirY;

			fireSprites[i].setPosition(posX, posY); // Set new position of fire sprite

			// Update rotation to face player
			float angle = atan2(diffY, diffX) * (180 / 3.14159);
			fireSprites[i].setRotation(angle); // Set rotation of fire sprite

			if (posX > 0 && posX < 780 && posY > 0 && posY < 780) { // Check if fire sprite is within bounds
				fireSprites[j] = fireSprites[i]; // Move fire sprite
				j++; // Increment counter
			}
		}
		fireCount = j; // Update fire count
	}
};
