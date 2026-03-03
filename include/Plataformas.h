#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>


class Plataformas : public sf::Drawable
{
    protected:
        sf::Texture _texturaPlataformaChica,_texturaPlataformaGrande ,_texturaPlataformaMediana;
        sf::Sprite _plataformaChica,_plataformaMediana,_plataformaGrande;
    public:
        Plataformas();
         ~Plataformas();

void update();
	 void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
sf::Sprite& getDrawChica();
sf::Sprite& getDrawMediana();
sf::Sprite& getDrawGrande();
void setPosicionChica(float x,float y);
void setPosicionMediana(float x,float y);
void setPosicionGrande(float x,float y);


};


