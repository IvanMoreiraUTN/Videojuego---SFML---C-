#include "PowerUp.h"

PowerUp::PowerUp(){
    _textura.loadFromFile("corazon.png");
    _sprite.setTexture(_textura);
    _sprite.setTextureRect({0, 0, 32, 32});
    _sprite.setOrigin(_sprite.getGlobalBounds().width/2, _sprite.getGlobalBounds().height);
    _sprite.setScale(1.1, 1.1); //hago el sprite mas chico porque sino ocupa mucho espacio
    _sprite.setPosition(11850, 600);
    _timer=50;
    _estado=true;
}

void PowerUp::update(){
    if(_timer==50){
        _sprite.setTextureRect({0, 0, 32, 32});
    }
    if(_timer==45){
        _sprite.setTextureRect({0+32, 0, 32, 32});
    }
    if(_timer==40){
        _sprite.setTextureRect({0+32*2, 0, 32, 32});
    }
    if(_timer==35){
        _sprite.setTextureRect({0+32*3, 0, 32, 32});
    }
    if(_timer==30){
        _sprite.setTextureRect({0+32*4, 0, 32, 32});
    }
    if(_timer==25){
        _sprite.setTextureRect({0+32*5, 0, 32, 32});
    }
    if(_timer==20){
        _sprite.setTextureRect({0+32*6, 0, 32, 32});
    }
    if(_timer==15){
        _sprite.setTextureRect({0+32*7, 0, 32, 32});
    }
    if(_timer==10){
        _sprite.setTextureRect({0+32*8, 0, 32, 32});
    }
    if(_timer==5){
        _sprite.setTextureRect({0+32*9, 0, 32, 32});
    }
    if(_timer > 0){
        _timer--;
    }
    if(_timer==0){
        _timer=50;
    }
}

void PowerUp::draw(sf::RenderTarget& target, sf::RenderStates states) const{
    target.draw(_sprite, states);
}

sf::FloatRect PowerUp::getBounds() const{
    return _sprite.getGlobalBounds();
}

void PowerUp::setEstado(bool estado){
    _estado=estado;
}

bool PowerUp::getEstado(){return _estado;}
