#include "PlataformaChica.h"

PlataformaChica::PlataformaChica()
{

    ///textura
    _texturaPlataformaChica.loadFromFile("plataformaChicaDesierto.png");
    _texturaPlataformaChica2.loadFromFile("plataformaChicaDesierto.png");
    ///sprite:
    _plataformaChica.setTexture(_texturaPlataformaChica);
    _plataformaChica2.setTexture(_texturaPlataformaChica);
    /// posiciones:                                 /// primer nivel 600(el piso); 2° 500; etc.

    _plataformaChica.setPosition(2500,400);
    _plataformaChica2.setPosition(2500,100);
}
void PlataformaChica :: update()
{

}
void PlataformaChica :: draw(sf::RenderTarget& target, sf::RenderStates states)const
{
    target.draw(_plataformaChica,states);

}

sf::Sprite& PlataformaChica ::getDrawChica()
{
    return _plataformaChica;
}
sf::Sprite& PlataformaChica ::getDrawChica2()
{
    return _plataformaChica2;
}

void PlataformaChica::setPosicionChica(float x,float y)
{
    _plataformaChica.setPosition(x,_plataformaChica.getPosition().y);
}



float PlataformaChica::getXChica()
{
    return _plataformaChica.getPosition().x;
}
float PlataformaChica::getyChica()
{
    return _plataformaChica.getPosition().y;
}



sf::FloatRect PlataformaChica:: getBounds()const
{
    return _plataformaChica.getGlobalBounds();

}

PlataformaChica::~PlataformaChica()
{

}
