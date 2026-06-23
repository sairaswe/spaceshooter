#include <SFML/Graphics.hpp>
#include <string>
using namespace sf;
using namespace std;

// Unified Addons class
class Addons {
public:
    Sprite sprite; // Sprite for the addon
    Texture texture; // Texture for the addon
    float positionX; // X position of the addon
    float positionY; // Y position of the addon
    float speed; // Speed of the addon
    float timeSinceLastDrop; // Time since the last drop
    Clock clock; // Clock for timing
    string type; // Type of the addon

    // Constructor with addon type parameter
    Addons(const string& addonType, float x, float y)
        : positionX(x), positionY(y), timeSinceLastDrop(0.0f), type(addonType) {

        string texturePath;

        // Set texture path and speed based on addon type
        if (addonType == "PowerUp") {
            texturePath = "img/PNG/Power-ups/bolt_gold.png";
            speed = 300.0f;
        }
        else if (addonType == "Fire") {
            texturePath = "img/PNG/Power-ups/star_gold.png";
            speed = 100.0f;
        }
        else if (addonType == "Danger") {
            texturePath = "img/PNG/Power-ups/powerupRed_bolt.png";
            speed = 100.0f;
        }
        else if (addonType == "LivesAddon") {
            texturePath = "img/heart2.png";
            speed = 100.0f;
        }
        else {
            // Default values for unknown type
            texturePath = "img/PNG/Power-ups/bolt_gold.png";
            speed = 100.0f;
        }

        texture.loadFromFile(texturePath); // Load texture from file
        sprite.setTexture(texture); // Set texture for sprite
        sprite.setPosition(positionX, positionY); // Set position of sprite
    }

    virtual void move(float deltaTime) {
        positionY += speed * deltaTime; // Update Y position
        sprite.setPosition(positionX, positionY); // Set new position of sprite
    }
};