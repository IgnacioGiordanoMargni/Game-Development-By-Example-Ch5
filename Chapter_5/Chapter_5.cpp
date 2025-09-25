#include "SFML-2.5.1/include/SFML/Graphics.hpp"
#include <vector>

#include "Hero.h"
#include "Enemy.h"
#include "Rocket.h"

#include "SFML-2.5.1/include/SFML/Audio.hpp"
//

//Initialize the audio variables
sf::Music bgMusic;
sf::SoundBuffer fireBuffer;
sf::SoundBuffer hitBuffer;
sf::Sound fireSound(fireBuffer);
sf::Sound hitSound(hitBuffer);

//window render
sf::Vector2f viewSize(1024, 768);
sf::VideoMode vm(viewSize.x, viewSize.y);
sf::RenderWindow window(vm, "SFML Window  Nacho",
	sf::Style::Default);


// enemy
std::vector<Enemy*> enemies;


//Texture and sprite 
sf::Texture skyTexture;
sf::Sprite skySprite;
sf::Texture bgTexture;
sf::Sprite bgSprite;


//player movement handing
sf::Vector2f playerPosition;
bool PlayerMoving = false;

//instance of the hero class
Hero hero;


float currentTime;
float prevTime = 0.0f;


//Rocket rocket;
std::vector<Rocket*> rockets;

//score
int score = 0;
bool gameover = true;

//font 
sf::Font headingFont;
sf::Text headingText;

sf::Font scoreFont;
sf::Text scoreText;

sf::Text tutorialText;

void spawnEnemy() {
	int randLoc = rand() % 3;

	sf::Vector2f enemyPos;
	float speed;
	switch (randLoc) {
	case 0:
		enemyPos = sf::Vector2f(viewSize.x, viewSize.y * 0.75f);
		speed = -400;
		break;
	case 1:
		enemyPos = sf::Vector2f(viewSize.x, viewSize.y * 0.40f);
		speed = -500;
		break;
	case 2:
		enemyPos = sf::Vector2f(viewSize.x, viewSize.y * 0.55f);
		speed = -650;
		break;
	default: printf("error"); return;
	}

	Enemy* enemy = new Enemy();
	enemy->init("Assets/graphics/enemy.png", enemyPos, speed);
	enemies.push_back(enemy);
}



void shoot() {
	Rocket* rocket = new Rocket();
	rocket->init("Assets/graphics/rocket.png",
		hero.getSprite().getPosition(), 400.0f);
	rockets.push_back(rocket);
	fireSound.play();
}

//collision detection
bool checkCollision(sf::Sprite sprite1, sf::Sprite sprite2) {
	sf::FloatRect shape1 = sprite1.getGlobalBounds();
	sf::FloatRect shape2 = sprite2.getGlobalBounds();
	if (shape1.intersects(shape2)) {
		return true;
	}
	else {
		return false;
	}
}

void reset() {
	score = 0;
	currentTime = 0.0f;
	prevTime = 0.0;
	scoreText.setString("Score: 0");
	for (Enemy* enemy : enemies) {
		delete(enemy);
	}
	for (Rocket* rocket : rockets) {
		delete(rocket);
	}

	enemies.clear();
	rockets.clear();
}

void update(float dt) {
	hero.update(dt);
	currentTime += dt;

	//Spawn Enemies
	if (currentTime >= prevTime + 1.125f) {
		spawnEnemy();
		prevTime = currentTime;
	}
	//update enemies
	for (int i = 0; i < enemies.size(); i++) {
		Enemy* enemy = enemies[i];
		enemy->update(dt);
		if (enemy->getSprite().getPosition().x < -25.0f) {
			enemies.erase(enemies.begin() + i);
			delete(enemy);
			gameover = true;
		}
	}
	//check collision between rocket and enemies

	for (int i = 0; i < rockets.size(); i++) {
		for (int j = 0; j < enemies.size(); j++) {
			Rocket* rocket = rockets[i];
			Enemy* enemy = enemies[j];

			if (checkCollision(rocket->getSprite(), enemy->getSprite())) {
				hitSound.play();
				score++;
				//update score text

				std::string finalScore = "Score: " + std::to_string(score);
				scoreText.setString(finalScore);
				sf::FloatRect scoreBounds = scoreText.getLocalBounds();
				scoreText.setOrigin(scoreBounds.width / 2, scoreBounds.height / 2);
				scoreText.setPosition(viewSize.x * 0.5f, viewSize.y * 0.10f);


				rockets.erase(rockets.begin() + i);
				enemies.erase(enemies.begin() + j);

				delete(rocket);
				delete(enemy);

				printf("Enemy Hit!\n");
			}
		}
	}
	//Update the rockets
	for (int i = 0; i < rockets.size(); i++) {
		Rocket* rocket = rockets[i];
		rocket->update(dt);
		if (rocket->getSprite().getPosition().x > viewSize.x) {
			rockets.erase(rockets.begin() + i);
			delete(rocket);
		}
	}



}


void updateInput() {
	sf::Event event;
	while (window.pollEvent(event)) {

		if (event.type == sf::Event::KeyPressed) {

			
			if (event.key.code == sf::Keyboard::Space) {
				hero.jump(750.0f);
			}
			else if(event.key.code == sf::Keyboard::Right) {
				PlayerMoving = true;
			}
			else if (event.key.code == sf::Keyboard::Down) {
					if (gameover) {
						gameover = false;
						reset();
					}
					else {
						shoot();
					}
				}
		



		}

			if (event.type == sf::Event::KeyReleased) {
				if (event.key.code == sf::Keyboard::Right) {
					PlayerMoving = false;
				}
			}
			if (event.key.code == sf::Keyboard::Escape ||
				event.type == sf::Event::Closed) {
				window.close();
			}
		}
	}


void draw() {
	window.draw(skySprite);
	window.draw(bgSprite);
	window.draw(hero.getSprite());

	for (Enemy* enemy : enemies) {
		window.draw(enemy->getSprite());
	}
	for (Rocket* rocket : rockets) {
		window.draw(rocket->getSprite());
	}

	if (gameover) {
		window.draw(headingText);
		window.draw(tutorialText);
	}
	else {
		window.draw(scoreText);
	}
} 
void init() {

	//Audio
	bgMusic.openFromFile("Assets/audio/bgMusic.ogg");
	bgMusic.setLoop(true);
	bgMusic.play();


	fireBuffer.loadFromFile("Assets/audio/fire.ogg");
	hitBuffer.loadFromFile("Assets/audio/hit.ogg");
	

	//load sky texture
	skyTexture.loadFromFile("Assets/graphics/sky.png");
	//set and attacha texture to sprite
	skySprite.setTexture(skyTexture);
	//load bg texture
	bgTexture.loadFromFile("Assets/graphics/bg.png");

	//load fonts
	headingFont.loadFromFile("Assets/fonts/SnackerComic.ttf");
	scoreFont.loadFromFile("Assets/fonts/arial.ttf");
	

	//set the heading text
	headingText.setFont(headingFont);
	headingText.setString("Tiny Bazooka");
	headingText.setCharacterSize(84);
	headingText.setFillColor(sf::Color::Red);

	sf::FloatRect headingBounds = headingText.getLocalBounds();
	headingText.setOrigin(headingBounds.width / 2, headingBounds.height / 2);
	headingText.setPosition(viewSize.x * 0.5f, viewSize.y * 0.10f);

	//Set score text
	scoreText.setFont(scoreFont);
	scoreText.setString("Score: 0");
	scoreText.setCharacterSize(45);
	scoreText.setFillColor(sf::Color::Red);

	sf::FloatRect scoreBounds = scoreText.getLocalBounds();
	scoreText.setOrigin(scoreBounds.width / 2, scoreBounds.height / 2);
	scoreText.setPosition(viewSize.x * 0.5f, viewSize.y * 0.10f);

	//set the tutorial text
	tutorialText.setFont(scoreFont);
	tutorialText.setString("Press Down Arrow to Shoot\nPress Space to Jump\nPress Down Arrow to Start");
	tutorialText.setCharacterSize(35);
	tutorialText.setFillColor(sf::Color::Red);

	sf::FloatRect tutorialBounds = tutorialText.getLocalBounds();
	tutorialText.setOrigin(tutorialBounds.width / 2, tutorialBounds.height / 2);
	tutorialText.setPosition(viewSize.x * 0.50f, viewSize.y * 0.20f);

	//set and attacha texture to sprite
	bgSprite.setTexture(bgTexture);

	//initialize hero class
	hero.init("Assets/graphics/heroAnim.png", 4, 1.0f,  sf::Vector2f(viewSize.x * 0.25f, viewSize.y * 0.5f), 200);

	srand((int)time(0));


}
int main() {
	sf::Clock clock;
	window.setFramerateLimit(60);
	init();
	while (window.isOpen()) {
		//update input
		updateInput();
		//update game 
		sf::Time dt = clock.restart();
		if (!gameover) {
			update(dt.asSeconds());
		
		}
		

		window.clear(sf::Color::Red);
		//draw game
		draw();
		
		window.display();
	}
	return 0;
}



