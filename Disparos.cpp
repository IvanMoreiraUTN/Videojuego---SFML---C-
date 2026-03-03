#include "Disparos.h"
#include "personaje.h"
 Disparos::Disparos() {
    _textura.loadFromFile("disparoPP.png");
    _sprite.setTexture(_textura);
    _velocidadDisparo = 15;  // se resta con la velocidad del enemigo que es 5
    _danio = 20;
    _estadoDisparos = noExiste;
    cargador=6;
    bufferDisparo.loadFromFile("Disparo.ogg");
    soundDisparo.setBuffer(bufferDisparo);
    soundDisparo.setVolume(10);
    bufferRecarga.loadFromFile("Recarga.ogg");
    soundRecarga.setBuffer(bufferRecarga);
    soundDisparo.setVolume(10);
    bufferNoAmmo.loadFromFile("Sinbalas.ogg");
    soundNoAmmo.setBuffer(bufferNoAmmo);
    soundNoAmmo.setVolume(10);
    timer=10;
}

   Disparos ::~Disparos(){
 }

void Disparos::cmd() {
	if (_estadoDisparos == noExiste) {
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
            if(cargador>0){
                _estadoDisparos = estado_disparos::nace;
                cargador--; ///baja la cantidad de balas en el cargador
                soundDisparo.play();
            }
            if(cargador==0){
                if(timer==10){
                    soundNoAmmo.play();
                }
                if(timer>0){
                    timer--;
                }
                if(timer==0){
                    timer=10;
                }
            }
		}
            if(cargador==0){ ///si no tiene balas presionar R para recargar
                if(sf::Keyboard::isKeyPressed(sf::Keyboard::R)){
                    soundRecarga.play();
                    _estadoDisparos = estado_disparos::recarga;
                }
            }
	}
}

void Disparos::update(float x, float y,int _estadoPj, Personaje obj ) {
	switch (_estadoDisparos) {
	case noExiste:
		break;
	case nace:
		// preguntar si el personaje esta con tal escala
		if (_estadoPj == corre_atras || _estadoPj == salta_atras || _estadoPj == quieto_atras || _estadoPj == arriba || _estadoPj == abajo || _estadoPj == salta) {
			_sprite.setPosition(x -55, y );
			_estadoDisparos = enMovimientoAtras;
		}
		if (_estadoPj == corre_adelante || _estadoPj == salta_adelante || _estadoPj == quieto_adelante || _estadoPj == salta || _estadoPj == arriba || _estadoPj == abajo) {

		_sprite.setPosition(x+12, y);  // recibe la posicion en x y en y del personaje , +12 para que el disparo salga del arma
		_estadoDisparos = enMovimientoAdelante;    // nace -> se pone en la posicion del personaje -> y se pone en movimiento, no hay break para que siga instantaneamente con la siguiente instruccion
		}
		break;
	case enMovimientoAdelante :

			_sprite.move(_velocidadDisparo, 0);


		if (_sprite.getPosition().x + _sprite.getGlobalBounds().width > obj.getX()+600) {    ///si supera una distancia de 600 px para la derecha con respecto al personaje el disparo muere

			_estadoDisparos = estado_disparos::muere;
		}
		break;
	case enMovimientoAtras:

				_sprite.move(-_velocidadDisparo, 0);

		if (_sprite.getPosition().x + _sprite.getGlobalBounds().width < obj.getX()-600) {    /// si supera una distancia de 600 px hacia el amrgen vertical izquierdo con respecto al personaje  muere,
			_estadoDisparos = estado_disparos::muere;
		}
		break;
	case muere:
		_estadoDisparos = noExiste;
		break;
	case recarga:
	    soundRecarga.play();
	    cargador=6;
	    _estadoDisparos = noExiste;
        break;
	}
}
void Disparos::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	if(_estadoDisparos == enMovimientoAdelante || _estadoDisparos == enMovimientoAtras){
		target.draw(_sprite, states);
	}
}

sf::FloatRect Disparos:: getBounds()const{
return _sprite.getGlobalBounds();
}

int Disparos::getDanio(){return _danio; }

estado_disparos Disparos::getEstado(){
    return _estadoDisparos;
}

void Disparos::reset(){
    _textura.loadFromFile("disparoPP.png");
    _sprite.setTexture(_textura);
    _velocidadDisparo = 15;  // se resta con la velocidad del enemigo que es 5
    _danio = 20;
    _estadoDisparos = noExiste;
    cargador=6;
    bufferDisparo.loadFromFile("Disparo.ogg");
    soundDisparo.setBuffer(bufferDisparo);
    soundDisparo.setVolume(10);
    bufferRecarga.loadFromFile("Recarga.ogg");
    soundRecarga.setBuffer(bufferRecarga);
    soundDisparo.setVolume(10);
    bufferNoAmmo.loadFromFile("Sinbalas.ogg");
    soundNoAmmo.setBuffer(bufferNoAmmo);
    soundNoAmmo.setVolume(10);
}
