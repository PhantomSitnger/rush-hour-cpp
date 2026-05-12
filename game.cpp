//============================================================================
// Name        : game.cpp - Rush Hour Game (C++ Version)
// Author      : Dr. Sibt Ul Hussain, M.Sameer Saadi
// Version     : 1.0
// Copyright   : (c) Reserved
// Description : 2D Rush Hour taxi simulation game with OpenGL graphics
//============================================================================

#ifndef RushHour_CPP_
#define RushHour_CPP_

#include "util.h"
#include <iostream>
#include <string>
#include <cstdlib>  
#include <ctime>
#include <cmath> 
using namespace std;

// ===============================================
// GLOBAL GAME VARIABLES - RUSH HOUR TAXI GAME
// ===============================================

// Taxi position
int xI = 100, yI = 600;  // Initial taxi starting coordinates

// Game timer variables
int minutes = 3;         // Game duration in minutes
int seconds = 0;         // Game duration in seconds
bool gameOver = false;   // Game over state flag

// Score and progress tracking
int Score = 0;           // Current player score
int steps = 0;           // Number of steps/moves taken
bool stepcheck = false;  // Step validation flag
int role = 2;            // Player role (0=Taxi Mode, 1=Delivery Mode)
int prevjob;             // Previous job/mission
bool outfuel = false;    // Out of fuel state
string name;             // Player name
 
// ===============================================
// GAME SCREEN DRAWING FUNCTIONS
// ===============================================

/**
 * DrawWinScreen - Displays the victory screen
 * Called when the player successfully completes the game
 * Shows win message and option to return to main menu
 */
void DrawWinScreen() {
    DrawRectangle(0, 0, 1020, 840, colors[BLUE]);  // Blue background
    DrawString(350, 800, "YOU WON!", colors[YELLOW]);  // Victory message
    DrawString(350, 700, "Press M to go MainMenu", colors[YELLOW]);  // Menu option
}

/**
 * DrawLooserScreen - Displays the game over screen
 * @param stuff - String containing the reason for losing
 * Called when the player fails the game
 * Shows failure message and option to return to main menu
 */
void DrawLooserScreen(string stuff) {
    glClearColor(0,0,0.0, 0); 
    glClear (GL_COLOR_BUFFER_BIT); 
    DrawRectangle(0, 0, 1020, 840, colors[RED]);  // Red background
    DrawString(350, 800, "YOU LOST :(", colors[YELLOW]);  // Failure message
    DrawString(350, 750, "Because "+ stuff, colors[YELLOW]);  // Failure reason
    DrawString(350, 700, "Press M to go to MainMenu", colors[YELLOW]);  // Menu option
}

 
 
/**
 * DrawMainMenu - Renders the Rush Hour main menu screen
 * Displays game title, mode selection (Taxi/Delivery), and leaderboard
 * This is the first screen shown when the game starts
 */
void DrawMainMenu() {
    // Draw gradient background stripes for visual appeal
    for(int y=0; y<840; y+=20) {
        DrawRectangle(0,y,1020,20,colors[LIGHT_BLUE+y%40?BLUE:LIGHT_BLUE]);
    }

    // Draw decorative grid pattern
    for(int y=0; y<840; y+=60) {
        for (int x=0; x<510; x+=100) {
            DrawRectangle(x,y,10,30,colors[WHITE]);
        }
    }

    // Draw game title with shadow effect
    DrawString(52,782,"RUSH HOUR",colors[BLACK]);
    DrawString(50,780,"RUSH HOUR",colors[RED]);

    // Draw author credit
    DrawString(50,35,"by M.Sameer Saadi",colors[BLACK]);
    DrawString(52,33,"by M.Sameer Saadi",colors[WHITE]);

    // Draw game mode selection buttons
    DrawRoundRect(100,600,180,60,colors[YELLOW],10);
    DrawString(120,630,"TAXI MODE",colors[BLACK]);

    DrawRoundRect(100,450,215,60,colors[RED],10);
    DrawString(110,480,"DELIVERY MODE",colors[BLACK]);

    // Draw divider line
    DrawRectangle(510,0,510,840,colors[BLACK]);

    // Draw leaderboard section
    DrawString(600, 800, "LEADERBOARD", colors[YELLOW]);
    DrawLine(600, 790, 900, 790, 2, colors[YELLOW]);
    
    // Leaderboard data (should be loaded from file in production)
    string leaders[10] = {
        "1. Sameer - 1000",
        "2. Ali - 950",
        "3. Hammad - 900",
        "4. Ubaid - 850",
        "5. Fatima - 800",
        "6. Ahmad - 750",
        "7. Anas - 700",
        "8. Saad - 650",
        "9. Musa - 600",
        "10. Arsal - 550"
    };
    
    // Display leaderboard entries
    for (int i = 0; i < 10; i++) {
        DrawString(550,750-(i*50),leaders[i],colors[WHITE]);
    }
    
    // Display current player name
    DrawString(550, 250, "Current Player:", colors[YELLOW]);
    DrawString(550, 215, name, colors[WHITE]);
}
 
/**
 * drawStickMan - Draws a stick figure passenger
 * @param x - X coordinate of stick figure position
 * @param y - Y coordinate of stick figure position
 * @param size - Size of the stick figure
 * Used to represent passengers waiting for pickup
 */
void drawStickMan(int x, int y, int size) {
    // Draw head
    DrawCircle(x + size/2, y + 3*size/4, size/4, colors[BLACK]);
    // Draw body
    DrawLine(x + size/2, y + size/2, x + size/2, y + size/4, 2, colors[BLACK]);
    // Draw arms
    DrawLine(x, y + size/2, x + size, y + size/2, 2, colors[BLACK]);
    // Draw legs
    DrawLine(x + size/2, y + size/4, x, y, 2, colors[BLACK]);
    DrawLine(x + size/2, y + size/4, x + size, y, 2, colors[BLACK]);
}

/**
 * drawCar - Draws the player's taxi
 * Color changes based on game mode (Red for Taxi, Yellow for Delivery)
 * Includes detailed taxi graphics with windows, wheels, and lights
 */
void drawCar() {
    // Draw main taxi body (color based on role)
    DrawRectangle(xI, yI, 30, 12, colors[role==0?RED:YELLOW]);
    // Draw windshield
    DrawTriangle(xI+5, yI+12, xI+25, yI+12, xI+15, yI+18, colors[LIGHT_BLUE]);
    // Draw side windows
    DrawRectangle(xI+5, yI+8, 8, 4, colors[LIGHT_BLUE]);
    DrawRectangle(xI+17, yI+8, 8, 4, colors[LIGHT_BLUE]);
    // Draw wheels
    DrawCircle(xI+7, yI+2, 4, colors[BLACK]);
    DrawCircle(xI+23, yI+2, 4, colors[BLACK]);
    // Draw taxi light on roof
    DrawRectangle(xI, yI+6, 30, 1, colors[WHITE]);
    // Draw taxi sign
    DrawSquare(xI+28, yI+4, 2, colors[YELLOW]);
    glutPostRedisplay();
}


/**
 * drawBox - Draws a package/box for delivery mode
 * @param x - X coordinate of box position
 * @param y - Y coordinate of box position
 * @param size - Size of the box
 * Used in delivery mode as cargo to transport
 */
void drawBox(int x, int y, int size) {
    DrawSquare(x, y, size, colors[BROWN]);
    // Draw packaging tape lines
    DrawRectangle(x, y + size/3, size, 2, colors[BLACK]);
    DrawRectangle(x, y + 2*size/3, size, 2, colors[BLACK]);
    DrawRectangle(x + size/3, y, 2, size, colors[BLACK]);
    DrawRectangle(x + 2*size/3, y, 2, size, colors[BLACK]);
}

/**
 * drawFuelStation - Draws a fuel station for refueling
 * @param x - X coordinate of station position
 * @param y - Y coordinate of station position
 * @param size - Size of the station
 * Players can refuel their taxi here
 */
void drawFuelStation(int x, int y, int size) {
    DrawSquare(x, y, size, colors[GRAY]);
    int pumpW = size/5;
    // Draw fuel pumps
    DrawRectangle(x + size/4 - pumpW/2, y + size/4, pumpW, size/2, colors[BLACK]);
    DrawRectangle(x + 3*size/4 - pumpW/2, y + size/4, pumpW, size/2, colors[BLACK]);
    // Draw fuel canopy
    DrawRectangle(x, y + 3*size/4, size, size/4, colors[RED]);
    // Draw pump supports
    DrawLine(x + size/4, y, x + size/4, y + 3*size/4, 2, colors[BLACK]);
    DrawLine(x + 3*size/4, y, x + 3*size/4, y + 3*size/4, 2, colors[BLACK]);
}

/**
 * DrawBuilding - Draws a building structure
 * @param x - X coordinate of building position
 * @param y - Y coordinate of building position
 * @param size - Size of the building
 * Buildings serve as destinations and obstacles
 */
void DrawBuilding(int x, int y, int size) {
    DrawSquare(x, y, size, colors[DARK_GRAY]);
    // Draw window
    DrawSquare(x + size/4, y + size/4, size/2, colors[LIGHT_GRAY]);
    int pillarSize = size/5;
    // Draw corner pillars
    DrawSquare(x, y, pillarSize, colors[BLACK]);
    DrawSquare(x + size - pillarSize, y, pillarSize, colors[BLACK]);
    DrawSquare(x, y + size - pillarSize, pillarSize, colors[BLACK]);
    DrawSquare(x + size - pillarSize, y + size - pillarSize, pillarSize, colors[BLACK]);
    // Draw destination marker
    DrawCircle(x + size/2, y + size/2, size/6, colors[RED]);
    // Draw cross pattern on destination
    DrawLine(x + pillarSize/2, y+pillarSize/2, x + size - pillarSize/2, y+size-pillarSize/2, 2, colors[GRAY]);
    DrawLine(x + size - pillarSize/2, y + pillarSize/2, x + pillarSize/2, y + size - pillarSize/2, 2, colors[GRAY]);
}

void drawGarage(int x, int y, int size) 
{
 DrawSquare(x, y, size, colors[BLACK]);
DrawRectangle(x + size/4, y, size/2, size/2, colors[DARK_GRAY]);
}

class Grid {
protected:
    int ****Blocks;
     int one,two,three,four;
     int minGridDistance;
     int gridDistance;
public:
    Grid() {
        InitRandomizer();


        Blocks = new int***[25];
        for (int i = 0; i < 25; ++i) {
            Blocks[i] = new int**[16];  
            for (int j = 0; j < 16; ++j) {
                Blocks[i][j] = new int*[5]; 
                for (int k = 0; k < 5; ++k) {
                    Blocks[i][j][k] = new int[2];  
                }
            }
        }

        InitializeBlocks();
one = rand() % 24;
two = (rand() % 15) + 1;


 minGridDistance = 12; 
while ((three == one && four == two) || gridDistance < minGridDistance){
    three = rand() % 24;
    four = (rand() % 15) + 1;
    

     gridDistance = abs(one - three);
    
} 
}
int**** getGrid() { return Blocks; }
    void InitializeBlocks() {
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 16; ++j) {
                Blocks[i][j][0][0] = j * 40;  // x
                Blocks[i][j][1][0] = i * 40;  // y
                Blocks[i][j][2][0] = (rand() % 100 < 2) ? 1 : 0;   //trees
                Blocks[i][j][3][0] = (rand() % 100 < 10) ? 1 : 0;  // Building 35 percent building 
                Blocks[i][j][4][0] = 0; // green saqure
           if (Blocks[i][j][2][0] == Blocks[i][j][3][0] == 1)
              {
              Blocks[i][j][2][0]=0;  
              }
            
            }
        }
              Blocks[24][0][2][0]=0;
              Blocks[24][0][3][0]=0;
       
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 16; ++j) {
                Blocks[i][j][0][1] = j * 40;  // x
                Blocks[i][j][1][1] = i * 40;  // y
                Blocks[i][j][2][1] = 0; //boxes
                Blocks[i][j][3][1] = 0; //stickman
                Blocks[i][j][4][1] = 0;    //obstacle
            }
        }
int set=0;
     while(set!=3){
int i=rand()%25;
int j=rand()%16;
if (Blocks[i][j][2][0]==0 && Blocks[i][j][3][0]==0 && Blocks[i][j][2][1]==0 && i!=one && i!=three && j!=two && j!=four && j!=Blocks[24][0][1][0] && i!=Blocks[24][0][0][0]){
Blocks[i][j][4][1]=1;
set+=1;
}
}
       // int xI = 0; 
        //int yI = 0;
       // if (xI >= 0 && xI < 102 && yI >= 0 && yI < 65) {
         //   Blocks[xI][yI][2][0] = 1;
        //}
    }

    void DrawBuilds() {
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 16; ++j) {
                DrawLine(Blocks[i][j][1][0], 0, Blocks[i][j][1][0], 650, 1, colors[BLACK]);
                if (Blocks[i][j][3][0] == 1) {
                    DrawBuilding(Blocks[i][j][1][0], Blocks[i][j][0][0], 40);
                }
            }
        }
    }
    
        void DrawTrees() {
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 16; ++j) {
                if (Blocks[i][j][2][0] == 1) {
              
                    drawTree(Blocks[i][j][1][0], Blocks[i][j][0][0], 10, 10, 9);  // x, y, trunkWidth, trunkHeight, foliageRadius
                }
            }
        }
    }
    
    
    void DrawGarage() {
    drawGarage( Blocks[24][0][1][0],  Blocks[24][0][0][0], 40);
    DrawString( 800, 800, "Player: "+ name, colors[MISTY_ROSE]);
    if (role==1)
    {DrawString( 800, 775, "Job: Taxi", colors[MISTY_ROSE]);}
    else
    {DrawString( 800, 775, "Job: Delivery", colors[MISTY_ROSE]);}
    
    }
    
    void statobstacle()
    {
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 16; ++j) {
                if (Blocks[i][j][4][1] == 1) {
                if(role==1){drawBox(Blocks[i][j][1][0], Blocks[i][j][0][0], 20);}  // x, y, trunkWidth, trunkHeight, foliageRadius}
                else if (role==0){drawStickMan(Blocks[i][j][1][0], Blocks[i][j][0][0], 20);}  // x, y, trunkWidth, trunkHeight, foliageRadius}
                    
                }
            }
        }
      }
    
     
    void setzero(int i,int j, int k, int l)
{Blocks[i][j][k][l]=0;}
    ~Grid() {
        for (int i = 0; i < 25; ++i) {
            for (int j = 0; j < 16; ++j) {
                for (int k = 0; k < 5; ++k) {
                    delete[] Blocks[i][j][k];
                }
                delete[] Blocks[i][j]; 
            }
            delete[] Blocks[i];  
        }
        delete[] Blocks;  
    }
};

 



class coliManag : public Grid {
  
    bool obicoli;
    bool buildcol;
    bool tree;
    bool garagecol;
    bool fuelcol;
    bool boxcol;
    int xbox,ybox;
    bool greencol;
public:
    coliManag() {
    obicoli=0;
        xbox=0;
        ybox=0;
        buildcol = false;
        tree=false;
        garagecol=false;
        fuelcol=false;
        boxcol=false;
        greencol=false;
    }

     bool objcoli()
     {
             obicoli = false;
          for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if (Blocks[i][j][4][1]==1 && xI<=Blocks[i][j][1][1]+15 && yI<=Blocks[i][j][0][1]+15 && yI>=Blocks[i][j][0][1] && xI>=Blocks[i][j][1][1]-25)
        {obicoli=true;}
        }
        }

      return obicoli;
     }

    
    bool buildcoli() {
    buildcol = false;
      for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if (Blocks[i][j][3][0]==1 && xI<=Blocks[i][j][1][0]+30 && yI<=Blocks[i][j][0][0]+30 && yI>=Blocks[i][j][0][0] && xI>=Blocks[i][j][1][0]-20)
        {buildcol=true;}
      }
      }
      return buildcol;
      }

    bool treecoli() {
    tree = false;
      for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if (Blocks[i][j][2][0]==1 && xI<=Blocks[i][j][1][0] && yI<=Blocks[i][j][0][0]+10 && yI>=Blocks[i][j][0][0] && xI>=Blocks[i][j][1][0]-30)
        {tree=true;}
      }
      }
      return tree;
    }
    
        bool garagecoli() {
    garagecol = false;
          for (int i=0;i<25;i++)        // set collsion full
      {
      for (int j=0;j<16;j++)
      {
      if ( xI<=Blocks[24][0][1][0]+15 && yI<=Blocks[24][0][0][0]+5 && yI>=Blocks[24][0][0][0] && xI>=Blocks[24][0][1][0]-5)
        {garagecol=true;}
          }
          }
      return garagecol;
    }
    
    bool fuelcoli() {
    fuelcol = false;
          for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if ( xI<=Blocks[one][two][1][0]+15 && yI<=Blocks[one][two][0][0] +10 && yI>=Blocks[one][two][0][0]+10 && xI>=Blocks[one][two][1][0]-5  || xI<=Blocks[three][four][1][0]+15 && yI<=Blocks[three][four][0][0] +10 && yI>=Blocks[three][four][0][0]+10 && xI>=Blocks[three][four][1][0]-5)
        {fuelcol=true;}
        }
        }

      return fuelcol;
    }
    
    bool boxcoli()
    {
        boxcol = false;
          for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if (Blocks[i][j][2][1]==1 && xI<=Blocks[i][j][1][1] && yI<=Blocks[i][j][0][1]+10 && yI>=Blocks[i][j][0][1] && xI>=Blocks[i][j][1][1]-10)
        {boxcol=true;}
        }
        }

      return boxcol;
    
    }
    
    
    bool greencoli()
    {
            greencol = false;
          for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if (Blocks[i][j][4][0]==1 && xI<=Blocks[i][j][1][1] && yI<=Blocks[i][j][0][1]+10 && yI>=Blocks[i][j][0][1] && xI>=Blocks[i][j][1][1]-10)
        {greencol=true;}
        }
        }

      return greencol;
    
    
    }
    
        void boxcoords()
    {
          for (int i=0;i<25;i++)
      {
      for (int j=0;j<16;j++)
      {
      if (Blocks[i][j][2][1]==1 && xI<=Blocks[i][j][1][1] && yI<=Blocks[i][j][0][1]+10 && yI>=Blocks[i][j][0][1] && xI>=Blocks[i][j][1][1]-10)
        {
        xbox=i;
        ybox=j;
        }
        }
        }

     
    }
      int getxbox()
{return xbox;}
int getybox()
{return ybox;}
    bool isBuildCol() const { return buildcol; }
};

class gamemanager: public coliManag
{


int jobcount;
int timeleft;
//int score;

public:
int wallet;

gamemanager()
{
wallet=0;
jobcount=8;
timeleft=60;
}
int getjob()
{return jobcount;}
void setcount()
{jobcount=8;}
void inccount()
{jobcount++;}
//int addscore(int num)void DrawTrees() {
//{score+=num;}


void DrawWallet()
{
DrawString( 50, 750, "Wallet: "+ Num2Str(wallet)+"$", colors[MISTY_ROSE]);

}
void intwall()
{wallet=0;}
void DrawTime(int i,int j)
{
DrawString( 50, 800, "Time: "+ Num2Str(i)+":"+Num2Str(j), colors[MISTY_ROSE]);
}

};

class fuelstat : public gamemanager
{
int fuelp;
double blackbar;
public:

fuelstat()
{
fuelp=10;
blackbar=140;
}

void intblack()
{blackbar=140;}

int getfuelp()
{
return fuelp;
}

int fuelup(int current)
{
int temp;
if(current<200)
{
temp=200-current;
}
//fuel=200;
return temp; // to cal cost of fuel-
}

void DrawFuel()
{
DrawString( 50,685, "Fuel:", colors[MISTY_ROSE]);
DrawCircle(50,670,10,colors[RED]);
DrawCircle(70,670,10,colors[RED]);
DrawCircle(90,670,10,colors[RED]);
DrawCircle(110,670,10,colors[RED]);
DrawCircle(130,670,10,colors[RED]);

if (fuelcoli()==true)
{
while(blackbar<140 && wallet>0 )
{
if (wallet<0) {wallet=0;}
wallet-=2;
blackbar+=1.75;
}
}

if (steps%2==0 && steps>0 && stepcheck==true)
{
 blackbar-=0.75;
 if(blackbar<40)
 {outfuel=true;}
}
   DrawRectangle(blackbar, 660, 1000, 25, colors[BLACK]);
   stepcheck=false;

}
void DrawFuelStat() {


    Blocks[one][two][2][0]=0;
Blocks[one][two][3][0]=0;
Blocks[one][two][4][0]=0;
Blocks[three][four][2][0]=0;
Blocks[three][four][3][0]=0;
Blocks[three][four][4][0]=0;
    drawFuelStation(Blocks[one][two][1][0], Blocks[one][two][0][0], 40);
drawFuelStation(Blocks[three][four][1][0], Blocks[three][four][0][0], 40);
}




};

class garager : public fuelstat
{


public:
bool picked;
garager()
{
picked=false;
}
void setpicked(bool check)
{picked=check;}
bool getpicked()
{return picked;}
void spawngreen()
{
int set=0;
while(set!=1){
int i=rand()%25;
int j=rand()%16;
if (Blocks[i][j][2][0]==0 && Blocks[i][j][3][0]==0 && Blocks[i][j][2][1]==0 && i!=one && i!=three && j!=two && j!=four && j!=Blocks[24][0][1][0] && i!=Blocks[24][0][0][0]){
Blocks[i][j][4][0]=1;
set=1;
}
}

}

void drawgreen()
{
for(int i=0;i<25;i++){
for(int j=0;j<16;j++){
if(Blocks[i][j][4][0]==1){
 DrawSquare(Blocks[i][j][1][0], Blocks[i][j][0][0], 20, colors[YELLOW]);
 return;
}
}
}
}



};



class deli: public garager
{
int currpack;

public:

deli() 
{

currpack=0;
setdeilverysystem();
}


void despawn()
{
for(int i=0;i<24;i++){
for(int j=0;j<15;j++){
if(Blocks[i][j][4][0]==1){
Blocks[i][j][4][0]=0;
}
}
}
picked=false;
if (role==0)
{Score+=20;}
else {Score+=10;}                        //=========================================
if (role==0)
{wallet+=100;}
else {wallet+=150;}
currpack=currpack-1;
inccount();
}

void setdeilverysystem(){
if(currpack>=3){
for(int i=0;i<25;i++){
for(int j=0;j<16;j++){
Blocks[i][j][2][1]=0;
}
}
currpack=0;
}
int attempts=0;
while(currpack<3&&attempts<1000){
int i=rand()%25;
int j=rand()%16;
if(Blocks[i][j][3][0]==0&&Blocks[i][j][2][1]==0&&i>0&&i<24&&j>0&&j<15){
Blocks[i][j][2][1]=1;
currpack++;
}
attempts++;
}
for(int i=0;i<25;i++){
for(int j=0;j<16;j++){
if(Blocks[i][j][2][1]==1&&Blocks[i][j][3][0]==1){
Blocks[i][j][2][1]=0;
currpack--;
for(int di=-1;di<=1;di++){
for(int dj=-1;dj<=1;dj++){
int ni=i+di;
int nj=j+dj;
if(ni>0&&ni<24&&nj>0&&nj<15&&Blocks[ni][nj][3][0]==0&&Blocks[ni][nj][2][1]==0){
Blocks[ni][nj][2][1]=1;
currpack++;
di=2;
break;
}
}
}
}
}
}
}


void drawdeilverysystem()
{

for(int i=0;i<25;i++){
for(int j=0;j<16;j++){
if(Blocks[i][j][2][1]==1){
if (role==0)
{drawBox(Blocks[i][j][1][1],Blocks[i][j][0][1],20);}
if (role==1)
{drawStickMan(Blocks[i][j][1][1],Blocks[i][j][0][1],20);}

}
}
}
}



};


class npc 
{ 
    int speed;
    int x;
    int y;
    int jobsdone;
    int**** Blocks;
    int direction;
public:
    npc(int**** gameGrid) : Blocks(gameGrid) {
    x=0;
    y=0;
    speed=10;
    jobsdone=0;
    direction=rand()%4;
    createcar();
    }

void incspeed()
{speed+=8;}


bool checkobjcoli()
{
    int gridX = x / 40;
    int gridY = y / 40;
    if(gridX < 0 || gridX >= 25 || gridY < 0 || gridY >= 16) 
    {return true;}
    
    for (int i=0;i<25;i++)
    {
    for (int j=0;j<16;j++)
    {
    if (Blocks[i][j][3][0]==1 && x<=Blocks[i][j][1][0]+30 && y<=Blocks[i][j][0][0]+30 && y>=Blocks[i][j][0][0] && x>=Blocks[i][j][1][0]-20)
    {return true;}
    
    if (Blocks[i][j][2][0]==1 && x<=Blocks[i][j][1][0] && y<=Blocks[i][j][0][0]+10 && y>=Blocks[i][j][0][0] && x>=Blocks[i][j][1][0]-30)
    {return true;}
    }
    }
    return false;
}

void moving()
{
    int prevX = x;
    int prevY = y;
    
    switch(direction)
    {
    case 0: y+=speed; break;
    case 1: x+=speed; break;
    case 2: y-=speed; break;
    case 3: x-=speed; break;
    }
    
    if (checkobjcoli() || x<5 || x>986 || y<5 || y>630)
    {
    x=prevX;
    y=prevY;
    direction=rand()%4;
    }
}
 void update() 
    {
        moving();
    }
void createcar()
{
    int set=0;
    while(set!=1){
    int i=rand()%25;
    int j=rand()%16;
    if (Blocks[i][j][2][0]==0 && Blocks[i][j][3][0]==0 && Blocks[i][j][2][1]==0){
    x=Blocks[i][j][1][0];
    y=Blocks[i][j][0][0];
    set=1;
    }
    }
}

void drawnpc() 
{
    DrawRectangle(x, y, 30, 12, colors[BLACK]);
    
    DrawTriangle(
        x+5, y+12,
        x+25, y+12,
        x+15, y+18,
        colors[LIGHT_BLUE]
    );
    
    DrawRectangle(x+5, y+8, 8, 4, colors[LIGHT_BLUE]);
    DrawRectangle(x+17, y+8, 8, 4, colors[LIGHT_BLUE]);
    
    DrawCircle(x+7, y+2, 4, colors[BLACK]);
    DrawCircle(x+23, y+2, 4, colors[BLACK]);
    
    DrawRectangle(x, y+6, 30, 1, colors[WHITE]);
    
    DrawSquare(x+28, y+4, 2, colors[YELLOW]);
}

int getX() const {return x;}
int getY() const {return y;}
};

class npcsystem 
{
    npc* cars[15];  

public:

    npcsystem(int ****Grid) 
    {
        for (int i = 0; i < 15; i++) 
            cars[i] = new npc(Grid);
    }
    
    ~npcsystem() 
    {
        for (int i = 0; i < 15; i++) 
            delete cars[i];
    }
    
    npc* operator[](int index) 
    { 
        return cars[index]; 
    }
};


deli Test1;
npcsystem* car1 = new npcsystem(Test1.getGrid());


void SetCanvasSize(int width, int height) 
{
	glMatrixMode (GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, width, 0, height, -1, 1);
	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity();
}
 

bool flag = true;
void moveCar() {
	
	if (xI > 10 && flag) {
		//xI -= 10;
		cout << "going left";
		if(xI < 100)
			//xI=xI+10;
			flag = false;

	}
	else if (xI < 1010 && !flag) {
		cout << "go right";
		//xI += 10;
		if (xI > 900)
		       // xI=xI-10;
			flag = true;
	}
}



void GameDisplay(){

	glClearColor(0,0,0.0,0); 
	glClear (GL_COLOR_BUFFER_BIT); 

	if(Score<0 || gameOver==true || outfuel==true)
	{
	role=4;
	string stuff;
	if (Score<0){stuff="of Foul Play";}
	else if (gameOver==true){stuff="Time is Up";}
	else if (outfuel==true){stuff="Out of Fuel";}
	DrawLooserScreen(stuff);
	
	}
	if (Score>=100)
	{role=3;}
	if (role==3)
	{DrawWinScreen();}
	if (role==2)
	{DrawMainMenu();}
	else{
	
	DrawRectangle(0,0,1020,650,colors[WHITE]);
	////Green Square
	//DrawSquare( 250 , 250 ,20,colors[GREEN]); 
	//drawTree(100, 50, 10, 30, 20);  // x, y, trunkWidth, trunkHeight, foliageRadius
        Test1.DrawBuilds();
        Test1.DrawTrees();
        Test1.DrawGarage();
        Test1.DrawFuelStat();
        Test1.DrawTime(minutes, seconds);
        Test1.DrawFuel();
        Test1.DrawWallet();
        Test1.drawdeilverysystem();
        Test1.statobstacle();
        for(int i=0;i<Test1.getjob()/2;i++)
        {(*car1)[i]->drawnpc();}
        if (Test1.getpicked())
        {
        Test1.drawgreen();
        if(Test1.greencoli())
        {
         Test1.despawn();
         Test1.setdeilverysystem();
        }
        }
        
        

	DrawString( 50, 775, "Score="+ Num2Str(Score), colors[MISTY_ROSE]);
	}
        
	drawCar();
	glutSwapBuffers(); // do not modify this line..

}



/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
 * is pressed from the keyboard
 *
 * You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
 *
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 *
 * */
    int prevX = 0, prevY = 0;  
void NonPrintableKeys(int key, int x, int y) {
prevX=xI;
prevY=yI;
int trcore;
int bucore;
int objcore;
int piccore;
        int carcore;
        if(role==1){carcore=3;}
        if(role==0){carcore=5;}


if (role==1 || role==0){
    if (key == GLUT_KEY_LEFT && xI > 5) {
        xI -= 10;
       steps+=1;
       stepcheck=true;
     
    } 
    else if (key == GLUT_KEY_RIGHT && xI < 986) {
        xI += 10;
               steps+=1;
               stepcheck=true;
           
    } 
    else if (key == GLUT_KEY_UP && yI < 630) {
        yI += 10;
               steps+=1;
               stepcheck=true;
          
    } 
    else if (key == GLUT_KEY_DOWN && yI > 0) {
        yI -= 10;
               steps+=1;
               stepcheck=true;
            
    }
        
        if (role==0)
        {
         trcore=2;
        bucore=2;
        objcore=2;
        piccore=5;
        }
        else if (role==1)
        {
        trcore=4;
        bucore=4;
        objcore=8;
        piccore=4;
        
        }
        
      if ( Test1.buildcoli())
      {
        xI = prevX;
        yI = prevY;
        Score=Score-bucore;
        steps+=1;
        stepcheck=true;
      }
    if (Test1.garagecoli())
      {
      if(role==1)
      {role=0;}
      else{role=1;}
      
      }
              for(int i=0;i<Test1.getjob()/2;i++)
        {
       if(yI<=(*car1)[i]->getY()+12 && yI>= (*car1)[i]->getY() && xI<=(*car1)[i]->getX()+20 && xI>=(*car1)[i]->getX()-20)
      {
        xI =prevX;
        yI =prevY;
        Score=Score-carcore;
        steps+=1;
        stepcheck=true;
      }
      }
      if ( Test1.objcoli())
      {
        xI = prevX;
        yI = prevY;
        Score=Score-objcore;
        steps+=1;
        stepcheck=true;
      }
      
      
      if (Test1.getpicked()==true && Test1.boxcoli())
      {
        xI = prevX;
        yI = prevY;
        Score=Score-piccore;
        steps+=1;
        stepcheck=true;
      }
          if (Test1.treecoli())
    {
        xI = prevX;
        yI = prevY;
        Score=Score-trcore;
        steps+=1;
        stepcheck=true;
    
    }
      
      
    glutPostRedisplay();
}
}

/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
 * is pressed from the keyboard
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y) {
	if (key == 27/* Escape key ASCII*/) {
		exit(1); // exit the program when escape key is pressed.
	}
if (key == 'm') {
    role=2; 
        gameOver = false;
        outfuel = false;
        Score = 0;
        minutes = 3;
        seconds = 0;
        xI = 100;
        yI = 600;
        Test1.intwall();
        Test1.setcount();
        Test1.intblack();
}
if (role==1 || role==0){
if (key == 32) 
{
if (Test1.boxcoli() && Test1.getpicked()==false)
{
Test1.setpicked(true);
Test1.boxcoords();
Test1.setzero(Test1.getxbox(),Test1.getybox(),2,1);
Test1.spawngreen();
}

}
}
	glutPostRedisplay();
}



/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * */
// Add these global variables at the top of your game.cpp


void Timer(int m) {
        static bool speedBoosted[21] = {false}; 
        int carcore;
        if(role==1){carcore=3;}
        if(role==0){carcore=5;}
          if (role==1 || role ==0)
        {
    if (!gameOver) {
     
        if (seconds == 0) {
            if (minutes == 0) {
                gameOver = true;
                cout << "Time's up!" << endl;
            } else {
                minutes--;
                seconds = 59;
            }
        } else {
            seconds--;
        }

         }

        for(int i=0;i<Test1.getjob()/2;i++)
        {
        (*car1)[i]->update();

              if(yI<=(*car1)[i]->getY()+12 && yI>= (*car1)[i]->getY() && xI<=(*car1)[i]->getX()+20 && xI>=(*car1)[i]->getX()-20)
      {
        xI =prevX;
        yI =prevY;
        Score=Score-carcore;
        steps+=1;
        Test1.intblack();
       stepcheck=true;
      }
      }
        for(int i=0;i<15;i++)
        {
        if ((Test1.getjob()==10 || Test1.getjob()==12 || Test1.getjob()==14 || Test1.getjob()==16 || Test1.getjob()==18 || Test1.getjob()==20) && speedBoosted[Test1.getjob()]==false)
        {
        (*car1)[i]->incspeed();
        speedBoosted[Test1.getjob()]=true;
        
        }
        }
        }
                 glutPostRedisplay();

        

        glutTimerFunc(1000.0, Timer, 0);
    }

/*This function is called (automatically) whenever your mouse moves witin inside the game window
 *
 * You will have to add the necessary code here for finding the direction of shooting
 *
 * This function has two arguments: x & y that tells the coordinate of current position of move mouse
 *
 * */
void MousePressedAndMoved(int x, int y) {
	cout << x << " " << y << endl;
	glutPostRedisplay();
}
void MouseMoved(int x, int y) {
	//cout << x << " " << y << endl;
	glutPostRedisplay();
}

/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
 *
 * You will have to add the necessary code here for shooting, etc.
 *
 * This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
 * x & y that tells the coordinate of current position of move mouse
 *
 * */
void MouseClicked(int button, int state, int x, int y) {

	if (button == GLUT_LEFT_BUTTON) // dealing only with left button
			{
		             if (x>100 && x<315 && y<390 && y>330)
		             {role=0;}
		             if (x>100 && x<250 && y<240 && y>180)
		             {role=1;}
		             

	} else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
			{
			cout<<"Right Button Pressed"<<endl;

	}
	glutPostRedisplay();
}
/*
 * our gateway main function
 * */
int main(int argc, char*argv[]) {
        cout<<"Enter Name: ";
        cin>>name;

	int width = 1020, height = 840; // i have set my window size to be 800 x 600

	//InitRandomizer(); // seed the random number generator...
	glutInit(&argc, argv); // initialize the graphics library...
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
	glutInitWindowPosition(50, 50); // set the initial position of our window
	glutInitWindowSize(width, height); // set the size of our window
	glutCreateWindow("OOP Project"); // set the title of our game window
	SetCanvasSize(width, height); // set the number of pixels...

	// Register your functions to the library,
	// you are telling the library names of function to call for different tasks.
	//glutDisplayFunc(display); // tell library which function to call for drawing Canvas.

	glutDisplayFunc(GameDisplay); // tell library which function to call for drawing Canvas.
	glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
	glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
	// This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
	glutTimerFunc(1000.0, Timer, 0);

	glutMouseFunc(MouseClicked);
	glutPassiveMotionFunc(MouseMoved); // Mouse
	glutMotionFunc(MousePressedAndMoved); // Mouse

	// now handle the control to library and it will call our registered functions when
	// it deems necessary...
	glutMainLoop();
	return 1;
}
#endif /* RushHour_CPP_ */



