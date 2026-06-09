#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <Windows.h>
using namespace std;
using namespace sf;

class Pocisk {
public:
	Sprite shape;
	Pocisk(Texture* texture, Vector2f pos) {
		this->shape.setTexture(*texture);
		this->shape.setScale(0.12f, 0.12f);
		this->shape.setPosition(pos);
	}
	~Pocisk() {}

};

class Gracz {
public:
	Sprite shape;
	Texture* texture;
	int HP;
	int HPmax;

	vector<Pocisk> pociski;

	Gracz(Texture* texture) {
		this->HPmax = 10;
		this->HP = this->HPmax;

		this->texture = texture;
		this->shape.setTexture(*texture);
		this->shape.setScale(0.15f, 0.15f);

	}

	~Gracz() {}

};

class Przeciwnik {
public:
	Sprite shape;

	int HP;
	int HPmax;

	Przeciwnik(Texture* texture, Vector2u windowSize) {
		this->HPmax = rand() % 3 + 1;
		this->HP = this->HPmax;
		this->shape.setTexture(*texture);
		this->shape.setScale(0.1f, 0.1f);
		this->shape.setPosition(windowSize.x - this->shape.getGlobalBounds().width, rand() % (int)(windowSize.y - this->shape.getGlobalBounds().height));
	}
	~Przeciwnik() {}
};



int main() {
	srand(time(NULL));

	RenderWindow window(VideoMode(800, 600), "Spaceship action!", Style::Default);
	window.setFramerateLimit(60);

	//inicjowanie czcionki
	Font font;
	font.loadFromFile("OpenSans-Italic.ttf");

	//inicjowanie tekstur
	Texture graczTex;
	graczTex.loadFromFile("strzelec.png");

	Texture przeciwnikTex;
	przeciwnikTex.loadFromFile("zombie.png");

	Texture pociskTex;
	pociskTex.loadFromFile("bron.png");

	Text wynikText;
	wynikText.setFont(font);
	wynikText.setCharacterSize(20);
	wynikText.setFillColor(Color::White);
	wynikText.setPosition(10.f, 10.f);
	Text GameOverText;
	GameOverText.setFont(font);
	GameOverText.setCharacterSize(35);
	GameOverText.setFillColor(Color::Blue);
	GameOverText.setPosition(100.f, window.getSize().y / 2);
	GameOverText.setString("GAME OVER!!!");

	//gracz
	int wynik = 0;
	Gracz gracz(&graczTex);
	int strzal = 20;
	Text hpText;
	hpText.setFont(font);
	hpText.setCharacterSize(12);
	hpText.setFillColor(Color::White);


	//przeciwnik
	int przeciwnikCzasOdrodzenia = 0;
	vector<Przeciwnik>przeciwnik;
	Text eHpText;
	eHpText.setFont(font);
	eHpText.setCharacterSize(12);
	eHpText.setFillColor(Color::White);



	while (window.isOpen()) {
		Event event;
		while (window.pollEvent(event)) {
			if (event.type == Event::Closed)
				window.close();
		}
		if (gracz.HP > 0) {


			//gracz
			if (Keyboard::isKeyPressed(Keyboard::W))
				gracz.shape.move(0.f, -10.f);
			if (Keyboard::isKeyPressed(Keyboard::A))
				gracz.shape.move(-10.f, 0.f);
			if (Keyboard::isKeyPressed(Keyboard::S))
				gracz.shape.move(0.f, 10.f);
			if (Keyboard::isKeyPressed(Keyboard::D))
				gracz.shape.move(10.f, 0.f);

			hpText.setPosition(gracz.shape.getPosition().x, gracz.shape.getPosition().y - hpText.getGlobalBounds().height);
			hpText.setString(to_string(gracz.HP) + "/" + to_string(gracz.HPmax));

			//kolizja z konsolą
			if (gracz.shape.getPosition().x <= 0)
				gracz.shape.setPosition(0.f, gracz.shape.getPosition().y);
			if (gracz.shape.getPosition().x >= window.getSize().x - gracz.shape.getGlobalBounds().width)
				gracz.shape.setPosition(window.getSize().x - gracz.shape.getGlobalBounds().width, gracz.shape.getPosition().y);
			if (gracz.shape.getPosition().y <= 0)
				gracz.shape.setPosition(gracz.shape.getPosition().x, 0.f);
			if (gracz.shape.getPosition().y >= window.getSize().y - gracz.shape.getGlobalBounds().height)
				gracz.shape.setPosition(gracz.shape.getPosition().x, window.getSize().y - gracz.shape.getGlobalBounds().height);


			//update sterowania
			if (strzal < 15)
				strzal++;
			if (Mouse::isButtonPressed(Mouse::Left) && strzal >= 15)
			{
				gracz.pociski.push_back(Pocisk(&pociskTex, gracz.shape.getPosition()));
				strzal = 0;//resetujemy czas strzalu
			}

			//pociski

			for (size_t i = 0; i < gracz.pociski.size(); i++) {
				//poruszanie sie
				gracz.pociski[i].shape.move(20.f, 0.f);

				//poza mapą
				if (gracz.pociski[i].shape.getPosition().x > window.getSize().x) {
					gracz.pociski.erase(gracz.pociski.begin() + i);
					break;
				}

				//kolizja z przeciwnikiem
				for (size_t k = 0; k < przeciwnik.size(); k++) {
					if (gracz.pociski[i].shape.getGlobalBounds().intersects(przeciwnik[k].shape.getGlobalBounds())) {
						if (przeciwnik[k].HP <= 1) {
							wynik += przeciwnik[k].HPmax;
							przeciwnik.erase(przeciwnik.begin() + k);
						}
						else
							przeciwnik[k].HP--;//dmg zadany wrogowi

						gracz.pociski.erase(gracz.pociski.begin() + i);
						break;
					}
				}
			}

			//przeciwnik
			if (przeciwnikCzasOdrodzenia < 25)
				przeciwnikCzasOdrodzenia++;
			if (przeciwnikCzasOdrodzenia >= 25) {
				przeciwnik.push_back(Przeciwnik(&przeciwnikTex, window.getSize()));
				przeciwnikCzasOdrodzenia = 0; //restart czasu
			}
			for (size_t i = 0; i < przeciwnik.size(); i++) {
				przeciwnik[i].shape.move(-6.f, 0.f);

				if (przeciwnik[i].shape.getPosition().x <= 0 - przeciwnik[i].shape.getGlobalBounds().width) {
					przeciwnik.erase(przeciwnik.begin() + i);
					break;
				}
				if (przeciwnik[i].shape.getGlobalBounds().intersects(gracz.shape.getGlobalBounds())) {
					przeciwnik.erase(przeciwnik.begin() + i);
					gracz.HP--;//gracz dostaje dmg
					break;
				}
			}


			wynikText.setString("Wynik: " + to_string(wynik));
		}


		//draw
		window.clear();

		//gracz
		window.draw(gracz.shape);

		//pociski
		for (size_t i = 0; i < gracz.pociski.size(); i++) {
			window.draw(gracz.pociski[i].shape);
		}

		//przeciwnik
		for (size_t i = 0; i < przeciwnik.size(); i++) {
			eHpText.setString(to_string(przeciwnik[i].HP) + "/" + to_string(przeciwnik[i].HPmax));
			eHpText.setPosition(przeciwnik[i].shape.getPosition().x, przeciwnik[i].shape.getPosition().y - eHpText.getGlobalBounds().height);
			window.draw(eHpText);
			window.draw(przeciwnik[i].shape);
		}

		window.draw(wynikText);
		window.draw(hpText);
		if (gracz.HP <= 0)
			window.draw(GameOverText);

		window.display();
	}


	return 0;
}

