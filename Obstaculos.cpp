#include "Obstaculos.h"
#include <iostream>

Obstaculos::Obstaculos()
{

    _texturaMovil.loadFromFile("obstaculoMovil.png");
    _spriteMovil.setTexture(_texturaMovil);
    _velocidadO=5;
    _estadoObstaculos = quietoO;
    _spriteMovil.setOrigin(_spriteMovil.getGlobalBounds().width / 2, 0);
    _spriteMovil.setPosition(2000, 450);
}

void Obstaculos::cmd()
{

}
void Obstaculos::update()
{

    switch (_estadoObstaculos)
    {

    case quietoO:
        // cosas que hace el personaje cuando esta quieto

        break;
    case derechaO:
        _spriteMovil.move(_velocidadO, 0);
        _spriteMovil.setScale(1,1);
        break;
    case izquierdaO:
        _spriteMovil.setScale(-1,1);
        _spriteMovil.move(-_velocidadO, 0);
        break;
    case arribaO:
        _spriteMovil.move(0, - _velocidadO);
        _spriteMovil.setScale(-1,1);
        break;
    case abajoO:
        _spriteMovil.move(0,  _velocidadO);
        _spriteMovil.setScale(-1,1);
        break;
    case diagonalIzquierdaArriba:
        _spriteMovil.move(-_velocidadO, - _velocidadO);
        _spriteMovil.setScale(-1,1);
        break;
    case diagonalIzquierdaAbajo:
        _spriteMovil.move(-_velocidadO,  _velocidadO);
        _spriteMovil.setScale(-1,1);
        break;
    case diagonalDerechaArriba:
        _spriteMovil.move(_velocidadO, - _velocidadO);
        _spriteMovil.setScale(1,1);
        break;
    case diagonalDerechaAbajo:
        _spriteMovil.move(_velocidadO,  _velocidadO);
        _spriteMovil.setScale(1,1);
        break;
    }


}
void Obstaculos::draw(sf::RenderTarget& target, sf::RenderStates states)const
{
    target.draw(_spriteMovil, states);

}


sf::FloatRect Obstaculos:: getBounds()const
{
    return _spriteMovil.getGlobalBounds();

}

sf::Sprite Obstaculos::getDraw()
{
    return _spriteMovil;
}
void Obstaculos::setPosicion(float x, float y)
{
    _spriteMovil.setPosition(x,y);

}


