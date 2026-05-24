/*
 * IMS Projekt - Modelovani pozaru pomoci celularniho automatu
 * Autori: Pavel Sklenar (xsklen12), Matej Hlavka (xhlavk08)
 */

using namespace std;

class singleCell {
public:
    singleCell();
    void setStateToCell(int i, int j, int state, int sizeOfCell);
    void currentCellState(int state);
    void vegetationSpread(int i, int j, int vegetation);
    void densitySpread(int i, int j, int density);
    void altitudeSpread(int i, int j, int altitude);
    int i;
    int j;
    int state;
    int vegetation;
    double ph; //vyska stromu(keru), rozsah <0,1>, cim vyssi cislo, tim vyssi strom je
    int density;
    int altitude;
    int sizeOfCell;
};
