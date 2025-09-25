#include "Hero.h"

Hero::Hero() {
}
Hero::~Hero() {

}

void Hero::init(std::string textureName, int framecount, float animDuration, sf::Vector2f position, float mass) {

	m_position = position;
	m_mass = mass;
	m_grounded = false;

	m_frameCount = framecount;
	m_animDuration = animDuration;

	//load texture
	m_texture.loadFromFile(textureName.c_str());

	m_spriteSize = sf::Vector2i(92, 126);

	//create sprite and atach texture
	m_sprite.setTexture(m_texture);
	m_sprite.setTextureRect(sf::IntRect(0, 0, m_spriteSize.x, m_spriteSize.y));
	m_sprite.setPosition(m_position);
	m_sprite.setOrigin(m_texture.getSize().x / 2, m_texture.getSize().y / 2);
}

void::Hero::update(float dt) {
	//animate the sprite
	m_elapsedTime += dt;
	int animFrame = static_cast<int>((m_elapsedTime / m_animDuration) * m_frameCount) % m_frameCount;
	m_sprite.setTextureRect(sf::IntRect(animFrame * m_spriteSize.x, 0, m_spriteSize.x, m_spriteSize.y));

	//update the position

	m_velocity -= m_mass * m_gravity * dt;
	m_position.y -= m_velocity * dt;
	m_sprite.setPosition(m_position);
	if (m_position.y >= 768 * 0.75f) {
		m_position.y = 768 * 0.75f;
		m_velocity = 0;
		m_grounded = true;
		jumpCpunt = 0;
	}
	else {
		m_grounded = false;
	}
}
void::Hero::jump(float velocity) {
	if (jumpCpunt < 2) {
		jumpCpunt++;

		m_velocity = velocity;
		m_grounded = false;
	}
}
sf::Sprite Hero::getSprite() {
	return m_sprite;
}


