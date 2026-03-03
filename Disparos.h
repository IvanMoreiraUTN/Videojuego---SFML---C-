#pragma once
#include <SFML/Audio.hpp>
#include "entidad.h"
#include "personaje.h"
#include "Plataformas.h"
#include <iostream>
enum estado_disparos {
	nace,
	enMovimientoAdelante,
	enMovimientoAtras,
	noExiste,
	muere,
	recarga
};

class Disparos : public entidad, public Collisionable
{
protected:
	int _danio;
	int _velocidadDisparo;
	estado_disparos _estadoDisparos;
	sf::SoundBuffer bufferDisparo;
	sf::Sound soundDisparo;
	int cargador; ///para que tenga 6 balas el revolver y haya que recargarlo
	sf::SoundBuffer bufferRecarga; ///sonido de recarga
	sf::Sound soundRecarga;
    sf::SoundBuffer bufferNoAmmo;
    sf::Sound soundNoAmmo;
    int timer;

public:
	 Disparos();
	 ~Disparos();
	void cmd();
	void update(float x, float y, int _estadoPj,Personaje obj );
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
	sf::FloatRect getBounds()const;
	int getDanio();
	estado_disparos getEstado();
	void reset();
};


