/*
 * IMS Projekt - Modelovani pozaru pomoci celularniho automatu
 * Autori: Pavel Sklenar (xsklen12), Matej Hlavka (xhlavk08)
 */

#include <vector>
#include "singleCell.h"

#define WITHOUTFUEL 1 // tento stav maji bunky, ktere nemohou horet
#define NOTBURNED 2 // bunky mohou horet, ale jeste se k nim ohen nedostal
#define BURNING 3 // bunky, ktere hori(prave ted)
#define BURNED 4 // bunky, ktere uz dohoreli

using namespace std;

class cellsAreaMap {
public:
    cellsAreaMap(int, int, int, double, double, double, double, double, double, double, int, int);
    void fillMapWithStates();
    void fillMapWithVegetation();
    void fillMapWithDensity();
    void fillMapWithAltitude();
    void mapUpdate();

    int width;
    int height;
    int Time;
    double p0;
    double c1;
    double c2;
    double as;
    int isTerrainSlope;
    int isHeightRequired;
    double windspeed;
    double terrainslope;
    double fireangle;
    int currentTime;
    double currentFirePercentageOfArea;
    double currentBurntArea;
    std::vector<singleCell> cellsMap;
    std::vector<singleCell> tmpAreaOfCells;
    std::vector<double> wildFirePercentage;
    std::vector<double> wildFireArea;
};
