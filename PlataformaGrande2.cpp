#include "PlataformaGrande2.h"

PlataformaGrande2::PlataformaGrande2()
{

      _texturaPlataformaGrande2.loadFromFile("plataformaGrandeDesierto.png");

         _plataformaGrande2.setTexture(_texturaPlataformaGrande2);

       _plataformaGrande2.setPosition(3400,100);
}

sf::Sprite& PlataformaGrande2 ::getDrawGrande(){
  return _plataformaGrande2;
}


void PlataformaGrande2 :: update(){

}
void PlataformaGrande2 :: draw(sf::RenderTarget& target, sf::RenderStates states)const {
    target.draw(_plataformaGrande2,states);
}

void PlataformaGrande2::setPosicionGrande(float x,float y){
      _plataformaGrande2.setPosition(x,_plataformaGrande2.getPosition().y);
}

float PlataformaGrande2::getXGrande(){
return _plataformaGrande2.getPosition().x;
}
float PlataformaGrande2::getyGrande(){
return _plataformaGrande2.getPosition().y;
}
sf::FloatRect PlataformaGrande2:: getBounds()const{
return _plataformaGrande2.getGlobalBounds();

}
PlataformaGrande2:: ~PlataformaGrande2()
{

}
