#ifndef MONEDA_H_INCLUDED
#define MONEDA_H_INCLUDED

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "entidad.h"
#include "Colisionable.h"

enum estados_monedaBronce{
    noExisteBronce,
    ExisteBronce
};

class Moneda:public entidad, public Collisionable{
private:
    sf::Sprite _spriteBronce;
    sf::Texture _texturaBronce;
    estados_monedaBronce estadoBronce;
    int timer=80;
    sf::SoundBuffer bufferCoin;
    sf::Sound soundCoin;

public:
    Moneda();
    void update();
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    void respawn(); ///Respawnea aleatoriamente luego de agarrar la moneda
    sf::FloatRect getBounds() const ; ///Obtiene la caja de colisiones
    void reset();
    void setPosicion(float x, float y);
    void setEstado(estados_monedaBronce estado);
    estados_monedaBronce getEstado();
    sf::Sound getSoundCoin(){return soundCoin;}
};

#endif // MONEDA_H_INCLUDED
