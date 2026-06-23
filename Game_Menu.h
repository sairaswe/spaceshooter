#include <SFML/Audio.hpp>

// Class definition for the Menu
class Menu {
public:
	static const int MAX_NUMBER_OF_ITEMS = 5; // Make this public for mouse handling
	sf::Sprite background; // Sprite for the menu background
	sf::Text options[5]; // Array of text options for the menu
	sf::RectangleShape optionBoxes[5]; // Array of rectangle shapes for menu options
	int selected; // Index of the currently selected option
	sf::Font font; // Font for the menu text
	sf::Texture backgroundTexture; // Texture for the menu background

	Menu() {
		// Load textures
		backgroundTexture.loadFromFile("img/menu.jpg"); // Load menu background
		startButtonTexture.loadFromFile("img/start.png"); // Load start button
		exitButtonTexture.loadFromFile("img/start.png"); // Load exit button (using start.png as placeholder)

		// Set textures to sprites
		background.setTexture(backgroundTexture);
		startButton.setTexture(startButtonTexture);
		exitButton.setTexture(exitButtonTexture);

		// Set initial positions
		startButton.setPosition(300, 200);
		exitButton.setPosition(300, 300);

		// Load font
		font.loadFromFile("assets/Poppins-Regular.ttf"); // Load font from file
		// Set text for each menu option
		options[0].setString("Start Game"); // Option 1
		options[1].setString("Resume"); // Option 2
		options[2].setString("High Scores"); // Option 3
		options[3].setString("Instructions"); // Option 4
		options[4].setString("Exit"); // Option 5

		// Set font and character size for each menu option
		for (int i = 0; i < 5; i++) {
			options[i].setFont(font); // Set font for each option
			options[i].setCharacterSize(24); // Set character size
			options[i].setFillColor(sf::Color::White); // Set text color

			// Initialize rectangles
			optionBoxes[i].setFillColor(sf::Color::Black); // Set fill color
			optionBoxes[i].setOutlineColor(sf::Color::White); // Set outline color
			optionBoxes[i].setOutlineThickness(2); // Set outline thickness
		}

		selected = 0; // Initialize selected option
	}

	// Add method to set selected item directly
	void setSelectedItem(int index) {
		if (index >= 0 && index < MAX_NUMBER_OF_ITEMS) {
			selected = index;
		}
	}

	// Add method to get currently selected item
	int getSelectedItem() const {
		return selected;
	}

	bool isMusicOn() const {
		return true; // Music is always on
	}

	void draw(sf::RenderWindow& window) {
		// Draw background
		window.draw(background); // Draw the background sprite

		// Get window size
		unsigned int windowSizeX = window.getSize().x; // Get window width
		unsigned int windowSizeY = window.getSize().y; // Get window height
		float spacing = 20; // Spacing between options
		float boxWidth = 200; // Width of option boxes
		float boxHeight = 40; // Height of option boxes

		// Calculate total height of all boxes with spacing
		float totalHeight = (boxHeight + spacing) * 5 - spacing; // Total height of all boxes
		float startY = (windowSizeY - totalHeight) / 2; // Starting Y position for boxes

		// Draw and center menu options
		for (int i = 0; i < 5; i++) {
			// Get accurate text bounds
			sf::FloatRect textBounds = options[i].getLocalBounds(); // Get bounds of text

			// Calculate box position
			float boxX = (windowSizeX - boxWidth) / 2; // X position of box
			float boxY = startY + i * (boxHeight + spacing); // Y position of box

			// Set box position and size
			optionBoxes[i].setPosition(boxX, boxY); // Set position of box
			optionBoxes[i].setSize(sf::Vector2f(boxWidth, boxHeight)); // Set size of box

			// Calculate text position to center it in the box
			float textX = boxX + (boxWidth - textBounds.width) / 2; // X position of text
			float textY = boxY + (boxHeight - textBounds.height) / 2 - textBounds.top; // Y position of text

			// Set text position
			options[i].setPosition(textX, textY); // Set position of text

			// Highlight selected option
			if (i == selected) {
				optionBoxes[i].setFillColor(sf::Color(50, 50, 50)); // Highlight selected option
				options[i].setStyle(sf::Text::Bold); // Set text style to bold
			}
			else {
				optionBoxes[i].setFillColor(sf::Color::Black); // Set fill color for unselected options
				options[i].setStyle(sf::Text::Regular); // Set text style to regular
			}

			// Draw box first
			window.draw(optionBoxes[i]); // Draw the option box

			for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++) {
				window.draw(options[i]);
			}
		}
	}

	void moveUp() {
		// Move selection up
		if (selected > 0) {
			selected--; // Decrease selected index
		}
	}

	void moveDown() {
		// Move selection down
		if (selected < 4) {
			selected++; // Increase selected index
		}
	}

	int select() {
		return selected; // Return the selected option index
	}

	void render(sf::RenderWindow& window) {
		window.clear(); // Clear the window
		window.draw(background); // Draw the background
		window.draw(startButton); // Draw the start button
		window.draw(exitButton); // Draw the exit button
		window.display(); // Display the window
	}

private:
	sf::Texture startButtonTexture, exitButtonTexture; // Textures
	sf::Sprite startButton, exitButton; // Sprites
};
