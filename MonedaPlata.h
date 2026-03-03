#ifndef MONEDAPLATA_H_INCLUDED
#define MONEDAPLATA_H_INCLUDED

#include <SFML/Graphics.hpp>
#include "entidad.h"
#include "Colisionable.h"

enum estados_monedaPlata{
    noExistePlata,
    ExistePlata
};

class MonedaPlata : public Collisionable, public entidad{
private:
    sf::Sprite _spritePlata;
    sf::Texture _texturaPlata;
    estados_monedaPlata estadoPlata;
    int timer;

public:
    MonedaPlata();
    void update();
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    sf::FloatRect getBounds() const ;
    void reset();
    void respawn();
    void setPosicion(float x, float y);
    void setEstado(estados_monedaPlata estado);
    estados_monedaPlata getEstado();
};

#endif // MONEDAPLATA_H_INCLUDED
