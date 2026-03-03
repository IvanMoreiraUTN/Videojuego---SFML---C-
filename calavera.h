#ifndef CALAVERA_H_INCLUDED
#define CALAVERA_H_INCLUDED

#include "Colisionable.h"
#include "entidad.h"

enum estados_calavera{

quieta,
calaveraIzquierda,
calaveraDerecha,


};

class calavera : public entidad, public Collisionable{

protected:
float _velocidadCalavera;
estados_calavera _estadosCalavera;
float _timer;
public:
    calavera();
    void cmd();
    void update();
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
	sf::FloatRect getBounds()const;
	void setEstado(estados_calavera est){
_estadosCalavera=est;
}

sf::Sprite getDraw();

void setPosicion(float x,float y);

};

#endif // CALAVERA_H_INCLUDED
