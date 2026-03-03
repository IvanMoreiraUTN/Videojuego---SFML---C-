#include <iostream>
#include "Enemigo.h"
Enemigo::Enemigo()
{

    _textura.loadFromFile("enemigo2.png");  //  le digo que cargue la imagen y donde se encuentra la misma
    _sprite.setTexture(_textura);  // le pongo la textura al sprite
    _sprite.setPosition(100, 600);
    _velocidadE = 5;
    _estadoEnemigo = estados_enemigo::quietoE;
    _vidaE = 200;
    _timer=60;
    _timer2=80;
    cont=0;
    _pausa=false;
      bufferExplosion1.loadFromFile("Explosion1.wav");
     soundExplosion1.setBuffer(bufferExplosion1);
     soundExplosion1.setVolume(15);
     bufferExplosion2.loadFromFile("Explosion2.wav");
     soundExplosion2.setBuffer(bufferExplosion2);
     soundExplosion1.setVolume(15);

}

void Enemigo :: cmd()
{



/// --- el enemigo persigue al personaje mientras se mueve para arriba y para abajo

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::P))
    {

        _pausa=true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {

        _pausa=false;
    }
    if(_sprite.getPosition().x < 12600 - _sprite.getGlobalBounds().width&&_vidaE>0)
    {


        if (_sprite.getPosition().y == 500)
        {
            _estadoEnemigo = estados_enemigo::arribaE;
        }
        if (_sprite.getPosition().y <= 150)
        {
            _estadoEnemigo = estados_enemigo::abajoE;

        }
        if (_sprite.getPosition().y + _sprite.getGlobalBounds().height >= 500)
        {
            _estadoEnemigo = estados_enemigo::arribaE;
        }

    }
    else if(_vidaE>0)
    {
        ///se mueve desde el tope hasta el fondo (posicion en x es mayor o igual a 12600
        if (_sprite.getPosition().y == 600)
        {
            _estadoEnemigo = estados_enemigo::arribaE;
        }
        if (_sprite.getPosition().y <= 0)
        {
            _estadoEnemigo = estados_enemigo::abajoE;

        }
        if (_sprite.getPosition().y + _sprite.getGlobalBounds().height >= 600)
        {
            _estadoEnemigo = estados_enemigo::arribaE;
        }

    }
    else if(_vidaE<=0)
    {
        _estadoEnemigo = estados_enemigo::quietoE;

    }



    /// evitamos que se escape de la pantalla reacomodandolo cuando supera un limite
    if (_sprite.getPosition().x < 0)
    {
        _sprite.setPosition(0, _sprite.getPosition().y);
    }
    if (_sprite.getPosition().x + _sprite.getGlobalBounds().width > 12600)                           ///11850 para que se quede sin entrar a la estructura
    {
        _sprite.setPosition(12600 - _sprite.getGlobalBounds().width, _sprite.getPosition().y);
    }
    if (_sprite.getPosition().y < 0)
    {
        _sprite.setPosition(_sprite.getPosition().x, 0);
    }
    if (_sprite.getPosition().y + _sprite.getGlobalBounds().height > 600)
    {
        _sprite.setPosition(_sprite.getPosition().x, 600 - _sprite.getGlobalBounds().height);
    }

}

void Enemigo::update()
{

    if(cont!=4&&_vidaE>0)
    {

/// animacion enemigo volando
        if(_timer==60)                                                 /// timer= 60*4 -> 4 segundos
        {
            _textura.loadFromFile("demon1.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==50)
        {
            _textura.loadFromFile("demon2.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==40)
        {
            _textura.loadFromFile("demon3.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==30)
        {
            _textura.loadFromFile("demon4.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==20)
        {
            _textura.loadFromFile("demon5.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==10)
        {
            _textura.loadFromFile("demon6.png");
            _sprite.setTexture(_textura);
        }

    }
    if(_timer>0)
    {
        _timer--;
    }
    if(_timer==0)
    {
        cont++;
        _timer=60;
    }

    /// animacion dispara fuego  (cada 4 segundos)
    if(cont==4&&_vidaE>0)
    {

        if(_timer==60&&_vidaE>0)
        {
            _textura.loadFromFile("tirando1.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==40)
        {
            _textura.loadFromFile("tirando2.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==30)
        {
            _textura.loadFromFile("tirando3.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==20)
        {
            _textura.loadFromFile("tirando4.png");
            _sprite.setTexture(_textura);
        }
        if(_timer==10)
        {
            _textura.loadFromFile("tirando5.png");
            _sprite.setTexture(_textura);
            cont=0;
        }
    }


    if(_vidaE<=0)
    {
        if(_timer2==80)                                                 /// timer= 60*4 -> 4 segundos
        {
            _textura.loadFromFile("Explosion1.png");
            _sprite.setTexture(_textura);
             soundExplosion1.play();
        }
        if(_timer2==70)
        {
            _textura.loadFromFile("Explosion2.png");
            _sprite.setTexture(_textura);
        }
        if(_timer2==60)
        {
            _textura.loadFromFile("Explosion3.png");
            _sprite.setTexture(_textura);
        }
        if(_timer2==50)
        {
            _textura.loadFromFile("Explosion4.png");
            _sprite.setTexture(_textura);
        }
        if(_timer2==40)
        {
            _textura.loadFromFile("Explosion5.png");
            _sprite.setTexture(_textura);
        }
        if(_timer2==30)
        {
            _textura.loadFromFile("Explosion6.png");
            _sprite.setTexture(_textura);

        }
        if(_timer2==20)
        {
            _textura.loadFromFile("Explosion7.png");
            _sprite.setTexture(_textura);

        }
        if(_timer2==10)
        {
            _textura.loadFromFile("Explosion8.png");
            _sprite.setTexture(_textura);
             soundExplosion2.play();
            _timer2=-1;
        }
    }
    if(_timer2>0)
    {
        _timer2--;
    }
    if(_timer2==0)
    {
        _timer2=80;
    }

    switch (_estadoEnemigo)
    {

    case quietoE:

        break;
    case arribaE:

        if(_pausa==true)
        {
            _sprite.move(0, -_velocidadE);

        }
        if(_pausa==false)
        {
            _sprite.move(_velocidadE, -_velocidadE);
        }

        break;
    case abajoE:
        if(_pausa==true)
        {
            _sprite.move(0, -_velocidadE);

        }
        if(_pausa==false)
        {
            _sprite.move(_velocidadE, _velocidadE);
        }
        break;
    }

}
void Enemigo :: draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    target.draw(_sprite, states);

}

float Enemigo::getX()
{
    return _sprite.getPosition().x;

}
sf::Sprite Enemigo::getDraw()
{
    return _sprite;
}

sf::FloatRect Enemigo:: getBounds()const
{
    return _sprite.getGlobalBounds();

}

void Enemigo::restarVida(int cantVida)
{
    _vidaE=_vidaE-cantVida;
}
float Enemigo::getVida()
{
    return _vidaE;
}

void Enemigo::reset()
{
    _textura.loadFromFile("enemigo2.png");  //  le digo que cargue la imagen y donde se encuentra la misma
    _sprite.setTexture(_textura);  // le pongo la textura al sprite
    _sprite.setPosition(100, 600);
    _velocidadE = 5;
    _estadoEnemigo = estados_enemigo::quietoE;
    _vidaE = 100;
    _timer=60;
    _timer2=80;
    cont=0;
    _pausa=false;

}

