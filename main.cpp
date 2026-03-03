#include <SFML/Graphics.hpp>
#include "personaje.h"
#include "gamePlay.h"
#include "Mapa.h"
#include "menu.h"
#include <iostream>
#include <cstdlib>

using namespace sf;

int main()
{
    /// inicializacion de la ventana
    RenderWindow MENU(VideoMode(960, 720), "MENU PRINCIPAL", Style::Default);
    MainMenu mainMenu(MENU.getSize().x, MENU.getSize().y);
    sf::RectangleShape fondo; ///hago una forma rectangular para el fondo
    fondo.setSize(sf::Vector2f(960, 720));
    sf::Texture MainmenuTexture;
    MainmenuTexture.loadFromFile("BackGround.jpg");
    fondo.setTexture(&MainmenuTexture);
    sf::RectangleShape fondoAcerca;
    fondoAcerca.setSize(sf::Vector2f(960, 720));
    sf::Texture TexturaAcerca;
    TexturaAcerca.loadFromFile("AcercaDe.png");
    fondoAcerca.setTexture(&TexturaAcerca);
    gamePlay gp;
    gp.inicializacionMapa();
//    sf::Music musicMenu;
  //  musicMenu.openFromFile("MusicaMenu.wav");
   // musicMenu.play();
    //musicMenu.setLoop(true);

    while(MENU.isOpen()) ///GAME LOOP DEL MENU
    {
        Event event;
        while (MENU.pollEvent(event))
        {
            if(event.type == Event::Closed)
            {
                MENU.close();
            }

            if(event.type == Event::KeyReleased)
            {
                if(event.key.code == Keyboard::Up)
                {
                    mainMenu.MoveUp();
                    break;
                }
                if(event.key.code == Keyboard::Down)
                {
                    mainMenu.MoveDown();
                    break;
                }
                if(event.key.code == Keyboard::Return)
                {
                    sf::RenderWindow window(sf::VideoMode(1200, 620), "MI PRIMER JUEGO");
                    sf::View view1(sf::FloatRect(0.f, 0.f, 1200.f, 620.f));
                    window.setFramerateLimit(60);
                    sf::RenderWindow Opciones(VideoMode(960, 720), "OPCIONES");
                    sf::RenderWindow Acerca(VideoMode(960, 720), "ACERCA");

                    gp.reset();
                    int x = mainMenu.mainMenuPressed();
                    if(x==0)
                    {
                        while (window.isOpen()) ///GAME LOOP DEL JUEGO
                        {
                            sf::Event aevent;
                            while(window.pollEvent(aevent))
                            {
                                if(aevent.type == Event::Closed)
                                {
                                    window.close();
                                }
                                if(aevent.type == Event::KeyPressed)
                                {
                                    if(aevent.key.code == Keyboard::Escape)
                                    {
                                        window.close();
                                    }
                                }
                            }
//                            musicMenu.pause();
                            gp.cmd();
                            gp.update();
                           if(gp.getGameOver()==false){

                        ///PERSONAJE VIVO
                            if(gp.getXpersonaje()>=12980||gp.getView()==0){
                                view1.move(0, 0);

                            }else{
                            view1.move(5, 0);
                            }
                            window.setView(view1);
                            Opciones.close();
                            Acerca.close();
                            window.clear();
                            gp.draw(window);
                            window.display();
                           }else if(gp.getGameOver()==true) {

                            /// PERSONAJE MUERE FIN DEL JUEGO;
                            std::cout<<"FIN DEL JUEGO"<<std::endl;
                           }
                        }
                        gp.stopMusic();
//                        musicMenu.play();
                    }
                    if(x == 1)
                    {
                        while (Opciones.isOpen()) ///GAME LOOP DE OPCIONES
                        {
                            Event aevent;
                            while(Opciones.pollEvent(aevent))
                            {
                                if(aevent.type == Event::Closed)
                                {
                                    Opciones.close();
                                }
                                if(aevent.type == Event::KeyPressed)
                                {
                                    if(aevent.key.code == Keyboard::Escape)
                                    {
                                        Opciones.close();
                                    }
                                }
                            }
                            window.close();
                            Opciones.clear();
                            Acerca.close();

                            Opciones.display();
                        }
                    }
                    if(x == 2)
                    {
                        while (Acerca.isOpen()) ///GAME LOOP DE ACERCA
                        {
                            Event aevent;
                            while(Acerca.pollEvent(aevent))
                            {
                                if(aevent.type == Event::Closed)
                                {
                                    Acerca.close();
                                }
                                if(aevent.type == Event::KeyPressed)
                                {
                                    if(aevent.key.code == Keyboard::Escape)
                                    {
                                        Acerca.close();
                                    }
                                }
                            }
                            window.close();
                            Opciones.clear();
                            Acerca.clear();
                            Acerca.draw(fondoAcerca);
                            Acerca.display();
                        }
                    }
                    if(x == 3)
                        MENU.close(); ///CERRAR
                        break;
                }
            }
        }
            MENU.clear();
            MENU.draw(fondo);
            mainMenu.draw(MENU);
            MENU.display();
    }
}
