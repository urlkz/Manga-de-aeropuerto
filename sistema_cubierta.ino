#define Interruptor 3
bool estadoInterruptor;

#include <Servo.h>//incluir librería del servomotor
Servo motor;
int grados = 0;

#include <LiquidCrystal.h>//incluir librería de pantalla LCD
LiquidCrystal lcd(8,9,13,12,11,10);

#define trig1 4
#define echo1 5
int tiempo1;
int distancia1;
#define trig2 6
#define echo2 7
int tiempo2;
int distancia2;

void setup()
{
  lcd.begin(16,2);
  pinMode(Interruptor, INPUT);
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);
 
  motor.attach(2);
  motor.write(0);
  motor.write(grados);
  
  digitalWrite(trig2,1);
  delay(1);
  digitalWrite(trig2,0);
  tiempo2=pulseIn(echo2,1);
  distancia2=tiempo2/58.2;
  
   if(distancia2<=5)
    //si la distancia de la manga al avión es menor igual a 5cm
  {
    lcd.setCursor(0,0);//situar cursor en coordenada
    lcd.print("   Iniciar Mov  ");
     //muestra texto en pantalla lcd
    lcd.setCursor(0,1);
    lcd.print("    Cubierta    ");
    delay(2000);
    lcd.clear();//borrar texto de pantalla LCD 
  }
  //Funcionamiento del sensor de parachoques
  digitalWrite(trig1,1);
  delay(1);
  digitalWrite(trig1,0);
  tiempo1=pulseIn(echo1,1);
  distancia1=tiempo1/58.2;
}

void loop()
{
  estadoInterruptor = digitalRead(Interruptor);
  
  if(estadoInterruptor == 1){
  grados++;
   //según medidas, modelo, etc. del avión variar los grados
   if(grados>30 && distancia1<=5)
     //si grados mayor a 30° y distancia de avión a cubierta 
     //menor igual a 5cm
   {
   motor.write(30);//posición de la cubierta:30°
   grados = 30;
   lcd.clear();
   lcd.setCursor(0,0);
   lcd.print("   Cubierta     ");
   lcd.setCursor(0,1);
   lcd.print("  posicionada   ");
  }
   } 
     
   if(grados<=30)//
   {
   motor.write(grados);//motor se posiciona en "x" grados
   lcd.print(0,0);
   lcd.print("   Grados       ");
   lcd.setCursor(3,1);
   lcd.print(grados);
   } 
  if(estadoInterruptor == 0)//si interruptor apagado
  {
   motor.write(0);//motor en posición inicial
  }
}
