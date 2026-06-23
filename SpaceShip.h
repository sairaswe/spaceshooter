#include <ctime>
#include <SFML/Graphics.hpp>
#include <string>
#include "Bullet.h"
#include "AddOn.h"
#include "Movement.h"
using namespace sf;

// Class definition for the Player
class SpaceShip {
public:
	Texture tex;
	Sprite sprite;
	float speed = 0.5;
	int x, y;
	Bullet* bullet;
	Addons* addons[100];
	int addonCount;
	float timeSinceLastDrop;
	bool powerUp;
	Clock powerUpClock;
	bool invulnerable;
	bool fireAdd;
	Clock fireAddClock;
	int initialLives = 3;
	int lives;
	SpaceShip(const std::string& texturePath) {
		// Load texture
		tex.loadFromFile(texturePath); // Load the player texture
		sprite.setTexture(tex); // Set the texture to the sprite
		x = 340; y = 700;
		sprite.setPosition(x, y);
		bullet = new Bullet();
		addonCount = 0;
		timeSinceLastDrop = 30.0f;
		powerUp = false;
		invulnerable = false;
		fireAdd = false;
		lives = initialLives;
	}
	void resetPosition()
	{
		sprite.setPosition(340, 700);
	}
	float getTimeSinceLastDrop() {
		static std::clock_t lastDropTime = std::clock();
		std::clock_t currentTime = std::clock();
		float deltaTime = static_cast<float>(currentTime - lastDropTime) / CLOCKS_PER_SEC;
		lastDropTime = currentTime;
		return deltaTime;
	}
	void dropAddons() {
		static float timeSinceLastDrop = 0.0f;
		static const float dropInterval = 10.0f; // Drop interval in seconds
		// Get time since last drop
		float deltaTime = getTimeSinceLastDrop();
		timeSinceLastDrop += deltaTime;
		if (timeSinceLastDrop >= dropInterval) { // Drop every 10 seconds
			timeSinceLastDrop = 0.0f;
			int randomX = rand() % 750; // Random position for addon
			int randomAddon = rand() % 4; // Random addon
			switch (randomAddon) {
			case 0:
				addons[addonCount] = new Addons("PowerUp", randomX, 0);
				break;
			case 1:
				addons[addonCount] = new Addons("Fire", randomX, 0);
				break;
			case 2:
				addons[addonCount] = new Addons("Danger", randomX, 0);
				break;
			case 3:
				addons[addonCount] = new Addons("LivesAddon", randomX, 0);
				break;
			default:
				break;
			}
			addonCount++;
		}
	}
	~SpaceShip() {
		delete bullet;
	}
	void wrapAround() {
		Movement::wrapAround(sprite);
	}
	void move(std::string s) {
		Movement::movePlayer(sprite, s, speed);
	}
	void render(RenderWindow& window) {
		window.draw(sprite); // Draw the player
	}
	void increaseLives() {
		lives++;
	}
	void decreaseLives() {
		if (lives > 0) {
			lives--;
		}
	}
	int getLives() {
		return lives;
	}
private:
	Texture texture; // Player texture
};