#include "Escorpion.h"

#include <iostream>

CactusChico::CactusChico(){
    _textura.loadFromFile("cactusChico.png");
	_sprite.setTexture(_textura);
	_sprite.setOrigin(_sprite.getGlobalBounds().width / 2, 0);

}

void CactusChico::draw(sf::RenderTarget& target, sf::RenderStates states)const{

     target.draw(_sprite, states);
}
sf::Sprite& CactusChico::getDraw(){
  return _sprite;
}

sf::FloatRect CactusChico:: getBounds()const{
return _sprite.getGlobalBounds();

}
void CactusChico::setPosicion(float x,float y){
_sprite.setPosition(x,y);
}

void CactusChico::update(){

}
