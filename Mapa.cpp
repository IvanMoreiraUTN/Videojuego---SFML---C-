#include "Mapa.h"
#include <iostream>
Mapa::Mapa()
{
    _tileAlto=32, _tileAncho=32;  /// alto y ancho de las imagenes que quiero tomar
    _tilesTotalesX = 0, _tilesTotalesY = 0;


    if (_texturaMapa.loadFromFile("BluePlanes.png")&& _texturaMapaFondo.loadFromFile("fondo1.png"))
    {


        _tilesTotalesX = _texturaMapa.getSize().x / _tileAncho; /// cantidad de imagenes en x
        _tilesTotalesY = _texturaMapa.getSize().y / _tileAlto;  /// cantidad de imagenes en y


        /// FONDO ----------------------------------------------------
        _texturaMapaFondo2.loadFromFile("fondo2.png");
        _texturaMapaFondo3.loadFromFile("fondoSemiFinal.png");
        _texturaMapaFinal.loadFromFile("fondoFinalBatalla.png");

        _spriteFondo1.setTexture(_texturaMapaFondo);
        _spriteFondo2.setTexture(_texturaMapaFondo2);
        _spriteFondo3.setTexture(_texturaMapaFondo2);
        _spriteFondo4.setTexture(_texturaMapaFondo2);
        _spriteFondo5.setTexture(_texturaMapaFondo2);
        _spriteFondo6.setTexture(_texturaMapaFondo3);
        _spriteFondoFinal.setTexture(_texturaMapaFinal);
        /// posiciones:
        _spriteFondo2.setPosition(2000, 0);
        _spriteFondo3.setPosition(4000, 0);
        _spriteFondo4.setPosition(6000, 0);
        _spriteFondo5.setPosition(8000, 0);
        _spriteFondo6.setPosition(10000,0);
        _spriteFondoFinal.setPosition(12000,0);


        _spriteMapa.setTexture(_texturaMapa);
        _spriteMapa.setTextureRect(sf::IntRect(4 * _tileAlto, 6 * _tileAlto, _tileAncho, _tileAlto));  /// con esto lo que hago es seleccionar un cuadradito de 32x32.
        _spriteMapa.setPosition(10, 500);   /// seteo ese cuadradito en la pantalla
        _spriteMapa.setScale(sf::Vector2f(1, 1));
    }
    else
    {
        std::cout << "ERROR AL CARGAR EL TILE DEL MAPA" << std::endl;
    }
}

void Mapa::inicializacion()
{

}
void Mapa::load()
{

}


void Mapa:: draw(sf::RenderTarget& target, sf::RenderStates states)const
{
    target.draw(_spriteFondo1, states); /// dibuja el fondo
    target.draw(_spriteFondo2, states);
    target.draw(_spriteFondo3, states);
    target.draw(_spriteFondo4, states);
    target.draw(_spriteFondo5, states);
    target.draw(_spriteFondo6, states);
    target.draw(_spriteFondoFinal, states);

    target.draw(_spriteMapa, states);  /// dibujo el cuadrado

}

