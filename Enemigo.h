#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "entidad.h"

enum estados_enemigo {
	quietoE,   // quieto seria moviendose
	arribaE,
	abajoE,
};

class Enemigo : public entidad, public Collisionable
{
private:
	float _velocidadE;
	estados_enemigo _estadoEnemigo;
	int _vidaE;
	bool _pausa;
	float _timer, _timer2;
	int cont;
    sf::SoundBuffer bufferExplosion1;
    sf::Sound soundExplosion1;
    sf::SoundBuffer bufferExplosion2;
    sf::Sound soundExplosion2;

public:
	Enemigo();
	void cmd();
	void update();
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
	sf::Sprite getDraw();
    void reset();
    float getX();
    int getCont(){return cont;}
    sf::FloatRect getBounds()const;
    void restarVida(int cantVida);
    float getVida();
};

