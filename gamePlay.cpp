#include "gamePlay.h"
#include <iostream>
#include <cstdlib>
gamePlay::gamePlay()
{
    fuente.loadFromFile("game_over.ttf"); ///Le cargo la fuente de texto que quiero usar.
    textoContador.setFont(fuente); ///Seteo la fuente al texto
    textoContador2.setFont(fuente);
    textoContador.setCharacterSize(50); ///Selecciono el tamaño de los caracteres
    textoContador2.setCharacterSize(50);
    textoContador.setPosition(200, 0);
    textoContador2.setPosition(5, 0);
    vidas.setFont(fuente);
    vidas2.setFont(fuente);

    vidas.setCharacterSize(50);
    vidas2.setCharacterSize(50);

    vidas.setPosition(5, 50);
    vidas2.setPosition(100, 50);

    textoVida.setFont(fuente);
    textoVida.setCharacterSize(50);
    textoVida.setString("Perdiste una vida! ");

    vueltaAlMenu.setFont(fuente);
    vueltaAlMenu.setCharacterSize(70);
    vueltaAlMenu.setString("vuelva al menu <ESC>");

    contadorIntentos1.setFont(fuente);
    contadorIntentos1.setCharacterSize(100);
    contadorIntentos2.setFont(fuente);
    contadorIntentos2.setCharacterSize(100);
    contadorIntentos1.setPosition(100, 200);
    contadorIntentos2.setPosition(5, 200);

    view=1;
    gamePaused=false;

    timer=0;
    timerEnemigo=0;
    gameOver=false;
    intentos=0;
    bossFight=false;

    bufferCoin.loadFromFile("Moneda.wav");
    soundCoin.setBuffer(bufferCoin);
    soundCoin.setVolume(10);

    bufferPower.loadFromFile("Power.wav");
    soundPower.setBuffer(bufferPower);
   soundPower.setVolume(10);

    bufferColision.loadFromFile("Colision.wav");
    soundColision.setBuffer(bufferColision);
    soundColision.setVolume(10);

    musicFinalBoss.openFromFile("FinalBoss.wav");
    musicFinalBoss.setVolume(25);
    musicJuego.openFromFile("Juego.wav");
    musicJuego.setVolume(25);
    musicJuego.play();
    musicMuerte.openFromFile("Muerte.wav");
}

void gamePlay::cmd()
{
    em.cmd();
    pp.cmd();
    dp.cmd();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::X))
    {
        view=0;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::P))
    {
        gamePaused=true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        gamePaused=false;
    }
}
void gamePlay:: update()
{
    choquePPconObs();
    pp.update();
    power.update();
    ///  lo que hace es verificar que no caiga al vacio despues de ejecutar un movimiento como el salto
    if (pp.getSprite().getPosition().y + pp.getSprite().getGlobalBounds().height > 600)
    {
        pp.getSprite().setPosition(pp.getSprite().getPosition().x, 600 - pp.getSprite().getGlobalBounds().height);  /// para que no caiga al vacio
        pp.setEstado(estados_personaje::quieto_adelante); /// lo devuelve a quieto para que se puedan ejecuta otras teclas o la misma denuevo

    }


    textoContador2.setString("PUNTOS: "); ///seteo el mensaje que quiero que se muestre por texto
    textoContador.setString(std::to_string(monedas)); ///convierto el numero del contador en un string para poder mostrarlo
    contadorIntentos1.setString("INTENTOS: ");
    contadorIntentos2.setString(std::to_string(intentos));

    if(getXpersonaje()>=12600){

        musicJuego.pause();
    }
    if(getXpersonaje()<=12600&&pp.getVida()>0){
        musicFinalBoss.play();
    }
    if(getXpersonaje()>=12980)
    {
        bossFight=true;
    }

    if(getXpersonaje()>=12980||pp.getVida()<=0)
    {

        pp.setEstado(quieto_atras);
        pp.getDrawPP().setScale(-1,1);
        textoContador2.move(0, 0);
        textoContador.move(0, 0);
        contadorIntentos1.move(0,0);
        contadorIntentos2.move(0,0);
        pauseView=true;

    }

    if(gamePaused==true||pauseView==true)
    {
        textoContador2.move(0, 0);
        textoContador.move(0, 0);
        contadorIntentos1.move(0,0);
        contadorIntentos2.move(0,0);
        pp.setEstado(quieto_atras);
        view=0;
    }
    else if(gamePaused==false&&pp.getVida()>0&&pauseView==false)
    {
        view=1;
        textoContador2.move(5, 0);
        textoContador.move(5, 0);
        contadorIntentos1.move(5,0);
        contadorIntentos2.move(5,0);

    }
    for(int i=0; i<10; i++)
    {
        coinBronce[i].update();
        if(pp.isCollision(coinBronce[i]))  ///Si colisiona el personaje con la moneda, se suma en el contador
        {
            int estadoCoinBronce = coinBronce[i].getEstado();
            if(estadoCoinBronce==ExisteBronce)
            {
                 soundCoin.play();
                coinBronce[i].setEstado(noExisteBronce);
                monedas++;
            }
        }
    }
    for(int i=0; i<5; i++)
    {
        coinPlata[i].update();
        if(pp.isCollision(coinPlata[i]))
        {
            int estadoCoinPlata = coinPlata[i].getEstado();
            if(estadoCoinPlata==ExistePlata)
            {
                 soundCoin.play();
                coinPlata[i].setEstado(noExistePlata);
                monedas+=3;
            }
        }
    }
    for(int i=0; i<3; i++)
    {
        coinOro[i].update();
        if(pp.isCollision(coinOro[i]))
        {
            int estadoCoinOro = coinOro[i].getEstado();
            if(estadoCoinOro==ExisteOro)
            {
                soundCoin.play();
                coinOro[i].setEstado(noExisteOro);
                monedas+=5;
            }
        }
    }

    if(pp.isCollision(power))
    {
        if(power.getEstado())
        {
            power.setEstado(false);
             soundPower.play();
            pp.agregarVida();
        }
    }


/// -------------------------------------------------------------------------------------------
    em.update();

    if(em.getX() >= 12600 - em.getDraw().getGlobalBounds().width && em.getCont()== 4)
    {
        skull2.setPosicion(em.getX(),pp.getY());
        skull2.setEstado(calaveraDerecha);
    }

    int  _estadopp = pp.getEstado();
    dp.update(pp.getX(), pp.getY(),_estadopp, pp);

    fantasma.update();
    fantasma2.update();
    fantasma3.update();
    fantasma4.update();
    fantasma5.update();
    fantasma6.update();
    fantasma7.update();
    fantasma8.update();
    fantasma9.update();
    fantasma10.update();
    fantasma11.update();
    fantasma12.update();
    fantasma13.update();
    fantasma14.update();
    fantasma15.update();
    fantasma16.update();
    fantasma17.update();
    fantasma18.update();
    fantasma19.update();
    fantasma20.update();
    fantasma21.update();
    fantasma22.update();
    fantasma23.update();
    fantasma24.update();

    skull.update();
    skull2.update();
    skull3.update();
    skull4.update();
    skull5.update();


    checkColission();
    if(em.getVida()<=0)
    {

        _cartelJuegoTerminado.loadFromFile("winSign.png");   /// otro cartel para la victoria
        _gameOverSign.setTexture(_cartelJuegoTerminado);
        _gameOverSign.setPosition(12880,50);
        vueltaAlMenu.setPosition(12980,450);
        textoContador2.setPosition(13000, 300);
        textoContador.setPosition(13150, 300);
        contadorIntentos1.setPosition(13000, 340);
        contadorIntentos2.setPosition(13150, 340);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))      /// O LA TECLA PARA JUGAR DE NUEVO
        {
            intentos=0;
        }

    }
    if(pp.getVida()<=0)
    {
        musicJuego.stop();
       musicFinalBoss.stop();
      musicMuerte.play();
        _cartelJuegoTerminado.loadFromFile("gameOverCartel.png");
        _gameOverSign.setTexture(_cartelJuegoTerminado);
        _gameOverSign.setPosition(pp.getX()-550,50);
        vueltaAlMenu.setPosition(pp.getX()-470,450);
        textoContador.setPosition(pp.getX()-280, 300);
        textoContador2.setPosition(pp.getX()-390, 300);
        contadorIntentos1.setPosition(pp.getX()-390, 340);
        contadorIntentos2.setPosition(pp.getX()-280, 340);

        if(pp.getVida()>=0){
            musicMuerte.play();
        }

        if(bossFight==true)
        {
            _gameOverSign.setPosition(12880,50);
            vueltaAlMenu.setPosition(12980,450);
            textoContador.setPosition(13150, 300);
            textoContador2.setPosition(13000, 300);
            contadorIntentos1.setPosition(13000, 340);
            contadorIntentos2.setPosition(13150, 340);
        }

    }

    if(pp.getX()==610)
    {
        intentos++;

    }

}

void gamePlay::checkColission()
{
    if(em.isCollision(dp)&&timerEnemigo==0)
    {
        if(pp.getVida()>0&&dp.getEstado()==2)
        {
            em.restarVida(dp.getDanio());
        }
        timerEnemigo=60*1;
    }
    if(timerEnemigo>0)
    {
        timerEnemigo--;
    }

    if(em.isCollision(pp))
    {
        pp.restarVida(120);
    }

    movimientoFantasmas();


/// CHOQUE PLATAFORMA/PERSONAJE
/// con el for chequea las colisiones con todos las plataformas
/// mediana
    for(int i=0; i<11; i++)
    {
        /// para que cuando muera mp chequee la colision
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || pp.getVida()<=0)
        {

        }
        else
        {
            if(pp.getPosicionAnterior().y < mediana[i].getDrawMediana().getGlobalBounds().top && mediana[i].isCollision(pp)&& pp.getVelocidadSalto()<0 )   ///  si el personaje viene de una altura mayor a la de la plataforma chequea la colision sino no
            {
                ///  chequea la colision si la velocidad es negativa(osea si esta cayendo)/ para que cuando toque abajo se pueda bajar de la plataforma
                pp.quietoCorriendo(pp.getSprite().getPosition().x,mediana[i].getDrawMediana().getGlobalBounds().top - pp.getBounds().height);
            }
        }
    }
/// mediana 2
    for(int i=0; i<15; i++)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)||pp.getVida()<=0)
        {

        }
        else
        {
            if(pp.getPosicionAnterior().y + pp.getDrawPP().getGlobalBounds().height/2 < mediana2[i].getDrawMediana2().getGlobalBounds().top && mediana2[i].isCollision(pp)&& pp.getVelocidadSalto()<0 )   ///  si el personaje viene de una altura mayor a la de la plataforma chequea la colision sino no
            {
                ///  chequea la colision si la velocidad es negativa(osea si esta cayendo)/ para que cuando toque abajo se pueda bajar de la plataforma
                pp.quietoCorriendo(pp.getSprite().getPosition().x,mediana2[i].getDrawMediana2().getGlobalBounds().top - pp.getBounds().height);
            }
        }
    }
    /// MEDIANA 3
    for(int i=0; i<15; i++)
    {

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)||pp.getVida()<=0)
        {

        }
        else
        {
            if(pp.getPosicionAnterior().y + pp.getDrawPP().getGlobalBounds().height/2 < mediana3[i].getDrawMediana3().getGlobalBounds().top && mediana3[i].isCollision(pp)&& pp.getVelocidadSalto()<0 )   ///  si el personaje viene de una altura mayor a la de la plataforma chequea la colision sino no
            {
                ///  chequea la colision si la velocidad es negativa(osea si esta cayendo)/ para que cuando toque abajo se pueda bajar de la plataforma
                pp.quietoCorriendo(pp.getSprite().getPosition().x,mediana3[i].getDrawMediana3().getGlobalBounds().top - pp.getBounds().height);
            }
        }
    }

/// chica
    for(auto &P : chica )
    {

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)||pp.getVida()<=0)
        {

        }
        else
        {
            if(pp.getPosicionAnterior().y + pp.getDrawPP().getGlobalBounds().height/2 <= P.getDrawChica().getGlobalBounds().top && pp.isCollision(P)&& pp.getVelocidadSalto()<0 )
            {
                pp.quietoCorriendo(pp.getSprite().getPosition().x,P.getDrawChica().getGlobalBounds().top - pp.getBounds().height);
            }
        }

    }
/// grande
    for(auto &PG : grande )
    {



        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)||pp.getVida()<=0)
        {

        }
        else
        {
            if(pp.getPosicionAnterior().y + pp.getDrawPP().getGlobalBounds().height/2 <= PG.getDrawGrande().getGlobalBounds().top && pp.isCollision(PG)&& pp.getVelocidadSalto()<0 )
            {
                pp.quietoCorriendo(pp.getSprite().getPosition().x,PG.getDrawGrande().getGlobalBounds().top - pp.getBounds().height);
            }
        }

    }
/// grande 2
    for(auto &PG : grande2 )
    {

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)||pp.getVida()<=0)
        {

        }
        else
        {
            if(pp.getPosicionAnterior().y + pp.getDrawPP().getGlobalBounds().height/2 <= PG.getDrawGrande().getGlobalBounds().top && pp.isCollision(PG)&& pp.getVelocidadSalto()<0 )
            {
                pp.quietoCorriendo(pp.getSprite().getPosition().x,PG.getDrawGrande().getGlobalBounds().top - pp.getBounds().height);
            }
        }

    }

}

void gamePlay :: draw(sf::RenderWindow& window)
{
    /// fondo
    window.draw(Map);
    /// plataformas
    for(auto &P : chica  )
    {

        window.draw(P.getDrawChica());
    }
    for(auto &P : mediana )
    {
        window.draw(P.getDrawMediana());
    }
    for(auto &P : mediana2 )
    {
        window.draw(P.getDrawMediana2());
    }
    for(auto &P : mediana3 )
    {
        window.draw(P.getDrawMediana3());
    }

    for(auto &P :grande  )
    {
        window.draw(P.getDrawGrande());
    }
    for(auto &P :grande2  )
    {
        window.draw(P.getDrawGrande());
    }


    window.draw(pp);   /// <-- al ser un objeto dibujable se lo puedo dar a window
    /// al heredar de dibujable, sfml sabe como dibujar un objeto de tipo personaje
    window.draw(fantasma);
    window.draw(fantasma2);
    window.draw(fantasma3);
    window.draw(fantasma4);
    window.draw(fantasma5);
    window.draw(fantasma6);
    window.draw(fantasma7);
    window.draw(fantasma8);
    window.draw(fantasma9);
    window.draw(fantasma10);
    window.draw(fantasma11);
    window.draw(fantasma12);
    window.draw(fantasma13);
    window.draw(fantasma14);
    window.draw(fantasma15);
    window.draw(fantasma16);
    window.draw(fantasma17);
    window.draw(fantasma18);
    window.draw(fantasma19);
    window.draw(fantasma20);
    window.draw(fantasma21);
    window.draw(fantasma22);
    window.draw(fantasma23);
    window.draw(fantasma24);

     for(int i=0; i<15; i++)
    {
        window.draw(cactus[i]);
    }

    for(int i=0; i<14; i++)
    {
        window.draw(miniCactus[i]);
    }

    if(em.getX() >= 12600 - em.getDraw().getGlobalBounds().width && em.getVida()>0)
    {
        window.draw(skull);
        window.draw(skull2);
        window.draw(skull3);
        window.draw(skull4);
        window.draw(skull5);
    }


    window.draw(em);
    window.draw(dp);

    for(int j=0; j<10; j++)
    {
        if(coinBronce[j].getEstado()==ExisteBronce)
        {
            window.draw(coinBronce[j]);
        }
    }
    for(int j=0; j<5; j++)
    {
        if(coinPlata[j].getEstado()==ExistePlata)
        {
            window.draw(coinPlata[j]);
        }
    }
    for(int j=0; j<3; j++)
    {
        if(coinOro[j].getEstado()==ExisteOro)
        {
            window.draw(coinOro[j]);
        }
    }
    if(power.getEstado())
    {
        window.draw(power);
    }

    window.draw(textoVida);
    window.draw(vidas);
    window.draw(vidas2);
    if(em.getVida()<=0||pp.getVida()<=0)
    {
        window.draw(_gameOverSign);
    }

    window.draw(vueltaAlMenu);
    window.draw(textoContador);
    window.draw(textoContador2);
    window.draw(contadorIntentos1);
    window.draw(contadorIntentos2);

}


void gamePlay::inicializacionMapa()
{
    /// para que cuando las llame se pongan en distintas posiciones, sino los elementos del vector se superponen
/// GRANDES
    int gr=1400;
    for(auto &P : grande )
    {
        P.setPosicionGrande(gr,300);
        gr+=3500;
    }

    int gr2=3400;
    for(auto &P : grande2 )
    {
        P.setPosicionGrande(gr2,300);
        gr2+=3500;
    }

/// MEDIANAS
    int me=1000;
    for(auto &P : mediana )
    {
        P.setPosicionMediana(me,500);
        me+=1000;
    }
    int me2=1300;
    for(auto &P : mediana2 )
    {
        P.setPosicionMediana2(me2,200);
        me2+=1000;
    }
    int me3=3550;
    for(auto &P : mediana3 )
    {
        P.setPosicionMediana3(me3,300);
        me3+=3480;
    }

///CHICAS
    int ch=1200; /// posicion inicial
    for(auto &P : chica )
    {
        P.setPosicionChica(ch,400);
        ch+=400;
    }
    cactus[1].setPosicion(2000,540);
    cactus[2].setPosicion(1650,25);
    cactus[3].setPosicion(2600,230);
    cactus[4].setPosicion(3360,130);
    cactus[5].setPosicion(3665,30);
    cactus[6].setPosicion(4370,440);
    cactus[7].setPosicion(4800,30);
    cactus[8].setPosicion(5220,430);
    cactus[9].setPosicion(7675,135);
    cactus[10].setPosicion(7310,425);
    cactus[11].setPosicion(8155,225);
    cactus[12].setPosicion(8625,20);
    cactus[13].setPosicion(9100,550);
    cactus[14].setPosicion(9605,140);

    fantasma2.setPosicion(2300,600);
    fantasma3.setPosicion(1500,250);
    fantasma4.setPosicion(3430,450);
    fantasma5.setPosicion(4305,140);
    fantasma6.setPosicion(3835,600);
    fantasma7.setPosicion(4700,240);
    fantasma8.setPosicion(5015,550);
    fantasma9.setPosicion(5420,230);
    fantasma10.setPosicion(6415,550);
    fantasma11.setPosicion(7000,435);
    fantasma12.setPosicion(7720,230);
    fantasma13.setPosicion(7910,580);
    fantasma14.setPosicion(7295,30);
    fantasma15.setPosicion(8915,230);
    fantasma16.setPosicion(8910,570);
    fantasma17.setPosicion(9860,600);
    fantasma18.setPosicion(10010,535);
    fantasma19.setPosicion(10720,125);
    fantasma20.setPosicion(11010,250);
    fantasma21.setPosicion(11410,255);
    fantasma22.setPosicion(11225,600);
    fantasma23.setPosicion(11010,450);
    fantasma24.setPosicion(6730,230);

    miniCactus[0].setPosicion(2600,560);
    miniCactus[1].setPosicion(2020,250);
    miniCactus[2].setPosicion(2550,150);
    miniCactus[3].setPosicion(3625,560);
    miniCactus[4].setPosicion(4010,250);
    miniCactus[5].setPosicion(6010,250);
    miniCactus[6].setPosicion(4215,560);
    miniCactus[7].setPosicion(6415,460);
    miniCactus[8].setPosicion(6590,140);
    miniCactus[9].setPosicion(8435,435);
    miniCactus[10].setPosicion(5605,145);
    miniCactus[11].setPosicion(9420,440);
    miniCactus[12].setPosicion(7585,560);
    miniCactus[13].setPosicion(10715,525);

    skull.setPosicion(12600,450);
    skull3.setPosicion(12600+600,300);
    skull4.setPosicion(12600,150);
    skull5.setPosicion(12600+600,30);

    for(int i=0; i<10; i++)
    {
        coinBronce[i].setEstado(ExisteBronce);
    }

    for(int i=0; i<5; i++)
    {
        coinPlata[i].setEstado(ExistePlata);
    }

    for(int i=0; i<3; i++)
    {
        coinOro[i].setEstado(ExisteOro);
    }

    coinBronce[0].setPosicion(800, 600);
    coinBronce[1].setPosicion(1800, 600);
    coinBronce[2].setPosicion(2350, 560);
    coinBronce[3].setPosicion(3000, 450);
    coinBronce[4].setPosicion(5625, 545);
    coinBronce[5].setPosicion(6650, 545);
    coinBronce[6].setPosicion(8260, 570);
    coinBronce[7].setPosicion(5280, 370);
    coinBronce[8].setPosicion(7965, 70);
    coinBronce[9].setPosicion(13235, 265);

    coinPlata[0].setPosicion(9640, 350);
    coinPlata[1].setPosicion(5510, 155);
    coinPlata[2].setPosicion(1665, 180);
    coinPlata[3].setPosicion(6680, 180);
    coinPlata[4].setPosicion(8835, 355);

    coinOro[0].setPosicion(10850, 275);
    coinOro[1].setPosicion(13535, 560);
    coinOro[2].setPosicion(12725, 215);

}


bool gamePlay:: choquePPconObs()
{
    int vidasPP;
    if(pp.getVida()==120)
    {
        vidasPP=3;
    }
    if(pp.getVida()==80)
    {
        vidasPP=2;
    }
    else if(pp.getVida()==40)
    {
        vidasPP=1;
    }
    else if(pp.getVida()==0)
    {
        vidasPP=0;
    }

    if(gamePaused==false)
    {

         for(int i=0; i<15; i++)
        {
            if(cactus[i].isCollision(pp)&&timer==0)
            {

                if(pp.getVida()>0)
                {
                                   soundColision.play();
                    std::cout<<"colisiono con el cactus"<<std::endl;
                    pp.restarVida(40);
                    std::cout<<"al personaje le queda"<<pp.getVida()<<std::endl;
                    textoVida.setPosition(pp.getX(),pp.getY());
                    timer = 60*2;

                }

            }
        }

        if((fantasma.isCollision(pp)&&timer==0)||(fantasma24.isCollision(pp)&&timer==0)||(fantasma23.isCollision(pp)&&timer==0)||(fantasma22.isCollision(pp)&&timer==0)||(fantasma21.isCollision(pp)&&timer==0)||(fantasma20.isCollision(pp)&&timer==0)||(fantasma19.isCollision(pp)&&timer==0)||(fantasma18.isCollision(pp)&&timer==0)||(fantasma17.isCollision(pp)&&timer==0)||(fantasma16.isCollision(pp)&&timer==0)||(fantasma15.isCollision(pp)&&timer==0)||(fantasma14.isCollision(pp)&&timer==0)||(fantasma13.isCollision(pp)&&timer==0)||(fantasma12.isCollision(pp)&&timer==0)||(fantasma11.isCollision(pp)&&timer==0)||(fantasma10.isCollision(pp)&&timer==0)||(fantasma2.isCollision(pp)&&timer==0)||(fantasma3.isCollision(pp)&&timer==0) ||(fantasma4.isCollision(pp)&&timer==0)||(fantasma5.isCollision(pp)&&timer==0)||(fantasma6.isCollision(pp)&&timer==0) ||(fantasma7.isCollision(pp)&&timer==0)  ||(fantasma9.isCollision(pp)&&timer==0) ||(fantasma8.isCollision(pp)&&timer==0))
        {

            if(pp.getVida()>0)
            {
               soundColision.play();
                std::cout<<"colisiono con el FANTASMA"<<std::endl;
                pp.restarVida(40);
                std::cout<<"al personaje le queda"<<pp.getVida()<<std::endl;
                textoVida.setPosition(pp.getX(),pp.getY());
                timer = 60*2;
            }

            if(pp.getVida()<40)
            {



            }
        }

        for(int i=0; i<14; i++)
        {
            if(miniCactus[i].isCollision(pp)&&timer==0 )
            {

                if(pp.getVida()>0)
                {
                                    soundColision.play();
                    std::cout<<"colisiono con el ESCORPION"<<std::endl;
                    pp.restarVida(40);
                    std::cout<<"al personaje le queda"<<pp.getVida()<<std::endl;
                    textoVida.setPosition(pp.getX(),pp.getY());
                    timer = 60*2;
                }

            }
        }
        if(((skull5.isCollision(pp)&&timer==0)||(skull4.isCollision(pp)&&timer==0)||(skull3.isCollision(pp)&&timer==0)||(skull2.isCollision(pp)&&timer==0)||(skull.isCollision(pp)&&timer==0)) && (em.getVida()>0) )
        {

            if(pp.getVida()>0)
            {
                soundColision.play();
                std::cout<<"colisiono con la CALAVERA"<<std::endl;
                pp.restarVida(40);
                std::cout<<"al personaje le queda"<<pp.getVida()<<std::endl;

                timer = 60*2;
            }
            if(pp.getVida()<40)
            {


            }
        }
///
    }
    vidas.setString("VIDAS: ");
    vidas2.setString(std::to_string(vidasPP));

    if(bossFight==true||pp.getVida()<=0||gamePaused==true)
    {
        vidas.move(0, 0);    ///texto
        vidas2.move(0, 0);  ///contador

    }
    else
    {
        vidas.move(5, 0);
        vidas2.move(5, 0);

    }


    if(timer>0)
    {
        timer--;
    }
    if(pp.getVida()<=0)  /// para que pause el juego un poco despues dandole tiempo al cartel de ejecutarse
    {
        view=0; /// se para la view
        pp.setEstado(muerto);

        vidas.move(0, 0);
        vidas2.move(0, 0);


        return true;

    }
    return false;
}

void gamePlay::movimientoFantasmas()
{

    /// fantasma 1
    if(fantasma.isCollision(mediana[0]))
    {
        fantasma.setEstado(derechaO);
    }

    if(fantasma.isCollision(mediana[1]))
    {
        fantasma.setEstado(izquierdaO);;
    }
    ///fantasma 2
    if (fantasma2.getDraw().getPosition().y == 500)
    {
        fantasma2.setEstado(arribaO);
    }
    if (fantasma2.getDraw().getPosition().y <= 150)
    {
        fantasma2.setEstado(abajoO);

    }
    if (fantasma2.getDraw().getPosition().y + fantasma2.getDraw().getGlobalBounds().height >= 500)
    {
        fantasma2.setEstado(arribaO);
    }
    ///fantasma 3

    if (fantasma3.getDraw().getPosition().x == 1500)
    {
        fantasma3.setEstado(derechaO);
    }
    if (fantasma3.getDraw().getPosition().x >= 1800)
    {
        fantasma3.setEstado(izquierdaO);
    }
    /// fantasma 4
    if (fantasma4.getDraw().getPosition().x == 3430)
    {
        fantasma4.setEstado(izquierdaO);
    }
    if (fantasma4.getDraw().getPosition().x <= 3020)
    {
        fantasma4.setEstado(derechaO);
    }
    /// fantasma 5
    if (fantasma5.getDraw().getPosition().x == 4305)
    {
        fantasma5.setEstado(derechaO);
    }
    if (fantasma5.getDraw().getPosition().x == 4740)
    {
        fantasma5.setEstado(izquierdaO);
    }
    /// fantasma 6
    if (fantasma6.getDraw().getPosition().y == 600)
    {
        fantasma6.setEstado(diagonalDerechaArriba);
    }
    if (fantasma6.getDraw().getPosition().y <= 300)
    {
        fantasma6.setEstado(diagonalIzquierdaAbajo);
    }
    /// fantasma 7
    if (fantasma7.getDraw().getPosition().x == 4700)
    {
        fantasma7.setEstado(izquierdaO);
    }
    if (fantasma7.getDraw().getPosition().x == 4290)
    {
        fantasma7.setEstado(derechaO);
    }
    ///fantasma 8

    if (fantasma8.getDraw().getPosition().x == 5015)
    {
        fantasma8.setEstado(izquierdaO);
    }
    if (fantasma8.getDraw().getPosition().x == 4600)
    {
        fantasma8.setEstado(derechaO);
    }

    ///fantasma 9
    if (fantasma9.getDraw().getPosition().x == 5725)
    {
        fantasma9.setEstado(izquierdaO);
    }
    if (fantasma9.getDraw().getPosition().x == 5420)
    {
        fantasma9.setEstado(derechaO);
    }
    ///fantasma 10
    if (fantasma10.getDraw().getPosition().x == 6415)
    {
        fantasma10.setEstado(izquierdaO);
    }
    if (fantasma10.getDraw().getPosition().x == 5800)
    {
        fantasma10.setEstado(derechaO);
    }
    ///fantasma 11
    if (fantasma11.getDraw().getPosition().x == 7000)
    {
        fantasma11.setEstado(izquierdaO);
    }
    if (fantasma11.getDraw().getPosition().x == 6500)
    {
        fantasma11.setEstado(derechaO);
    }
    ///fantasma 12
    if (fantasma12.getDraw().getPosition().x == 7720)
    {
        fantasma12.setEstado(izquierdaO);
    }
    if (fantasma12.getDraw().getPosition().x == 7280)
    {
        fantasma12.setEstado(derechaO);
    }
    ///fantasma 13
    if (fantasma13.getDraw().getPosition().y == 580)
    {
        fantasma13.setEstado(arribaO);
    }
    if (fantasma13.getDraw().getPosition().y == 100)
    {
        fantasma13.setEstado(abajoO);
    }
    ///fantasma 14
    if (fantasma14.getDraw().getPosition().x == 7295)
    {
        fantasma14.setEstado(derechaO);
    }
    if (fantasma14.getDraw().getPosition().x == 8000)
    {
        fantasma14.setEstado(izquierdaO);
    }
    ///fantasma 15
    if (fantasma15.getDraw().getPosition().y == 230 && fantasma15.getDraw().getPosition().x == 8915)
    {
        fantasma15.setEstado(diagonalDerechaArriba);
    }
    if (fantasma15.getDraw().getPosition().y == 30)
    {
        fantasma15.setEstado(diagonalDerechaAbajo);
    }
    if (fantasma15.getDraw().getPosition().y == 230 && fantasma15.getDraw().getPosition().x > 8915 )
    {
        fantasma15.setEstado(izquierdaO);
    }
    ///fantasma 16
    if (fantasma16.getDraw().getPosition().y == 570 && fantasma15.getDraw().getPosition().x >= 8910)
    {
        fantasma16.setEstado(izquierdaO);
    }
    if (fantasma16.getDraw().getPosition().x == 8410)     /// -500
    {
        fantasma16.setEstado(diagonalDerechaArriba);
    }
    if (fantasma16.getDraw().getPosition().y == 300)
    {
        fantasma16.setEstado(diagonalDerechaAbajo);
    }
    ///fantasma 17
    if (fantasma17.getDraw().getPosition().y == 600)
    {
        fantasma17.setEstado(arribaO);
    }
    if (fantasma17.getDraw().getPosition().y == 0)
    {
        fantasma17.setEstado(abajoO);
    }
    ///fantasma 18
    if (fantasma18.getDraw().getPosition().x == 10010)
    {
        fantasma18.setEstado(derechaO);
    }
    if (fantasma18.getDraw().getPosition().x == 10010 + 500)
    {
        fantasma18.setEstado(izquierdaO);
    }
    ///fantasma 19
    if (fantasma19.getDraw().getPosition().x == 10720)
    {
        fantasma19.setEstado(izquierdaO);
    }
    if (fantasma19.getDraw().getPosition().x == 10720 - 500)
    {
        fantasma19.setEstado(derechaO);
    }
    ///fantasma 20
    if (fantasma20.getDraw().getPosition().x == 11010)
    {
        fantasma20.setEstado(diagonalDerechaArriba);
    }
    if (fantasma20.getDraw().getPosition().y == 50)
    {
        fantasma20.setEstado(diagonalIzquierdaAbajo);
    }
    ///fantasma 21
    if (fantasma21.getDraw().getPosition().x == 11410)
    {
        fantasma21.setEstado(diagonalIzquierdaArriba);
    }
    if (fantasma21.getDraw().getPosition().y == 50)
    {
        fantasma21.setEstado(diagonalDerechaAbajo);
    }
    ///fantasma 22
    if (fantasma22.getDraw().getPosition().y == 600)
    {
        fantasma22.setEstado(arribaO);
    }
    if (fantasma22.getDraw().getPosition().y == 300)
    {
        fantasma22.setEstado(abajoO);
    }
    ///fantasma 23
    if (fantasma23.getDraw().getPosition().x == 11010)
    {
        fantasma23.setEstado(derechaO);
    }
    if (fantasma23.getDraw().getPosition().x == 11010 + 500)
    {
        fantasma23.setEstado(izquierdaO);
    }
    ///fantasma 24
    if (fantasma24.getDraw().getPosition().x == 6730)
    {
        fantasma24.setEstado(izquierdaO);
    }
    if (fantasma24.getDraw().getPosition().x == 6730 - 500)
    {
        fantasma24.setEstado(derechaO);
    }
    ///---------------------------------------------------------------
    /// calavera 1
    if (skull.getDraw().getPosition().x == 12600)
    {
        skull.setEstado(calaveraDerecha);
    }
    if (skull.getDraw().getPosition().x == 12600 + 600)
    {
        skull.setEstado(calaveraIzquierda);
    }
    /// calavera 3
    if (skull3.getDraw().getPosition().x == 12600 + 600)
    {
        skull3.setEstado(calaveraIzquierda);
    }
    if (skull3.getDraw().getPosition().x == 12600)
    {
        skull3.setEstado(calaveraDerecha);
    }
    /// calavera 4
    if (skull4.getDraw().getPosition().x == 12600)
    {
        skull4.setEstado(calaveraDerecha);
    }
    if (skull4.getDraw().getPosition().x == 12600 + 600)
    {
        skull4.setEstado(calaveraIzquierda);
    }
    /// calavera 5
    if (skull5.getDraw().getPosition().x == 12600 + 600)
    {
        skull5.setEstado(calaveraIzquierda);
    }
    if (skull5.getDraw().getPosition().x == 12600)
    {
        skull5.setEstado(calaveraDerecha);
    }

}


bool gamePlay::getGameOver()
{
    return gameOver;
}
float gamePlay::getXpersonaje()
{
    return pp.getX();
}

void gamePlay::reset()
{
    fuente.loadFromFile("game_over.ttf"); ///Le cargo la fuente de texto que quiero usar.
    textoContador.setFont(fuente); ///Seteo la fuente al texto
    textoContador2.setFont(fuente);
    textoContador.setCharacterSize(50); ///Selecciono el tamaño de los caracteres
    textoContador2.setCharacterSize(50);
    textoContador.setPosition(130, 0);
    textoContador2.setPosition(5, 0);
    vidas.setFont(fuente);
    vidas2.setFont(fuente);
    vidas.setCharacterSize(50);
    vidas2.setCharacterSize(50);
    vidas.setPosition(5, 50);
    vidas2.setPosition(100, 50);
    textoVida.setFont(fuente);
    textoVida.setCharacterSize(50);
    textoVida.setString("Perdiste una vida! ");
    textoVida.setPosition(-200,-200);
    vueltaAlMenu.setFont(fuente);
    vueltaAlMenu.setCharacterSize(70);
    vueltaAlMenu.setString("Vuelva al menu >ESC<");
    vueltaAlMenu.setPosition(-100,-200);
    pp.reset();
    em.reset();
    dp.reset();
    for(int x=0; x<10; x++)
    {
        coinBronce[x].setEstado(ExisteBronce);
    }
    for(int x=0; x<5; x++)
    {
        coinPlata[x].setEstado(ExistePlata);
    }
    for(int x=0; x<10; x++)
    {
        coinOro[x].setEstado(ExisteOro);
    }
    power.setEstado(true);
    monedas=0;
    gameOver=false;
    view=1;
    gamePaused=false;
    pauseView=false;
    bossFight=false;

    contadorIntentos1.setFont(fuente);
    contadorIntentos1.setCharacterSize(50);
    contadorIntentos2.setFont(fuente);
    contadorIntentos2.setCharacterSize(50);
    contadorIntentos1.setPosition(5, 100);
    contadorIntentos2.setPosition(120, 100);
   musicJuego.play();
}

void gamePlay::stopMusic(){
   musicJuego.stop();
    musicFinalBoss.stop();
    musicMuerte.stop();
}
