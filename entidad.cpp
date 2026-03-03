#include "entidad.h"



void entidad::update() {

  // como es virtual obligo a cada clase a desarrollarlo a su imagen

}

void entidad::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	// le digo como es que se va a dibujar el personaje-
	// se va a dibujar donde esta el target/ el window
	target.draw(_sprite, states);

}
