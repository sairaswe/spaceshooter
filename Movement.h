#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>
using namespace sf;

class Movement {
public:
    // Movement types enum for easier identification
    enum MovementType {
        PLAYER_MOVEMENT,
        BASIC_ENEMY_MOVEMENT,
        BETA_INVADER_MOVEMENT,
        GAMMA_INVADER_MOVEMENT,
        MONSTER_MOVEMENT,
        DRAGON_MOVEMENT
    };

    // Player movement function (from SpaceShip)
    static void movePlayer(Sprite& sprite, const std::string& direction, float speed) {
        float delta_x = 0, delta_y = 0;

        if (direction == "l")
            delta_x = -1;
        else if (direction == "r")
            delta_x = 1;
        if (direction == "u")
            delta_y = -1;
        else if (direction == "d")
            delta_y = 1;
        if (direction == "dr") {
            delta_x = 1;
            delta_y = 1;
        }
        if (direction == "dl") {
            delta_x = -1;
            delta_y = 1;
        }
        if (direction == "ur") {
            delta_x = 1;
            delta_y = -1;
        }
        if (direction == "ul") {
            delta_x = -1;
            delta_y = -1;
        }

        delta_x *= speed;
        delta_y *= speed;
        sprite.move(delta_x, delta_y);
    }

    // Wrap around function for player
    static void wrapAround(Sprite& sprite) {
        float posX = sprite.getPosition().x;
        float posY = sprite.getPosition().y;

        if (posX < 0)
            posX += 780;
        else if (posX > 780)
            posX -= 780;
        if (posY < 0)
            posY += 780;
        else if (posY > 780)
            posY -= 780;

        sprite.setPosition(posX, posY);
    }

    // Basic enemy movement (from Enemy base class)
    static void moveBasicEnemy(Sprite& sprite, float& positionX, float& positionY,
        float& directionX, float& directionY, float speed,
        float deltaTime, float& timeSinceLastMove) {
        positionX += directionX * speed * deltaTime;
        positionY += directionY * speed * deltaTime;
        sprite.setPosition(positionX, positionY);

        timeSinceLastMove += deltaTime;

        if (timeSinceLastMove >= 40.0f) {
            timeSinceLastMove = 0.0f;
            directionX = -directionX;
            positionY += 1;
        }
    }

    // Beta invader movement (faster direction changes)
    static void moveBetaInvader(Sprite& sprite, float& positionX, float& positionY,
        float& directionX, float& directionY, float speed,
        float deltaTime, float& timeSinceLastMove) {
        positionX += directionX * speed * deltaTime;
        positionY += directionY * speed * deltaTime;
        sprite.setPosition(positionX, positionY);

        timeSinceLastMove += deltaTime;

        if (timeSinceLastMove >= 30.0f) {
            timeSinceLastMove = 0.0f;
            directionX = -directionX;
        }
    }

    // Gamma invader movement (fastest direction changes)
    static void moveGammaInvader(Sprite& sprite, float& positionX, float& positionY,
        float& directionX, float& directionY, float speed,
        float deltaTime, float& timeSinceLastMove) {
        positionX += directionX * speed * deltaTime;
        positionY += directionY * speed * deltaTime;
        sprite.setPosition(positionX, positionY);

        timeSinceLastMove += deltaTime;

        if (timeSinceLastMove >= 10.0f) {
            timeSinceLastMove = 0.0f;
            directionX = -directionX;
        }
    }

    // Monster movement (boundary-aware horizontal movement)
    static void moveMonster(Sprite& sprite, float& positionX, float& positionY,
        float& directionX, float& directionY, float speed,
        float deltaTime, float& timeSinceLastMove, bool isOnScreen,
        bool isFiring, float timeSinceStartedFiring) {
        if (isOnScreen) {
            if (!isFiring || timeSinceStartedFiring >= 4.0f) {
                positionX += directionX * speed * deltaTime;
                positionY += directionY * speed * deltaTime;
                sprite.setPosition(positionX, positionY);

                timeSinceLastMove += deltaTime;

                if (positionX < 0 || positionX > 500) {
                    timeSinceLastMove = 0.0f;
                    directionX = -directionX;
                }
            }
        }
    }

    // Dragon movement (similar to monster but with different bounds)
    static void moveDragon(Sprite& sprite, float& positionX, float& positionY,
        float& directionX, float& directionY, float speed,
        float deltaTime, float& timeSinceLastMove, bool isOnScreen,
        bool isFiring, float timeSinceStartedFiring) {
        if (isOnScreen) {
            if (!isFiring || timeSinceStartedFiring >= 4.0f) {
                positionX += directionX * speed * deltaTime;
                positionY += directionY * speed * deltaTime;
                sprite.setPosition(positionX, positionY);

                timeSinceLastMove += deltaTime;

                if (positionX < 0 || positionX > 500) {
                    timeSinceLastMove = 0.0f;
                    directionX = -directionX;
                }
            }
        }
    }

    // Fire/projectile movement for monsters
    static void moveMonsterFire(Sprite fireSprites[], int& fireCount, float fireSpeed, sf::Clock& mclock) {
        int j = 0;
        for (int i = 0; i < fireCount; i++) {
            float posX = fireSprites[i].getPosition().x;
            float posY = fireSprites[i].getPosition().y;

            posY += fireSpeed * mclock.getElapsedTime().asSeconds();

            fireSprites[i].setPosition(posX, posY);

            if (posX > 0 && posX < 780 && posY > 0 && posY < 780) {
                fireSprites[j] = fireSprites[i];
                j++;
            }
        }
        fireCount = j;
    }

    // Fire/projectile movement for dragons (player-tracking)
    static void moveDragonFire(Sprite fireSprites[], int& fireCount, float fireSpeed,
        Sprite& playerSprite) {
        int j = 0;
        for (int i = 0; i < fireCount; i++) {
            float posX = fireSprites[i].getPosition().x;
            float posY = fireSprites[i].getPosition().y;

            // Calculate direction towards player
            float playerPosX = playerSprite.getPosition().x;
            float playerPosY = playerSprite.getPosition().y;

            float diffX = playerPosX - posX;
            float diffY = playerPosY - posY;
            float magnitude = sqrt(diffX * diffX + diffY * diffY);

            if (magnitude == 0) magnitude = 1;  // Avoid division by zero

            float dirX = (diffX / magnitude) * fireSpeed;
            float dirY = (diffY / magnitude) * fireSpeed;

            posX += dirX;
            posY += dirY;

            fireSprites[i].setPosition(posX, posY);

            // Update rotation to face player
            float angle = atan2(diffY, diffX) * (180 / 3.14159);
            fireSprites[i].setRotation(angle);

            if (posX > 0 && posX < 780 && posY > 0 && posY < 780) {
                fireSprites[j] = fireSprites[i];
                j++;
            }
        }
        fireCount = j;
    }

    // Generic movement function that can handle different movement types
    static void moveEntity(MovementType type, Sprite& sprite, float& positionX, float& positionY,
        float& directionX, float& directionY, float speed, float deltaTime,
        float& timeSinceLastMove, bool isOnScreen = true, bool isFiring = false,
        float timeSinceStartedFiring = 0.0f) {
        switch (type) {
        case BASIC_ENEMY_MOVEMENT:
            moveBasicEnemy(sprite, positionX, positionY, directionX, directionY,
                speed, deltaTime, timeSinceLastMove);
            break;
        case BETA_INVADER_MOVEMENT:
            moveBetaInvader(sprite, positionX, positionY, directionX, directionY,
                speed, deltaTime, timeSinceLastMove);
            break;
        case GAMMA_INVADER_MOVEMENT:
            moveGammaInvader(sprite, positionX, positionY, directionX, directionY,
                speed, deltaTime, timeSinceLastMove);
            break;
        case MONSTER_MOVEMENT:
            moveMonster(sprite, positionX, positionY, directionX, directionY,
                speed, deltaTime, timeSinceLastMove, isOnScreen, isFiring, timeSinceStartedFiring);
            break;
        case DRAGON_MOVEMENT:
            moveDragon(sprite, positionX, positionY, directionX, directionY,
                speed, deltaTime, timeSinceLastMove, isOnScreen, isFiring, timeSinceStartedFiring);
            break;
        default:
            break;
        }
    }
};