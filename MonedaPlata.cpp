#include <iostream>
#include "MonedaPlata.h"

MonedaPlata::MonedaPlata()
{
    _texturaPlata.loadFromFile("MonedaPlata.png");
    _spritePlata.setTexture(_texturaPlata);
    _spritePlata.setOrigin(_spritePlata.getGlobalBounds().width/2, _spritePlata.getGlobalBounds().height);
    _spritePlata.setScale(1.2, 1.2);
    estadoPlata=ExistePlata;
    timer=80;
}

void MonedaPlata::update()
{

    if(timer==80)
    {
        _texturaPlata.loadFromFile("MonedaPlata.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==70)
    {
        _texturaPlata.loadFromFile("MonedaPlata2.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==60)
    {
        _texturaPlata.loadFromFile("MonedaPlata3.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==50)
    {
        _texturaPlata.loadFromFile("MonedaPlata4.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==40)
    {
        _texturaPlata.loadFromFile("MonedaPlata5.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==30)
    {
        _texturaPlata.loadFromFile("MonedaPlata6.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==20)
    {
        _texturaPlata.loadFromFile("MonedaPlata7.png");
        _spritePlata.setTexture(_texturaPlata);
    }
    if(timer==10)
    {
        _texturaPlata.loadFromFile("MonedaPlata8.png");
        _spritePlata.setTexture(_texturaPlata);
    }

    if(timer>0)
    {
        timer--;
    }

    if(timer==0)
    {
        timer=80;
    }

    switch(estadoPlata)
    {
    case ExistePlata:
        break;
    case noExistePlata:
        break;
    }
}

void MonedaPlata::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(_spritePlata, states);
}

sf::FloatRect MonedaPlata::getBounds() const
{
    return _spritePlata.getGlobalBounds();
}

void MonedaPlata::reset()
{
    _texturaPlata.loadFromFile("MonedaPlata.png");
    _spritePlata.setTexture(_texturaPlata);
    _spritePlata.setOrigin(_spritePlata.getGlobalBounds().width/2, _spritePlata.getGlobalBounds().height);
    _spritePlata.setPosition(1000, 600);
}

void MonedaPlata::respawn()
{
    _spritePlata.setPosition(0, 0);
}

void MonedaPlata::setPosicion(float x,float y)
{
    _spritePlata.setPosition(x,y);
}

void MonedaPlata::setEstado(estados_monedaPlata estado)
{
    estadoPlata=estado;
}

estados_monedaPlata MonedaPlata::getEstado()
{
    return estadoPlata;
}
