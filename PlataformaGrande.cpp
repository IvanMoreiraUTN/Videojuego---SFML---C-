#include "PlataformaGrande.h"

PlataformaGrande::PlataformaGrande()
{

      _texturaPlataformaGrande.loadFromFile("plataformaGrandeDesierto.png");

         _plataformaGrande.setTexture(_texturaPlataformaGrande);

       _plataformaGrande.setPosition(1400,300);
}
void PlataformaGrande :: update(){

}
void PlataformaGrande :: draw(sf::RenderTarget& target, sf::RenderStates states)const {
    target.draw(_plataformaGrande,states);
}

sf::Sprite& PlataformaGrande ::getDrawGrande(){
  return _plataformaGrande;
}

void PlataformaGrande::setPosicionGrande(float x,float y){
      _plataformaGrande.setPosition(x,_plataformaGrande.getPosition().y);
}

float PlataformaGrande::getXGrande(){
return _plataformaGrande.getPosition().x;
}
float PlataformaGrande::getyGrande(){
return _plataformaGrande.getPosition().y;
}
sf::FloatRect PlataformaGrande:: getBounds()const{
return _plataformaGrande.getGlobalBounds();

}
PlataformaGrande:: ~PlataformaGrande()
{

}
