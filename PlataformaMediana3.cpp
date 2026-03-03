#include "PlataformaMediana3.h"

PlataformaMediana3::PlataformaMediana3()
{

      ///textura
      _texturaPlataformaMediana3.loadFromFile("plataformaMedianaDesierto2.png");

      ///sprite:
         _plataformaMediana3.setTexture(_texturaPlataformaMediana3);
       /// posiciones:                                 /// primer nivel 600(el piso); 2° 500; etc.

       _plataformaMediana3.setPosition(4570,300);

}
void PlataformaMediana3 :: update(){

}
void PlataformaMediana3 :: draw(sf::RenderTarget& target, sf::RenderStates states)const {
/// PLATAFORMAS:

    target.draw(_plataformaMediana3,states);

}

sf::Sprite& PlataformaMediana3 ::getDrawMediana3(){
  return _plataformaMediana3;
}


void PlataformaMediana3::setPosicionMediana3(float x,float y){
      _plataformaMediana3.setPosition(x,_plataformaMediana3.getPosition().y);
}


float PlataformaMediana3::getXMedia3(){
return _plataformaMediana3.getPosition().x;
}
float PlataformaMediana3::getyMedia3(){
return _plataformaMediana3.getPosition().y;
}



sf::FloatRect PlataformaMediana3:: getBounds()const{
return _plataformaMediana3.getGlobalBounds();

}

PlataformaMediana3::~PlataformaMediana3()
{

}
