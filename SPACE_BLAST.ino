#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define W 128
#define H 64

Adafruit_SSD1306 display(W,H,&Wire,-1);

#define LEFT 2
#define RIGHT 3
#define LED1 8
#define BUZZ 10

int shipX=60;
int score=0;
int high=0;
int lastscore=0;
bool game=false;
bool startScreen=true;

struct Enemy{
 int x,y;
};

Enemy e[4];


void resetEnemy(int i){
 e[i].x=random(5,120);
 e[i].y=0;
}


void setup(){

pinMode(LEFT,INPUT_PULLUP);
pinMode(RIGHT,INPUT_PULLUP);

pinMode(LED1,OUTPUT);
pinMode(BUZZ,OUTPUT);

display.begin(SSD1306_SWITCHCAPVCC,0x3C);

randomSeed(analogRead(0));

for(int i=0;i<4;i++)
 resetEnemy(i);

}


void loop(){
if(startScreen){

display.clearDisplay();
display.setTextColor(WHITE);

//GAME TITLE
display.setTextSize(2);
display.setCursor(5,8);
display.print("SPACE");

display.setCursor(5,28);
display.print("BLAST");

display.setTextSize(1);
display.setCursor(18,52);
display.print("Dev:ANVI");

display.display();


// Start ith button
if(!digitalRead(LEFT) || !digitalRead(RIGHT)){

delay(300);

startScreen=false;
game=true;

score=0;
shipX=60;

for(int i=0;i<4;i++)
resetEnemy(i);

}

return;

}
if(game){

display.clearDisplay();


// controls
if(!digitalRead(LEFT) && shipX>5)
 shipX-=3;

if(!digitalRead(RIGHT) && shipX<115)
 shipX+=3;


// spaceship
display.fillTriangle(shipX,55,shipX-6,63,shipX+6,63,WHITE);


// enemies
for(int i=0;i<4;i++){

display.fillCircle(e[i].x,e[i].y,3,WHITE);

e[i].y+=2+score/20;


if(e[i].y>64){
 resetEnemy(i);
 score++;

 tone(BUZZ,800,50);

}


if(abs(e[i].x-shipX)<7 && e[i].y>52){
  lastscore=score;
  if(score>high)
  {high=score;
  }
  game=false;

digitalWrite(LED1,HIGH);

tone(BUZZ,200,500);

lastscore=score;
if(score>high)
{
  high=score;
}

game=false;

}


}


// score
display.setTextSize(1);
display.setTextColor(WHITE);

display.setCursor(0,0);
display.print("SCORE:");
display.print(score);


display.setCursor(80,0);
display.print("ANVI");


display.display();


}

else{


if(score>high)
high=score;


display.clearDisplay();

display.setTextSize(2);
display.setCursor(15,5);
display.print("GAME OVER");


display.setTextSize(1);
display.setCursor(25,28);
display.print("SCORE:");
display.print(score);


display.setCursor(25,38);
display.print("LAST:");
display.print(lastscore);


display.setCursor(25,48);
display.print("HIGH:");
display.print(high);


display.setCursor(75,55);
display.print("DEV:ANVI");


display.display();


digitalWrite(LED1,HIGH);


delay(3000);


// restart



score=0;
shipX=60;

for(int i=0;i<4;i++)
resetEnemy(i);

digitalWrite(LED1,LOW);


game=true;

}

}
