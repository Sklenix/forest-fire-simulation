/*
 * IMS Projekt - Modelovani pozaru pomoci celularniho automatu
 * Autori: Pavel Sklenar (xsklen12), Matej Hlavka (xhlavk08)
 */

#include <stdlib.h>
#include <iostream>
#include <iomanip>
#include <GL/glut.h>
#include <getopt.h>
#include <GL/glu.h>
#include <GL/gl.h>
#include <regex>
#include <fstream>
#include <unistd.h>
#include <math.h>
#include "cellsAreaMap.h"

using namespace std;

/*Pocatecni inicializace hodnot*/
int height = -1; // vyska matice
int width = -1; //sirka matice
int Time = -1; //cas simulace
double p0 = -1; //pravdepodobnostni promenna p0
double c1 = -1; //koeficient pro pw
double c2 = -1; //koeficient pro pw
double windSpeed = -1; //rychlost vetru v m/s
double as = -1; //koeficient pro naklon terenu
double thetaTerrain = -1; //naklon terenu
double thetaFire = -1; //uhel mezi vetrem a ohnem
int speed = -1; // rychlost simulace
int cmdOutput = -1; //vypsani do terminalu
int glOutput = -1; // vypsani pomoci openGL
int isHeightRequired = -1; // indikacni promenna pro poznani, zda chce uzivatel zapocitavat vysku stromu
int isTerrainSlopeGiven = -1; //indikacni promenna pro poznani, zda chce uzivatel zapocitavat sklon terenu
string fileResults = ""; //soubor pro zapsani statistik
double currentFirePercentageOfArea = 0;

/* Popsani jednotlivych argumentu (jejich zkraceny tvar, i long option tvar(--help,--height, ...)) */
static struct option moznosti[] = {
    {"width",required_argument,0, 'w'},
    {"time",required_argument,0, 't'},
    {"p0",required_argument,0, 'p'},
    {"c1",required_argument,0, 'c'},
    {"c2",required_argument,0, 'd'},
    {"as",required_argument,0, 'a'},
    {"windspeed",required_argument,0, 'v'},
    {"terrainslope",no_argument,0, 'j'},
    {"vegetationHeight",no_argument,0, 'e'},
    {"fireangle",required_argument,0, 'g'},
    {"outfile",required_argument,0, 'o'},
    {"speed",required_argument,0, 's'},
    {"glOutput",no_argument,0, 'z'},
    {"cmdOutput",no_argument,0, 'l'},
    {"help",no_argument,0, 'x'}
};


/*
*  Nazev funkce: helpWriteOut
*  Argumenty funkce: Zadne
*  Ucel funkce: vypsani napovedy
*/
void helpWriteOut(){
    cout << "" << endl;
    cout << "[IMS] Cellular Automata for Wildfire simulation | Help Section" << endl;
    cout << "===================================================================" << endl;
    cout << "Parameters:" << endl;
    cout << "       -w, --width [number]: Total matrix width in kms [by default 30]." << endl;
    cout << "       -t, --time [number]: Total time of simulation in hours [by default 46 hours]." << endl;
    cout << "       -p, --p0 [number]: Probability that a cell in the neighborhood of a burning cell starts burning at the next time step [by default 0,58]." << endl;
    cout << "       -c, --c1 [number]: First adjustable coefficient affecting probability for fire spread through wind(pw) [by default 0,045]." << endl;
    cout << "       -d, --c2 [number]: Second adjustable coefficient affecting probability for fire spread through wind(pw) [by default 0,131]." << endl;
    cout << "       -a, --as [number]: Adjustable coefficient which was find out by empiric way [by default 0,078]." << endl;
    cout << "       -v, --windspeed [number]: Wind speed in m/s [by default 0 m/s]" << endl;
    cout << "       -j, --terrainslope: Simulation calculates with slope of terrain [by default 0], this parameter is without value, it just opens calculations of altitudes." << endl;
    cout << "       -g, --fireangle [number]: Angle between the wind direction and the fire propagation direction [by default 0]." << endl;
    cout << "       -o, --outfile [string]: File for printing out statistics" << endl;
    cout << "       -s, --speed [number]: Speed of simulation, value 1 => super slow simulation, value 10 => normal speed simulation, more than 10 => quick simulation. [by default 2 without slowing down]" << endl;
    cout << "       -z, --glOutput: Graphical representation of simulation." << endl;
    cout << "       -e, --vegetationHeight: Simulation calculates with height of vegetation." << endl;
    cout << "       -l, --cmdOutput: Command line representation of simulation." << endl;
    cout << "       -x, --help: Writes out help." << endl;
    cout << "===================================================================" << endl;
    cout << "" << endl;
    return;
}

/*
*  Nazev funkce: showStatistics
*  Argumenty funkce: mapArea = mapa bunek CA
*  Ucel funkce: vypsani statistik do souboru
*/
void showStatistics(cellsAreaMap mapArea){
    ofstream file;
    if(fileResults != ""){ file.open(fileResults.c_str(), std::ios::out); }
    std::ostream & statistics = (file.is_open() ? file : std::cout); //vybrani, kam vypsat, viz https://stackoverflow.com/questions/56521318/ostream-class-that-outputs-either-on-cout-or-on-a-file
    statistics << "=== Statistiky ===" << endl;
    statistics << "Zkoumaná plocha je 900km2" << endl;
    statistics << "Následující údaje jsou ve formátu [Čas] [Procentální zastoupenost požáru vzhledem k území] [km ctverecni]" << endl;
    for(int j = 0; j < mapArea.wildFirePercentage.size(); j++){
        statistics << j << ".hodin/a | "<< std::setprecision(3) << mapArea.wildFirePercentage[j];
        statistics << "% | " << mapArea.wildFireArea[j]  << "km2" << endl;
    }
}

/*
*  Nazev funkce: showAnimation
*  Argumenty funkce: zadne
*  Ucel funkce: openGL vizualizace simulace
*/
void showAnimation(){
    cellsAreaMap mapArea(width, height, Time, p0, c1, c2, as, windSpeed, thetaTerrain, thetaFire, isTerrainSlopeGiven, isHeightRequired);
    mapArea.fillMapWithStates();
    mapArea.fillMapWithVegetation();
    mapArea.fillMapWithDensity();
    mapArea.fillMapWithAltitude();
    for(int t = 0; t < Time; t++){ //simulovat po Time hodin
        GLfloat sizeCell = 80/mapArea.width;
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0, 60, 60, 0.0, 0.0, 1.0); //viz https://stackoverflow.com/questions/2571402/how-to-use-glortho-in-opengl
        glViewport(0, 0, 800, 800);

        singleCell cellTmp;
        double currentPercentage = 0;
        double area = 0;
        for(int i = 0; i < mapArea.width; i++){
            for(int j = 0; j < mapArea.height; j++){
              double randomNumber = rand() % 100 + 1;
              double pw = exp(mapArea.windspeed*(mapArea.c1+mapArea.c2*(cos(mapArea.fireangle) - 1)));
              if(isTerrainSlopeGiven == 1){
                if(i == j){
                  mapArea.terrainslope = atan((mapArea.cellsMap[i + j * height].altitude - mapArea.cellsMap[(i + 1) + j * height].altitude)/sqrt(2)); //velikost bunky je 1, neni potreba delit
                }else{
                  mapArea.terrainslope = atan((mapArea.cellsMap[i + j * height].altitude - mapArea.cellsMap[(i + 1) + j * height].altitude)); //velikost bunky je 1, neni potreba delit
                }
              }
              double pburn;
              if(mapArea.isHeightRequired == 1){
                double pheight = mapArea.cellsMap[i + j * height].ph;
                double ps = exp(mapArea.as*mapArea.terrainslope);
                pburn = mapArea.p0*(1 + mapArea.cellsMap[i + j * height].vegetation)*(1 + mapArea.cellsMap[i + j * height].density)*pw*ps*pheight;
              }else{
                double ps = exp(mapArea.as*mapArea.terrainslope);
                pburn = mapArea.p0*(1 + mapArea.cellsMap[i + j * height].vegetation)*(1 + mapArea.cellsMap[i + j * height].density)*pw*ps;
              }
              pburn *= 100;
              if(pburn > 100){
                pburn = 100;
              }
              if(mapArea.cellsMap[i + j * height].state == 1){ //bunka bez paliva
                    mapArea.tmpAreaOfCells[i + j * height].state = 1;
              }

              if(mapArea.cellsMap[i + j * height].state == 3){ //bunka, ktera hori, v pristim kroku dohori
                    mapArea.tmpAreaOfCells[i + j * height].state = 4;
              }
              if(mapArea.cellsMap[i + j * width].state == 4){ //bunka, ktera dohorela nemeni svuj stav
                    mapArea.tmpAreaOfCells[i + j * height].state = 4;
              }

              /* Tyto pravidla jsou popsany v protokolu, viz sekce 3.2 druhe pravidlo */
              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[(i+1) + (j+1) * height].state == 2)){
                    if(randomNumber <= pburn){
                        if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                        }else{
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 3;
                        }
                    }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[(i+1) + (j-1) * height].state == 2)){
                    if(randomNumber <= pburn){
                        if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                        }else{
                            mapArea.tmpAreaOfCells[(i+1) + (j-1) * height].state = 3;
                        }
                    }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[(i-1) + (j+1) * height].state == 2)){
                    if(randomNumber <= pburn){
                        if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                        }else{
                            mapArea.tmpAreaOfCells[(i-1) + (j+1) * height].state = 3;
                        }
                    }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[(i-1) + (j-1) * height].state == 2)){
                    if(randomNumber <= pburn){
                        if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                        }else{
                            mapArea.tmpAreaOfCells[(i-1) + (j-1) * height].state = 3;
                        }
                    }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[(i-1) + j * height].state == 2)){
                    if(randomNumber <= pburn){
                        if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                        }else{
                            mapArea.tmpAreaOfCells[(i-1) + j * height].state = 3;
                       }
                    }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[(i+1) + j * height].state == 2)){
                   if(randomNumber <= pburn){
                       if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                           mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                       }else{
                           mapArea.tmpAreaOfCells[(i+1) + j * height].state = 3;
                      }
                    }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[i + (j+1) * height].state == 2)){
                    if(randomNumber <= pburn){
                      if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                          mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                      }else{
                          mapArea.tmpAreaOfCells[i + (j+1) * height].state = 3;
                    }
                   }
              }

              if((mapArea.cellsMap[i + j * height].state == 3) && (mapArea.cellsMap[i + (j-1) * height].state == 2)){
                    if(randomNumber <= pburn){
                        if(((i - 1) < 0) || ((i+1) > mapArea.width) || ((j - 1) < 0) || ((j + 1) > mapArea.height)){
                            mapArea.tmpAreaOfCells[(i + 1) + (j + 1) * height].state = 4;
                        }else{
                            mapArea.tmpAreaOfCells[i + (j-1) * height].state = 3;
                        }
                    }
              }
            }

        }

        //kopirovani do docasne matice
        for(int i = 0; i < mapArea.width; i++) {
            for(int j = 0; j < mapArea.height; j++){
              if(mapArea.cellsMap[i + j * mapArea.height].state == 3){
                  glColor3f(1.0, 0.0, 0.0);//cervena ==> hori
              }else if(mapArea.cellsMap[i + j * mapArea.height].state == 2){
                  glColor3f(0.0, 0.5, 0.0);// zelena ==> vegetace
              }else if(mapArea.cellsMap[i + j * mapArea.height].state == 4){
                  glColor3f(0.0, 0.0, 0.0);//cerna ==> shoreno
              }else if(mapArea.cellsMap[i + j * mapArea.height].state == 1){
                  glColor3f(0.5,0.5,0.5);//seda ==> bunky, ktere nemohou horet
              }
              cellTmp = mapArea.tmpAreaOfCells[i + j * mapArea.height];
              mapArea.cellsMap[i + j * mapArea.height].currentCellState(cellTmp.state);

              if(cellTmp.state == 4){ //bunka shorela
                  currentPercentage += 1;
                  area += 1;
              }

                glBegin(GL_QUADS); //budeme vytvaret ctverce ze 4 bodu
                glVertex2f(sizeCell*j,sizeCell*i);
                glVertex2f(sizeCell*(j+1),sizeCell*i);
                glVertex2f(sizeCell*(j+1),sizeCell*(i+1));
                glVertex2f(sizeCell*j,sizeCell*(i+1));
                glEnd();

            }
        }
        currentFirePercentageOfArea = currentPercentage/((double)width * (double)height) * 100; //procentualni vyjadreni zatim vyhorele oblasti
        mapArea.wildFirePercentage.push_back(currentFirePercentageOfArea);
        mapArea.wildFireArea.push_back(area);
        glutSwapBuffers();
        sleep(speed);
    }
    showStatistics(mapArea);
}

/*Nazev funkce: prevod
*  Argumenty funkce: 1. int hodnota - hodnota, kterou chceme prevest
*  Dokumentace: https://www.techonthenet.com/c_language/standard_library_functions/stdlib_h/strtol.php
*  Ucel funkce: prevod optarg na long integer
*/
long int prevod(char * hodnota) {
    int arg = 0;
    char* ptrStrtol = NULL;
    arg = std::strtol(hodnota, &ptrStrtol, 10); //samotny prevod
    if (arg == 0) { //zachytavani erroru
        if (errno == EINVAL) { //interni chyba konverze
            std::cerr << "Conversion error!" << endl;;
            exit(-1);
        }
        if (errno == ERANGE) { //mimo povoleny interval
          std::cerr << "Given number is out of range!" << endl;;
        }

    }
    return arg;
}

/*-----------Main funkce-----------------*/
int main(int argc, char *argv[]){

  int choice;

  /*Použit getopt_long viz https://www.gnu.org/software/libc/manual/html_node/Getopt-Long-Option-Example.html*/
  /*Pokud vsechny argumenty byly proiterovany getopt vraci -1, pokud je zadan nejaky neexistujici argument, vraci: ?*/
  while ((choice = getopt_long(argc, argv, ":w:t:p:c:d:a:v:g:o:s:jzlxe", moznosti, NULL)) != -1) { //Iterovani pres vsechny argumenty
      switch (choice) { //Rozhodovaci logika

          case 'w': //pri zadani -w, nebo --width
              width = prevod(optarg);
              break;

          case 't': //pri zadani -t, nebo --time
              Time = prevod(optarg);
              break;

          case 'p': //pri zadani -p, nebo --p0
              p0 = atof(optarg);
              break;

          case 'c': //pri zadani -c, nebo --c1
              c1 = atof(optarg);
              break;

          case 'd': //pri zadani -d, nebo --c2
              c2 = atof(optarg);
              break;

          case 'a': //pri zadani -a, nebo --as
              as = atof(optarg);
              break;

          case 'v': //pri zadani -v, nebo --windspeed
              windSpeed = atof(optarg);
              break;

          case 'j': //pri zadani -j, nebo --terrainslope
              isTerrainSlopeGiven = 1;
              break;

          case 'g': //pri zadani -g, nebo --fireangle
              thetaFire = atof(optarg);
              break;

          case 'o': //pri zadani -o, nebo --outfile
              fileResults = optarg;
              break;

          case 's': //pri zadani -s, nebo --speed
              speed = prevod(optarg);
              break;

          case 'z': //pri zadani -z, nebo --glOutput
              glOutput = 1;
              break;

          case 'l': //pri zadani -l, nebo --cmdOutput
              cmdOutput = 1;
              break;

          case 'e': //pri zadani -l, nebo --cmdOutput
              isHeightRequired = 1;
              break;

          case 'x': //pri zadani -x, nebo --help
              helpWriteOut();
              exit(0);
              break;

          case ':':
              switch (optopt) { //vetve pokud jsou volby zadane bez hodnoty
                case 'w': //pri zadani -w, nebo --width
                case 't': //pri zadani -t, nebo --time
                case 'p': //pri zadani -p, nebo --p0
                case 'c': //pri zadani -c, nebo --c1
                case 'd': //pri zadani -d, nebo --c2
                case 'a': //pri zadani -a, nebo --as
                case 'v': //pri zadani -v, nebo --windspeed
                case 'j': //pri zadani -j, nebo --terrainslope
                case 'g': //pri zadani -g, nebo --fireangle
                case 'o': //pri zadani -o, nebo --outfile
                case 's': //pri zadani -s, nebo --speed
                case 'z': //pri zadani -z, nebo --glOutput
                case 'l': //pri zadani -l, nebo --cmdOutput
                case 'x': //pri zadani -x, nebo --help
                    std::cerr << "No value given to -" << (char) optopt << "!" << endl;;
                    exit(-1);
                break;
                  default:
                      break;
              }
              break;
          case '?':
            std::cerr << "Non-existing parameter -" << (char) optopt << " given, watch --help for further information!" << endl;;
            exit(-1);
      }
   }

    if(speed == 0){ //pokud uzivatel nezadal rychlost simulace
      speed = 2;
    }else{ //pokud uzivatel zadal rychlost simulace
          speed = 10/speed;
    }

    if(width == -1){
        width = 30;
    }
    if(height == -1){
        height = width;
    }
    if(Time == -1){
        Time = 46;
    }
    if(p0 == -1){
        p0 = 0.58;
    }
    if(c1 == -1){
        c1 = 0.045;
    }
    if(c2 == -1){
        c2 = 0.131;
    }
    if(windSpeed == -1){
        windSpeed = 0;
    }
    if(as == -1){
        as = 0.078;
    }
    if(thetaTerrain == -1){
        thetaTerrain = 0;
    }
    if(thetaFire == -1){
        thetaFire = 0;
    }

    srand(time(NULL)); //inicializace random generatoru(periodicky)

    if(glOutput == 1){ //pokud uzivatel zadal, ze chce vizualizovat pres opengl
      glutInit(&argc, argv);
      glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
      glutInitWindowSize(800,800);
      glutCreateWindow("Algarve Wildfire Simulation");
      glutDisplayFunc(showAnimation);
      glutMainLoop();
    }else{
      cellsAreaMap mapArea(width, height, Time, p0, c1, c2, as, windSpeed, thetaTerrain, thetaFire, isTerrainSlopeGiven, isHeightRequired);
      mapArea.fillMapWithStates();
      mapArea.fillMapWithVegetation();
      mapArea.fillMapWithDensity();
      mapArea.fillMapWithAltitude();
      for(int l = 0; l < Time; l++){
          if(cmdOutput == 1){
            for(int i = 0; i < mapArea.width; i++){
                for (int j = 0; j < mapArea.height; j++){
                    if(mapArea.cellsMap[i + j * mapArea.width].state == 3){
                        cout << "\033[1;31m" << mapArea.cellsMap[i + j * mapArea.width].state  << " \033[0m "; //horici cervene
                    }else if(mapArea.cellsMap[i + j * mapArea.width].state == 4){
                        cout << "\033[1;37m" << mapArea.cellsMap[i + j * mapArea.width].state  << " \033[0m "; //shorele bile
                    }else if(mapArea.cellsMap[i + j * mapArea.width].state == 1){
                        cout << "\033[1;46m" << mapArea.cellsMap[i + j * mapArea.width].state  << " \033[0m "; // pude zmenit pozadi
                    }else{
                        cout << "\033[1;32m" << mapArea.cellsMap[i + j * mapArea.width].state  << " \033[0m "; //vegetace je zelena
                    }
                }
                cout << endl;
            }
            if(l == Time-1){
            }else{
              for(int k = 0; k < mapArea.width; k++){
                  cout << "\033[F"; //vraceni kurzoru na zacatek
              }
            }
              sleep(speed);
          }
          mapArea.mapUpdate();
      }
      showStatistics(mapArea);
  }
    return EXIT_SUCCESS;
}
