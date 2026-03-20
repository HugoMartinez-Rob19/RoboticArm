// C++ code
//
#include <Adafruit_LiquidCrystal.h>

#include <Servo.h>

int AnguloHombro = 0;

int AnguloCodo = 0;

int MemoriaHombro = 0;

int MemoriaCodo = 0;

Adafruit_LiquidCrystal lcd_1(0);

Servo servo_9;

Servo servo_10;

void setup()
{
  lcd_1.begin(16, 2);
  pinMode(5, INPUT);
  pinMode(3, INPUT);
  servo_9.attach(9, 500, 2500);
  servo_10.attach(10, 500, 2500);
  pinMode(A1, INPUT);
  pinMode(A0, INPUT);

  lcd_1.print("Sistema listo");
  delay(1000); // Wait for 1000 millisecond(s)
  lcd_1.clear();
}

void loop()
{
  if (digitalRead(5) == 1) {
    MemoriaHombro = AnguloHombro;
    MemoriaCodo += AnguloCodo;
    lcd_1.print("Posicion grabada");
    delay(1000); // Wait for 1000 millisecond(s)
    lcd_1.clear();
  }
  if (digitalRead(3) == 1) {
    lcd_1.clear();
    lcd_1.print("Reproduciendo...");
    servo_9.write(MemoriaHombro);
    servo_10.write(MemoriaCodo);
    delay(1000); // Wait for 1000 millisecond(s)
    lcd_1.clear();
  } else {
    AnguloHombro = map(analogRead(A1), 0, 1023, 0, 180);
    AnguloCodo = map(analogRead(A0), 0, 1023, 0, 180);
    servo_9.write(AnguloHombro);
    servo_10.write(AnguloCodo);
  }
}