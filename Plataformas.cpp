#include "Plataformas.h"


#include <iostream>
Plataformas::Plataformas()
{

    _texturaPlataformaMediana.loadFromFile("plataformaMedianaDesierto.png");
    _plataformaMediana.setTexture(_texturaPlataformaMediana);
    _plataformaMediana.setPosition(1200, 500);

}
void Plataformas :: update()
{

}
void Plataformas :: draw(sf::RenderTarget& target, sf::RenderStates states)const
{
/// PLATAFORMAS:
    target.draw(_plataformaMediana,states);

}


sf::Sprite& Plataformas ::getDrawMediana()
{
    return _plataformaMediana;
}

void Plataformas:: setPosicionMediana(float x,float y)
{
    _plataformaMediana.setPosition(x,_plataformaMediana.getPosition().y);
}



float Plataformas::getXMedia()
{
    return _plataformaMediana.getPosition().x;
}
float Plataformas::getyMedia()
{
    return _plataformaMediana.getPosition().y;
}



sf::FloatRect Plataformas:: getBounds()const
{
    return _plataformaMediana.getGlobalBounds();

}

Plataformas::~Plataformas()
{

}
