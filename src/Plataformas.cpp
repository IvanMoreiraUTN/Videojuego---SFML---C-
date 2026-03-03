#include "Plataformas.h"
#include <iostream>
Plataformas::Plataformas()
{
     /// PLATAFORMAS -----------------------------------------------------
      ///texturas:
      _texturaPlataformaGrande.loadFromFile("plataformaGrande2.png");
      _texturaPlataformaMediana.loadFromFile("plataformaMediana.png");
      _texturaPlataformaChica.loadFromFile("plataformaChica2.png");
      ///sprites:
         _plataformaGrande.setTexture(_texturaPlataformaGrande);
         _plataformaMediana.setTexture(_texturaPlataformaMediana);
         _plataformaChica.setTexture(_texturaPlataformaChica);

       /// posiciones:                                 /// primer nivel 600(el piso); 2° 500; etc.
       _plataformaGrande.setPosition(1400,400);
       _plataformaMediana.setPosition(1200, 500);
       _plataformaChica.setPosition(2500,300);
}
void Plataformas :: update(){

}
void Plataformas :: draw(sf::RenderTarget& target, sf::RenderStates states)const {
/// PLATAFORMAS:
	target.draw(_plataformaMediana,states);
	target.draw(_plataformaGrande,states);
    target.draw(_plataformaChica,states);

}

sf::Sprite& Plataformas ::getDrawChica(){
  return _plataformaChica;
}
sf::Sprite& Plataformas ::getDrawMediana(){
  return _plataformaMediana;
}
sf::Sprite& Plataformas ::getDrawGrande(){
  return _plataformaGrande;
}

void Plataformas::setPosicionChica(float x,float y){
      _plataformaChica.setPosition(x,_plataformaChica.getPosition().y);
}
void Plataformas:: setPosicionMediana(float x,float y){
      _plataformaMediana.setPosition(x,_plataformaMediana.getPosition().y);
}
void Plataformas :: setPosicionGrande(float x,float y){
      _plataformaGrande.setPosition(x,y);
}


Plataformas::~Plataformas()
{

}
