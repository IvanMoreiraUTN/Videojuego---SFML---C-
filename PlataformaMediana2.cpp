#include "PlataformaMediana2.h"

PlataformaMediana2::PlataformaMediana2()
{

      ///textura
      _texturaPlataformaMediana2.loadFromFile("plataformaMedianaDesierto.png");

      ///sprite:
         _plataformaMediana2.setTexture(_texturaPlataformaMediana2);
       /// posiciones:                                 /// primer nivel 600(el piso); 2° 500; etc.

       _plataformaMediana2.setPosition(1300,200);

}
void PlataformaMediana2 :: update(){

}
void PlataformaMediana2 :: draw(sf::RenderTarget& target, sf::RenderStates states)const {
/// PLATAFORMAS:

    target.draw(_plataformaMediana2,states);

}

sf::Sprite& PlataformaMediana2 ::getDrawMediana2(){
  return _plataformaMediana2;
}


void PlataformaMediana2::setPosicionMediana2(float x,float y){
      _plataformaMediana2.setPosition(x,_plataformaMediana2.getPosition().y);
}


float PlataformaMediana2::getXMedia2(){
return _plataformaMediana2.getPosition().x;
}
float PlataformaMediana2::getyMedia2(){
return _plataformaMediana2.getPosition().y;
}



sf::FloatRect PlataformaMediana2:: getBounds()const{
return _plataformaMediana2.getGlobalBounds();

}

PlataformaMediana2::~PlataformaMediana2()
{

}
