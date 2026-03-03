#include "personaje.h"
#include <iostream>
#include <cstdlib>
Personaje::Personaje()
{
    _textura.loadFromFile("corriendo1.png");
    _sprite.setTexture(_textura);
    _sprite.setPosition(600, 600);
    _sprite.setOrigin(_sprite.getGlobalBounds().width / 2, 0); //le digo de donde quiero agarrar la imagen para luego darla vuelta
    _velocidad = 5;
    _velocidadSalto = 25;
    _estado = estados_personaje::quieto_adelante;
    _vida = 120;
    timer=50;
    readyToFight=false;
    bufferSalto.loadFromFile("Salto.wav");
    SoundSalto.setBuffer(bufferSalto);
    SoundSalto.setVolume(10);

}

void Personaje::cmd()
{

    if (_estado == estados_personaje::quieto_adelante||_estado == estados_personaje::quieto_atras)    // preguntamos si esta quieto porque despues de cada estado lo devolvemos a quieto(el default) para que no se ejecuten los comandos sin
    {
        // parar, porque sino podria saltar muchas veces antes de que toque el suelo, salta -> cae -> se pone qquieto-> y s queres saltas denuevo


        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        {
            if(getVida()>0)
            {
                _estado = estados_personaje::arriba;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        {
            if(getVida()>0)
            {
                _estado = estados_personaje::abajo;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
        {
            if(getVida()>0)
            {
                _estado = estados_personaje::bajarDePlataforma;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            if(getVida()>0)
            {
                _estado = estados_personaje::corre_atras;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            if(getVida()>0)
            {
                _estado = estados_personaje::corre_adelante;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
        {
            if(getVida()>0&&readyToFight==false)
            {
                _estado = estados_personaje::salta_adelante;
                  SoundSalto.play();
                _velocidadSalto = 25; /// si no se la doy aca no salta
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            if(getVida()>0)
            {
                _sprite.setScale(1, 1);
                _estado = estados_personaje::salta_adelante;
                _velocidadSalto = 25;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            if(getVida()>0)
            {
                _sprite.setScale(-1, 1);
                _estado = estados_personaje::salta_atras;
                _velocidadSalto = 25;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::P))
        {
            if(getVida()>0)
            {
                _estado = estados_personaje::quieto_atras;
            }
        }
    }
    /// evitamos que se escape de la pantalla reacomodandolo cuando supera un limite
    if (_sprite.getGlobalBounds().left < 0)                      // !
    {
        _sprite.setPosition(_sprite.getOrigin().x, _sprite.getPosition().y);
    }
    if (_sprite.getGlobalBounds().top < 0)
    {
        _sprite.setPosition(_sprite.getPosition().x, _sprite.getOrigin().y);
    }
    if (_sprite.getGlobalBounds().left + _sprite.getGlobalBounds().width > 14000)    /// 2 mil porque el largo de la imagen del fondo  es ese
    {
        _sprite.setPosition(14000 - (_sprite.getGlobalBounds().width - _sprite.getOrigin().x), _sprite.getPosition().y);
    }
    if (_sprite.getGlobalBounds().top + _sprite.getGlobalBounds().height > 600)
    {
        _sprite.setPosition(_sprite.getPosition().x, 600 - (_sprite.getGlobalBounds().height - _sprite.getOrigin().y));
    }

}
void Personaje::update()
{

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
    {
        _textura.loadFromFile("disparando.png");
        _sprite.setTexture(_textura);
    }
    if(_estado==salta_adelante)
    {
        _textura.loadFromFile("saltando.png");
        _sprite.setTexture(_textura);
    }



/// animacion personaje corriendo
    if(timer==50)                                                 /// timer= 60*4 -> 4 segundos
    {
        _textura.loadFromFile("corriendo1.png");
        _sprite.setTexture(_textura);

    }
    if(timer==40)
    {
        _textura.loadFromFile("corriendo2.png");
        _sprite.setTexture(_textura);

    }
    if(timer==30)
    {
        _textura.loadFromFile("corriendo3.png");
        _sprite.setTexture(_textura);

    }
    if(timer==20)
    {
        _textura.loadFromFile("corriendo4.png");
        _sprite.setTexture(_textura);

    }
    if(timer==10)
    {
        _textura.loadFromFile("corriendo5.png");
        _sprite.setTexture(_textura);

    }

/// ------------
    if(getVida()<=0)
    {
        _textura.loadFromFile("almapp.png");
        _sprite.setTexture(_textura);
    }

    if(getX()>=12980)
    {
        readyToFight=true;
    }

    if(readyToFight==true)
    {
        _textura.loadFromFile("disparandoquieto.png");
        _sprite.setTexture(_textura);
        if(getVida()<=0)
        {
            _textura.loadFromFile("almapp.png");
            _sprite.setTexture(_textura);
        }

    }


    if(timer>0)
    {
        timer--;
    }
    if(timer==0)
    {
        timer=50;
    }
    switch (_estado)
    {

    case quieto_adelante:
        // cosas que hace el personaje cuando esta quieto
        if(getVida()>0)
        {
            mover(_velocidad, - _velocidadSalto);
        }
        break;
    case quieto_atras:
        mover(0, 0);
        break;
    case corre_adelante:
        mover(_velocidad, 0);
        _estado = estados_personaje::quieto_adelante;    // para que no avanze constantemente (aunque despues si lo va a hacer, es la idea del juego)
        break;
    case corre_atras:

        mover(-_velocidad,0);
        _estado = estados_personaje::quieto_atras;

        break;
    case salta:

        mover(0, -_velocidadSalto);

        break;
    case salta_atras:

        mover(0, -_velocidadSalto);
        mover(-_velocidad, 0);

        break;
    case salta_adelante:


        mover(0, -_velocidadSalto);
        mover(_velocidad, 0);


        break;

    case abajo:

        mover(0, _velocidad   );

        break;
    case arriba:

        mover(0, -_velocidad);
        _estado = estados_personaje::quieto_adelante;
        std::cout<<getX()<<" , "<<getY()<<std::endl;

        break;
    case bajarDePlataforma:

        mover(_velocidad, _velocidad +10  ); ///_velocidad +10

        break;
    case muerto:
      //  musicMuerte.play();
        mover(0,-2);
        break;
    }

    _velocidadSalto -= 2;    ///  quito la gravedad, la gravedad afecta siempre al personaje

    if(_velocidadSalto < -20)
    {
        _velocidadSalto = -20;
    }


}
void Personaje::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    // le digo como es que se va a dibujar el personaje-
    // se va a dibujar donde esta el target/ el window
    target.draw(_sprite, states);

}
sf::Sprite Personaje::getSprite()
{
    return _sprite;
}
void Personaje::setSprite(sf::Texture _textura )
{
    _sprite.setTexture(_textura);
}
estados_personaje Personaje::getEstado()
{
    return _estado;
}
void Personaje:: setEstado(estados_personaje  n)
{
    _estado = n;
}
float Personaje::getX()
{
    return _sprite.getPosition().x;
}
float Personaje::getY()
{
    return _sprite.getPosition().y;
}

sf::FloatRect Personaje:: getBounds()const
{
    return _sprite.getGlobalBounds();

}

void Personaje::addVelocity(float velocity)
{
    _velocidad+=velocity;
}

sf :: Vector2f Personaje :: getPosicionPP()
{
    return _sprite.getPosition();
}
void Personaje::setPosicion(float x, float y)
{
    _sprite.setPosition(x,y);

}
float Personaje :: getVelocidadSalto()
{
    return _velocidadSalto;

}
void Personaje:: setGravedad(int n)
{
    _velocidadSalto-=n;
}

void Personaje::mover(float x, float y)
{
    _posicionAnterior = _sprite.getPosition();  /// guarda la posicion anterior para poder chequear la trayectoria que tenia el personaje
    _sprite.move(x,y);
}
sf::Vector2f Personaje::getPosicionAnterior()
{
    return _posicionAnterior;
}
sf::Sprite& Personaje::getDrawPP()
{

    return _sprite;
}
void Personaje::quietoCorriendo(float x,float y )
{


    _estado=quieto_adelante;
    _sprite.setPosition(x,y) ;
}

void Personaje::restarVida(int v)
{

    _vida -= v;

}

void Personaje::agregarVida()
{
    if(_vida<120)
    {
        _vida+=40;
    }
}

void Personaje::reset()
{

    _textura.loadFromFile("corriendo1.png");
    _sprite.setTexture(_textura);
    _sprite.setPosition(600, 600);
    _sprite.setOrigin(_sprite.getGlobalBounds().width / 2, 0); //le digo de donde quiero agarrar la imagen para luego darla vuelta
    _velocidad = 5;
    _velocidadSalto = 25;
    _estado = estados_personaje::quieto_adelante;
    _vida = 120;
    _sprite.setScale(1, 1);
    timer=50;
    readyToFight=false;
}
