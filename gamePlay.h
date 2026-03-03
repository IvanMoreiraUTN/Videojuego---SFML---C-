#pragma once
#include <SFML/Audio.hpp> ///Recorda poner sfml-audio-a en la configuracion del linker para que funcione
#include "personaje.h"
#include "Enemigo.h"
#include "Disparos.h"
#include "Mapa.h"
#include "Plataformas.h"
#include "Obstaculos.h"
#include "PowerUp.h"
#include "Moneda.h"
#include "Colisionable.h"
#include "PlataformaChica.h"
#include "PlataformaGrande.h"
#include "PlataformaGrande2.h"
#include "PlataformaMediana2.h"
#include "PlataformaMediana3.h"
#include "Escorpion.h"
#include "calavera.h"
#include "MonedaPlata.h"
#include "MonedaOro.h"

class gamePlay
{
protected:
	Personaje pp;
	Enemigo em;
	Disparos dp;
	Mapa Map;

	Plataformas mediana[11];
	PlataformaMediana2 mediana2[10];
	PlataformaMediana3 mediana3[10];
	PlataformaChica chica[27];
	PlataformaGrande grande[3];
	PlataformaGrande2 grande2[2];

	Obstaculos fantasma,fantasma2,fantasma3,fantasma4,fantasma5,fantasma6,fantasma7,fantasma8,fantasma9,fantasma10,fantasma11,fantasma12,fantasma13,fantasma14,fantasma15,fantasma16,fantasma17,fantasma18,fantasma19,fantasma20,fantasma21,fantasma22,fantasma23,fantasma24;
	Cactus cactus[14];
	CactusChico miniCactus[13];
	calavera skull,skull2,skull3,skull4,skull5;

	sf::View view1;
	int timer;
	float timerEnemigo;

	int monedas = 0;
    sf::Font fuente;
    sf::Text texto,textoVida;
    sf::Text texto2;

    Moneda coinBronce[10];
    MonedaPlata coinPlata[5];
    MonedaOro coinOro[3];
    PowerUp power;

    sf::Text textoContador, contadorIntentos1,contadorIntentos2;
    sf::Text textoContador2;
    sf::Text vidas;
    sf::Text vidas2;
    sf::Text vueltaAlMenu;
    sf:: Texture _cartelJuegoTerminado;
    sf::Sprite _gameOverSign;

    sf::SoundBuffer bufferCoin; ///buffer para el sonido de las monedas
    sf::Sound soundCoin; ///sonido de las monedas
    sf::SoundBuffer bufferPower;
    sf::Sound soundPower;
    sf::SoundBuffer bufferColision;
    sf::Sound soundColision;

sf::Music musicFinalBoss;
    sf::Music musicJuego;
    sf::Music musicMuerte;

 bool gameOver;
 bool gamePaused;
 int view;
 int intentos;
 bool bossFight;

  bool pauseView=false;

public:
    gamePlay();
	void cmd();
	void update();
	void draw(sf::RenderWindow& window); /// recibe una referencia a window
	void checkColission();
   void inicializacionMapa();
   bool choquePPconObs();
   void movimientoFantasmas();
   float getXpersonaje();

    void reset();
    bool getGameOver();
    int getView(){
    return view;
    }
    void stopMusic();
};


