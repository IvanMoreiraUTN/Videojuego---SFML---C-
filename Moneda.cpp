#include "stdlib.h"
#include "Moneda.h"

Moneda::Moneda()
{
    _texturaBronce.loadFromFile("MonedaBronce.png"); ///Imagen de moneda de cobre
    _spriteBronce.setTexture(_texturaBronce);
    _spriteBronce.setOrigin(_spriteBronce.getGlobalBounds().width/2, _spriteBronce.getGlobalBounds().height);
    _spriteBronce.setScale(1.2, 1.2);
    estadoBronce=ExisteBronce;
      bufferCoin.loadFromFile("Moneda.wav");
     soundCoin.setBuffer(bufferCoin);
}

void Moneda::update()  ///mueve las monedas
{

    if(timer==80)
    {
        _texturaBronce.loadFromFile("MonedaBronce.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==70)
    {
        _texturaBronce.loadFromFile("MonedaBronce2.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==60)
    {
        _texturaBronce.loadFromFile("MonedaBronce3.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==50)
    {
        _texturaBronce.loadFromFile("MonedaBronce4.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==40)
    {
        _texturaBronce.loadFromFile("MonedaBronce5.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==30)
    {
        _texturaBronce.loadFromFile("MonedaBronce6.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==20)
    {
        _texturaBronce.loadFromFile("MonedaBronce7.png");
        _spriteBronce.setTexture(_texturaBronce);
    }

    if(timer==10)
    {
        _texturaBronce.loadFromFile("MonedaBronce8.png");
        _spriteBronce.setTexture(_texturaBronce);
    }


    if(timer>0)
    {
        timer--;
    }

    if(timer==0)
    {
        timer=80;
    }

    switch (estadoBronce)
    {
    case noExisteBronce:
        break;
    case ExisteBronce:
        break;
    }
}

void Moneda::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(_spriteBronce, states);
}

sf::FloatRect Moneda::getBounds() const   ///obtiene la caja de colisiones
{
    return _spriteBronce.getGlobalBounds();
}

void Moneda::respawn()  ///respawnea aleatoriamente entre 1100 de ancho y 500 de alto
{
    _spriteBronce.setPosition(std::rand()%5000 + _spriteBronce.getGlobalBounds().width, std::rand()%700 + _spriteBronce.getGlobalBounds().height);

}

void Moneda::reset()
{
    _texturaBronce.loadFromFile("MonedaBronce.png"); ///Imagen de moneda de cobre
    _spriteBronce.setTexture(_texturaBronce);
    _spriteBronce.setOrigin(_spriteBronce.getGlobalBounds().width/2, _spriteBronce.getGlobalBounds().height);
    _spriteBronce.setPosition(800, 600);
}

void Moneda::setPosicion(float x,float y)
{
    _spriteBronce.setPosition(x,y);
}

void Moneda::setEstado(estados_monedaBronce estado)
{
    estadoBronce=estado;
}

estados_monedaBronce Moneda::getEstado()
{
    return estadoBronce;
}
