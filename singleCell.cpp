/*
 * IMS Projekt - Modelovani pozaru pomoci celularniho automatu
 * Autori: Pavel Sklenar (xsklen12), Matej Hlavka (xhlavk08)
 */

#include "singleCell.h"

/* Konstruktor bunky celularniho automatu */
singleCell::singleCell(){
    i = 0;
    j = 0;
    state = 0;
    vegetation = 0;
    density = 0;
    altitude = 0;
    sizeOfCell = 0;
    ph = 0;
};

/* Funkce: setStateToCell
   Parametry: int i - horizontalni pozice v matici
             int j - vertikalni pozice v matici
             int state - stav, na ktery chceme bunku na pozici i,j zmenit
             int vegetation - typ vegetace(viz tabulka v dokumentaci)
             int density - hustota vegetace (viz tabulka v dokumentaci)
             int altitude - nadmorska vyska
             int sizeOfCell - velikost bunky(1km)
   Ucel: nastaveni hustoty, typu vegetace, nadmorske vysky, stavu sousednich bunek
*/
void singleCell::setStateToCell(int i, int j, int state, int sizeOfCell){
    this->i = i;
    this->j = j;
    this->state = state;
    this->sizeOfCell = sizeOfCell;
}

/* Funkce: vegetationSpread
   Parametry: int i - horizontalni pozice v matici
             int j - vertikalni pozice v matici
             int vegetation - hodnota vegetace dle tabulky v protokolu
   Ucel: nastaveni typu vegetace v bunce
*/
void singleCell::vegetationSpread(int i, int j, int vegetation){
    this->i = i;
    this->j = j;
    this->vegetation = vegetation;
}

/* Funkce: densitySpread
   Parametry: int i - horizontalni pozice v matici
             int j - vertikalni pozice v matici
             int density - hodnota hustoty vegetace v bunce
   Ucel: nastaveni hustoty vegetace v bunce
*/
void singleCell::densitySpread(int i, int j, int density){
    this->i = i;
    this->j = j;
    this->density = density;
}

/* Funkce: altitudeSpread
   Parametry: int i - horizontalni pozice v matici
             int j - vertikalni pozice v matici
             int altitude - hodnota nadmorske vysky v bunce
   Ucel: nastaveni hustoty vegetace v buňce
*/
void singleCell::altitudeSpread(int i, int j, int altitude){
    this->i = i;
    this->j = j;
    this->altitude = altitude;
}

/* Funkce: setState
   Parametr: int state = stav, na ktery chceme aktualni bunku zmenit
   Ucel: zmena stavu aktualni bunky
 */
void singleCell::currentCellState(int state){
    this->state = state;
}
