#ifndef MONEDAORO_H_INCLUDED
#define MONEDAORO_H_INCLUDED

#include <SFML/Graphics.hpp>
#include "entidad.h"
#include "Colisionable.h"

enum estados_monedaOro{
    ExisteOro,
    noExisteOro
};

class MonedaOro : public entidad, public Collisionable{
private:
    sf::Sprite _spriteOro;
    sf::Texture _texturaOro;
    estados_monedaOro estadoOro;
    int timer;

public:
    MonedaOro();
    void update();
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    sf::FloatRect getBounds() const ;
    void reset();
    void respawn();
    void setPosicion(float x, float y);
    void setEstado(estados_monedaOro estado);
    estados_monedaOro getEstado();
};

#endif // MONEDAORO_H_INCLUDED



