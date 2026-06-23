#include <fstream>
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class HighScore
{
public:
    static const int MAX_SCORES = 10;

    struct ScoreEntry {
        std::string name;
        int score;
    };

    // Badge class integrated within HighScore
    class Badge
    {
    public:
        sf::Texture texture; // Texture for the badge
        sf::Sprite sprite; // Sprite for the badge

        Badge(const std::string& textureFile)
        {
            if (!texture.loadFromFile(textureFile)) {
                std::cerr << "Error loading badge texture: " << textureFile << std::endl;
            }
            sprite.setTexture(texture); // Set texture for sprite
        }
    };

private:
    ScoreEntry highScores[MAX_SCORES];
    std::string fileName;

public:
    // Badge objects for different positions
    Badge goldBadge;
    Badge silverBadge;
    Badge bronzeBadge;
    HighScore(const std::string& file)
        : fileName(file),
        goldBadge("img/gold.png"),
        silverBadge("img/silver.png"),
        bronzeBadge("img/bronze.png")
    {
        // Initialize empty values
        for (int i = 0; i < MAX_SCORES; i++) {
            highScores[i].name = "";
            highScores[i].score = 0;
        }
        loadHighScores();
    }

    void sortScores() {
        // Sort in descending order
        for (int i = 0; i < MAX_SCORES - 1; i++) {
            for (int j = i + 1; j < MAX_SCORES; j++) {
                if (highScores[j].score > highScores[i].score) {
                    std::swap(highScores[i], highScores[j]);
                }
            }
        }
    }

    void loadHighScores()
    {
        // Reset first 5 scores
        for (int i = 0; i < 5; i++)
        {
            highScores[i].name = "";
            highScores[i].score = 0;
        }

        std::ifstream file(fileName);
        if (file.is_open())
        {
            for (int i = 0; i < 5 && !file.eof(); i++)
            {
                file >> highScores[i].name >> highScores[i].score;
            }
            file.close();
        }

        sortScores();
    }

    void saveHighScores() {
        std::ofstream file(fileName);
        if (file.is_open()) {
            for (int i = 0; i < MAX_SCORES; i++) {
                // Only write non-empty positions to the file
                if (highScores[i].name != "" || highScores[i].score != 0) {
                    file << highScores[i].name << " " << highScores[i].score << std::endl;
                }
            }
            file.close();
        }
    }

    bool isHighScore(int score) const {
        return score > highScores[MAX_SCORES - 1].score;
    }

    int getPlayerPosition(const std::string& name) const
    {
        for (int i = 0; i < MAX_SCORES; i++)
        {
            if (highScores[i].name == name)
            {
                return i + 1;
            }
        }
        return -1;
    }

    void addHighScore(const std::string& name, int score) {
        bool nameExists = false;
        for (int i = 0; i < MAX_SCORES; i++) {
            if (highScores[i].name == name) {
                nameExists = true;
                // Update score if new score is higher
                if (score > highScores[i].score) {
                    highScores[i].score = score;
                }
                break;
            }
        }

        if (!nameExists) {
            int pos = -1;
            // Find first empty position
            for (int i = 0; i < MAX_SCORES; i++) {
                if (highScores[i].name == "" && highScores[i].score == 0) {
                    pos = i;
                    break;
                }
            }

            // Add new entry
            if (pos != -1) {
                highScores[pos].name = name;
                highScores[pos].score = score;
            }
            else {
                // Replace last position if no empty slots
                highScores[MAX_SCORES - 1].name = name;
                highScores[MAX_SCORES - 1].score = score;
            }
        }

        sortScores();
        saveHighScores();
    }

    void displayHighScores(sf::RenderWindow& window) {
        sf::Texture backgroundTexture;
        if (!backgroundTexture.loadFromFile("img/scorebackground.jpg")) {
            std::cerr << "Error loading background texture" << std::endl;
        }

        sf::Sprite background(backgroundTexture);
        background.setScale(1, 2);

        sf::Font font;
        if (!font.loadFromFile("assets/Poppins-Regular.ttf")) {
            std::cerr << "Error loading font" << std::endl;
        }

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

            for (int i = 0; i < MAX_SCORES; i++) {
                // Draw appropriate badge for top 3 positions
                if (i == 0) {
                    goldBadge.sprite.setPosition(50, 0 + i * 75);
                    window.draw(goldBadge.sprite);
                }
                else if (i == 1) {
                    silverBadge.sprite.setPosition(50, 0 + i * 75);
                    window.draw(silverBadge.sprite);
                }
                else if (i == 2) {
                    bronzeBadge.sprite.setPosition(50, 0 + i * 75);
                    window.draw(bronzeBadge.sprite);
                }

                // Draw score text
                sf::Text text;
                text.setFont(font);
                if (highScores[i].name != "" || highScores[i].score != 0) {
                    text.setString(std::to_string(i + 1) + ". " + highScores[i].name + " " + std::to_string(highScores[i].score));
                }
                else {
                    text.setString(std::to_string(i + 1) + ". ?");
                }
                text.setCharacterSize(24);
                text.setFillColor(sf::Color::White);
                text.setPosition(100, 20 + i * 75);
                window.draw(text);
            }

            window.display();
        }
    }
};