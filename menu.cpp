#include "menu.h"
#include <SFML/Audio.hpp>

MainMenu::MainMenu(float width, float height)
{
    if(!fuente.loadFromFile("game_over.ttf")) ///le cargo la fuente
    {
        cout<<"NO SE ENCONTRO LA FUENTE";
    }
    ///JUGAR
    mainMenu[0].setFont(fuente);
    mainMenu[0].setFillColor(Color::White); ///Selecciona el color de texto
    mainMenu[0].setString("Jugar");
    mainMenu[0].setCharacterSize(90);
    mainMenu[0].setPosition(400, 200);

    ///OPCIONES
    mainMenu[1].setFont(fuente);
    mainMenu[1].setFillColor(Color::White);
    mainMenu[1].setString("Opciones");
    mainMenu[1].setCharacterSize(90);
    mainMenu[1].setPosition(400, 300);

    ///ACERCA
    mainMenu[2].setFont(fuente);
    mainMenu[2].setFillColor(Color::White);
    mainMenu[2].setString("Acerca");
    mainMenu[2].setCharacterSize(90);
    mainMenu[2].setPosition(400, 400);

    ///SALIR
    mainMenu[3].setFont(fuente);
    mainMenu[3].setFillColor(Color::White);
    mainMenu[3].setString("Salir");
    mainMenu[3].setCharacterSize(90);
    mainMenu[3].setPosition(400, 500);

    MainMenuSelected = 0; ///pongo 0 como la opcion inicial

    bufferMenu.loadFromFile("Menu.wav");
    soundMenu.setBuffer(bufferMenu);
    soundMenu.setVolume(10);
}

MainMenu::~MainMenu()
{

}

///DRAW

void MainMenu::draw(RenderWindow& window){
    for(int i=0; i < Max_main_menu; i++){
        window.draw(mainMenu[i]);
    }
}

///Mover arriba
void MainMenu::MoveUp()
{
    if(MainMenuSelected - 1 >= 0){
        soundMenu.play();
        mainMenu[MainMenuSelected].setFillColor(Color::White); ///Vuelve a setear en blanco la opcion anterior

        MainMenuSelected--;
        if(MainMenuSelected == -1){
            MainMenuSelected = 2; ///setea la opcion a 2 si se pasa para arriba
        }
        mainMenu[MainMenuSelected].setFillColor(Color::Blue);///setea a color azul la opcion seleccionada
    }
}

///Mover abajo
void MainMenu::MoveDown()
{
    soundMenu.play();
    if(MainMenuSelected + 1 <= Max_main_menu){
        mainMenu[MainMenuSelected].setFillColor(Color::White);
        MainMenuSelected++;

        if(MainMenuSelected == 4){
            MainMenuSelected = 3; ///si se pasa para abajo lo devuelve a la opcion 3
        }
        mainMenu[MainMenuSelected].setFillColor(Color::Blue);

    }
}
