#include <LiquidCrystal.h>
LiquidCrystal lcd(13,12,11,10,9,8);

#define P1 2
#define Lv 3
#define P2 4
#define P3 5
#define Rele1 6
#define Rele2 7
bool estadoP1;
bool estadoP2;
bool estadoP3;

void setup()
{
  lcd.begin(16,2);
  pinMode(P1, INPUT);
  pinMode(Lv, OUTPUT);
  pinMode(P2, INPUT);
  pinMode(P3, INPUT);
  pinMode(Rele1, OUTPUT);
  pinMode(Rele2, OUTPUT); 
}

void loop()
{
 //estado de los pulsadores
 estadoP1 = digitalRead(P1);
 estadoP2 = digitalRead(P2);
 estadoP3 = digitalRead(P3);
  
  if(estadoP1==1)//si el pulsador 1 de NIVELACIÓN se pulsa
 {
  digitalWrite(Lv, 1);
    //1er led verde se enciende e inicia nivelación
 }
  
 if(estadoP2==1)//si el pulsador 2 se pulsa
 {
  digitalWrite(Rele1, 1);//motor gira sentido horario
  lcd.setCursor(0,0);//posicionar cursor
  lcd.println("    Elevando    ");//mostrar texto en LCD
  lcd.setCursor(0,1);
  lcd.println("     puente     ");
 }
 else//si el pulsador 2 no se pulsa
 {
  digitalWrite(Rele1, 0);//motor no gira
 }
  
 if(estadoP3==1)
 {
  digitalWrite(Rele2, 1);//motor gira sentido antihorario
  lcd.setCursor(0,0);
  lcd.println("  Descendiendo  ");
  lcd.setCursor(0,1);
  lcd.println("     puente     ");
 } 
 else //si el pulsador 3 no se pulsa
 {
  digitalWrite(Rele2,0);//motor no gira
 }
  
 if(estadoP2==0 && estadoP3==0)//si pulsador 2 y 3 no se pulsan
 {
  lcd.setCursor(0,0);
  lcd.println("Puente detenido ");//muestra texto en pantalla LCD
  lcd.setCursor(0,1);
  lcd.println("                ");
 }
}
