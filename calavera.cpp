#include <iostream>
#include "calavera.h"

calavera::calavera()
{

    _textura.loadFromFile("calavera1.png");
    _sprite.setTexture(_textura);
    _velocidadCalavera = 5;
    _estadosCalavera = quieta;
    _sprite.setOrigin(_sprite.getGlobalBounds().width / 2, 0);
    _sprite.setPosition(-1, 450);
    _timer=80;
}

void calavera::update()
{


    if(_timer==80)                                                 /// timer= 60*4 -> 4 segundos
    {
        _textura.loadFromFile("calavera1.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==70)
    {
        _textura.loadFromFile("calavera2.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==60)
    {
        _textura.loadFromFile("calavera3.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==50)
    {
        _textura.loadFromFile("calavera4.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==40)
    {
        _textura.loadFromFile("calavera5.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==30)
    {
        _textura.loadFromFile("calavera6.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==20)
    {
        _textura.loadFromFile("calavera7.png");
        _sprite.setTexture(_textura);
    }
    if(_timer==10)
    {
        _textura.loadFromFile("calavera8.png");
        _sprite.setTexture(_textura);
    }


    if(_timer>0)
    {
        _timer--;
    }
    if(_timer==0)
    {
        _timer=60;
    }


    switch (_estadosCalavera)
    {

    case quieta:

        break;
    case calaveraDerecha:
        _sprite.move(_velocidadCalavera, 0);
        _sprite.setScale(-1,1);
        break;
    case calaveraIzquierda:
        _sprite.setScale(1,1);
        _sprite.move(-_velocidadCalavera, 0);
        break;

    }

}

sf::Sprite calavera::getDraw()
{
    return _sprite;
}

void calavera::draw(sf::RenderTarget& target, sf::RenderStates states)const
{
    target.draw(_sprite, states);
}

sf::FloatRect calavera:: getBounds()const
{
    return _sprite.getGlobalBounds();
}

void calavera::setPosicion(float x,float y)
{
    _sprite.setPosition(x,y);
}

