/*
 * IMS Projekt - Modelovani pozaru pomoci celularniho automatu
 * Autori: Pavel Sklenar (xsklen12), Matej Hlavka (xhlavk08)
 */

#include <iostream>
#include <cstdlib>
#include <math.h>
#include <ctime>
#include <unistd.h>
#include "cellsAreaMap.h"

/*Konstruktor mapy(bunek celularniho automatu)
  Parametry: int width - sirka matice
            int height - vyska matice
            int Time - cas simulace(koncovy)
            int p0 - pravdepodobnost, ze sousedni bunky zacnou horet v dalsim kroku simulace
            int c1 - nastavitelny koeficient pro pw
            int c2 - nastavitelny koeficient pro pw
            int as - nastavitelny koeficient pro ps
            int windspeed - rychlost vetru v m/s
            int terrainslope - sklon terenu
            int fireangle - uhel mezi ohnem a vetrem
  Účel: Vytvoreni mapy
  */
cellsAreaMap::cellsAreaMap(int width, int height, int Time, double p0, double c1, double c2, double as, double windspeed, double terrainslope, double fireangle, int isTerrainSlope, int isHeightRequired){
    this->width = width;
    this->height = height;
    this->Time = Time;
    this->p0 = p0;
    this->c1 = c1;
    this->c2 = c2;
    this->as = as;
    this->isTerrainSlope = isTerrainSlope;
    this->isHeightRequired = isHeightRequired;
    this->windspeed = windspeed;
    this->terrainslope = terrainslope;
    this->fireangle = fireangle;
    currentFirePercentageOfArea = 1/width*height;
    currentBurntArea = 0;
    wildFireArea.reserve(Time);
    wildFireArea.push_back(currentBurntArea);
    wildFirePercentage.reserve(Time);
    wildFirePercentage.push_back(currentFirePercentageOfArea);

    cellsMap.reserve(this->width);
    tmpAreaOfCells.reserve(this->width);
}

/*
*  Funkce: fillMapWithStates
*  Účel: vyplneni mapy vegetaci, hustotou a nadmorskou vyskou.
*/
void cellsAreaMap::fillMapWithStates(){
    singleCell tmpCell;
    for(int i = 0; i < width; i++){
        for(int j = 0; j < height; j++){
            if((j == 2) && (i > 14) && (i < 18)){
                tmpCell.setStateToCell(i, j, BURNING, 0.1);
            }else{
                if((j== 29) && (i%2 == 0) && (i%3 == 0)){
                  tmpCell.setStateToCell(i, j, WITHOUTFUEL, 0.1);
                }else{
                  if(((i%2 == 0) && (j == 28)) || ((i%5 == 0) && (j == 27)) || ((i%10 == 0) && (j == 26)) || ((i%20 == 0) && (j == 25)) || ((i%30 == 0) && (j == 24))
                  || ((i%15 == 0) && (j == 20)) || ((i%4 == 0) && (j == 16)) || ((i%6 == 0) && (j == 12)) || ((i%7 == 0) && (j == 8)) || ((i%9 == 0) && (j == 3))) {
                      tmpCell.setStateToCell(i, j, WITHOUTFUEL, 0.1);
                  }else{
                      tmpCell.setStateToCell(i, j, NOTBURNED, 0.1);
                  }
                }
            }
            cellsMap.push_back(tmpCell);
            tmpAreaOfCells.push_back(tmpCell);
        }
    }
}

/*
 * Funkce: fillMapWithVegetation
 * Účel: vyplnit mapu vegetaci
*/
void cellsAreaMap::fillMapWithVegetation(){
    for(int i = 0; i < width; i++){
        for(int j = 0; j < height; j++){
            if(((i%4 == 0) && (j == 28)) || ((i%8 == 0) && (j == 27)) || ((i%3 == 0) && (j == 26)) || ((i%5 == 0) && (j == 25)) || ((i%9 == 0) && (j == 24))
            || ((i%7 == 0) && (j == 20)) || ((i%5 == 0) && (j == 16)) || ((i%2 == 0) && (j == 12)) || ((i%6 == 0) && (j == 8)) || ((i%12 == 0) && (j == 3))) {
                cellsMap[i + j * height].vegetation = 0.4; //krovi
                cellsMap[i + j * height].ph = 0.91; //krovi je mensi, je rychlejsi co se tyce vzplanuti ==> vyssi hodnota
            }else{
              if(((i%2 == 0) && (j == 28)) || ((i%5 == 0) && (j == 27)) || ((i%10 == 0) && (j == 26)) || ((i%20 == 0) && (j == 25)) || ((i%30 == 0) && (j == 24))
              || ((i%15 == 0) && (j == 20)) || ((i%4 == 0) && (j == 16)) || ((i%6 == 0) && (j == 12)) || ((i%7 == 0) && (j == 8)) || ((i%9 == 0) && (j == 3))) {
                  cellsMap[i + j * height].vegetation = -0.4; //puda
                    cellsMap[i + j * height].ph = 0;
              }else{
                  cellsMap[i + j * height].vegetation = 0.4; //lesy
                  cellsMap[i + j * height].ph = 0.82;  //nizsi hodnota pro stromy, viz. clanek o pozaru v parku Parnitha (https://www.researchgate.net/publication/262993744_Wildland_fire_spread_modelling_using_cellular_automata_Evolution_in_large-scale_spatially_heterogeneous_environments_under_fire_suppression_tactics)
              }
            }
        }
    }
}


/*
 * Funkce: fillMapWithAltitude
 * Účel: vyplnit mapu vegetaci
*/
void cellsAreaMap::fillMapWithAltitude(){
    for(int i = 0; i < width; i++){
        for(int j = 0; j < height; j++){
              if(((i % 8 == 0) || (i % 4 == 0))){
                  cellsMap[i + j * width].altitude = 0.5; //kopec[km]
              }else{
                  cellsMap[i + j * width].altitude = 0.300; //rovina[km]
              }
        }
    }
}


/*
 * Funkce: fillMapWithDensity
 * Účel: vyplnit mapu nadmorskymi vyskami
 */
void cellsAreaMap::fillMapWithDensity(){
  for(int i = 0; i < width; i++){
      for(int j = 0; j < height; j++){
        if(((i > 8) || (i < 20)) && ((j > 0) || (j < 14))){
            cellsMap[i + j * width].density = 0.3; //vegetace je husta
        }else{
            if(((i % 8 == 0) || (i % 6 == 0)) && ((j > 14) || (j < 30))){
                cellsMap[i + j * width].density = -0.3; //ridka vegetace
            }else{
                cellsMap[i + j * width].density = 0; //normalni vegetace
            }
        }
      }
  }
}

/*
*Funkce: mapUpdate
* Argumenty: zadne
* Účel: zmenit stavy v matici na stavy nove
*/
void cellsAreaMap::mapUpdate(){
  singleCell cellTmp;
  double currentWildfirePercent = 0;
  double area = 0;
  for(int i = 0; i < this->width; i++){
      for(int j = 0; j < this->height; j++){
        double randomNumber = rand() % 100 + 1;
        double pw = exp(this->windspeed*(this->c1+this->c2*(cos(this->fireangle) - 1)));
        if(this->isTerrainSlope == 1){
          if(i == j){
            this->terrainslope = atan((this->cellsMap[i + j * height].altitude - this->cellsMap[(i + 1) + j * height].altitude)/sqrt(2)); //velikost bunky je 1, neni potreba delit
          }else{
            this->terrainslope = atan((this->cellsMap[i + j * height].altitude - this->cellsMap[(i + 1) + j * height].altitude)); //velikost bunky je 1, neni potreba delit
          }
        }
        double pburn;
        if(this->isHeightRequired == 1){
          double pheight = this->cellsMap[i + j * height].ph;
          double ps = exp(this->as*this->terrainslope);
          pburn = this->p0*(1 + this->cellsMap[i + j * height].vegetation)*(1 + this->cellsMap[i + j * height].density)*pw*ps*pheight;
        }else{
          double ps = exp(this->as*this->terrainslope);
          pburn = this->p0*(1 + this->cellsMap[i + j * height].vegetation)*(1 + this->cellsMap[i + j * height].density)*pw*ps;
        }
        
        pburn *= 100;
        if(pburn > 100){
          pburn = 100;
        }
        if(this->cellsMap[i + j * height].state == 1){ //bunka bez paliva
              this->tmpAreaOfCells[i + j * height].state = 1;
        }

        if(this->cellsMap[i + j * height].state == 3){ //bunka, ktera hori, v pristim kroku dohori
              this->tmpAreaOfCells[i + j * height].state = 4;
        }
        if(this->cellsMap[i + j * width].state == 4){ //bunka, ktera dohorela nemeni svuj stav
              this->tmpAreaOfCells[i + j * height].state = 4;
        }

        /* Tyto pravidla jsou popsany v protokolu, viz sekce 3.2 druhe pravidlo */
        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[(i+1) + (j+1) * height].state == 2)){
              if(randomNumber <= pburn){
                  if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                  }else{
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 3;
                  }
              }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[(i+1) + (j-1) * height].state == 2)){
              if(randomNumber <= pburn){
                  if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                  }else{
                      this->tmpAreaOfCells[(i+1) + (j-1) * height].state = 3;
                  }
              }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[(i-1) + (j+1) * height].state == 2)){
              if(randomNumber <= pburn){
                  if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                  }else{
                      this->tmpAreaOfCells[(i-1) + (j+1) * height].state = 3;
                  }
              }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[(i-1) + (j-1) * height].state == 2)){
              if(randomNumber <= pburn){
                  if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                  }else{
                      this->tmpAreaOfCells[(i-1) + (j-1) * height].state = 3;
                  }
              }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[(i-1) + j * height].state == 2)){
              if(randomNumber <= pburn){
                  if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                  }else{
                      this->tmpAreaOfCells[(i-1) + j * height].state = 3;
                 }
              }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[(i+1) + j * height].state == 2)){
             if(randomNumber <= pburn){
                 if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                     this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                 }else{
                     this->tmpAreaOfCells[(i+1) + j * height].state = 3;
                }
              }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[i + (j+1) * height].state == 2)){
              if(randomNumber <= pburn){
                if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                    this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                }else{
                    this->tmpAreaOfCells[i + (j+1) * height].state = 3;
              }
             }
        }

        if((this->cellsMap[i + j * height].state == 3) && (this->cellsMap[i + (j-1) * height].state == 2)){
              if(randomNumber <= pburn){
                  if(((i - 1) < 0) || ((i+1) > this->width) || ((j - 1) < 0) || ((j + 1) > this->height)){
                      this->tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                  }else{
                      this->tmpAreaOfCells[i + (j-1) * height].state = 3;
                  }
              }
        }
      }
  }

  //kopirovani do docasne matice
  for(int i = 0; i < this->width; i++) {
      for(int j = 0; j < this->height; j++){
          cellTmp = this->tmpAreaOfCells[i + j * this->height];
          this->cellsMap[i + j * this->height].currentCellState(cellTmp.state);
          if(cellTmp.state == 4){ //bunka shorela
              currentWildfirePercent++;
              area += 1;
          }
      }
  }
  currentBurntArea = area;
  currentFirePercentageOfArea = currentWildfirePercent/((double)width * (double)height);
  currentFirePercentageOfArea *= 100; //procentualni vyjadreni zatim vyhorele oblasti
  this->wildFirePercentage.push_back(currentFirePercentageOfArea); //pushnuti do vektoru
  this->wildFireArea.push_back(currentBurntArea); //pushnuti do vektoru
}
