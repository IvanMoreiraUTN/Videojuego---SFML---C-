#include <iostream>
#include "MonedaOro.h"

MonedaOro::MonedaOro()
{
    _texturaOro.loadFromFile("MonedaOro.png");
    _spriteOro.setTexture(_texturaOro);
    _spriteOro.setOrigin(_spriteOro.getGlobalBounds().width/2, _spriteOro.getGlobalBounds().height);
    _spriteOro.setScale(1.2, 1.2);
    estadoOro=ExisteOro;
    timer=80;
}

void MonedaOro::update()
{

    if(timer==80)
    {
        _texturaOro.loadFromFile("MonedaOro.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==70)
    {
        _texturaOro.loadFromFile("MonedaOro2.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==60)
    {
        _texturaOro.loadFromFile("MonedaOro3.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==50)
    {
        _texturaOro.loadFromFile("MonedaOro4.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==40)
    {
        _texturaOro.loadFromFile("MonedaOro5.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==30)
    {
        _texturaOro.loadFromFile("MonedaOro6.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==20)
    {
        _texturaOro.loadFromFile("MonedaOro7.png");
        _spriteOro.setTexture(_texturaOro);
    }
    if(timer==10)
    {
        _texturaOro.loadFromFile("MonedaOro8.png");
        _spriteOro.setTexture(_texturaOro);
    }

    if(timer > 0)
    {
        timer--;
    }

    if(timer==0)
    {
        timer=80;
    }


    switch(estadoOro)
    {
    case ExisteOro:
        break;
    case noExisteOro:
        break;
    }
}

void MonedaOro::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(_spriteOro, states);
}

sf::FloatRect MonedaOro::getBounds() const
{
    return _spriteOro.getGlobalBounds();
}

void MonedaOro::reset()
{
    _texturaOro.loadFromFile("MonedaOro.png");
    _spriteOro.setTexture(_texturaOro);
    _spriteOro.setOrigin(_spriteOro.getGlobalBounds().width/2, _spriteOro.getGlobalBounds().height);
    _spriteOro.setPosition(1100, 600);
}

void MonedaOro::respawn()
{
    _spriteOro.setPosition(0, 0);
}

void MonedaOro::setPosicion(float x,float y)
{
    _spriteOro.setPosition(x,y);
}

void MonedaOro::setEstado(estados_monedaOro estado)
{
    estadoOro=estado;
}

estados_monedaOro MonedaOro::getEstado()
{
    return estadoOro;
}
