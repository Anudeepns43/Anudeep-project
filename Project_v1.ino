 #include <LiquidCrystal_I2C.h>
 #include <SoftwareSerial.h>
 #include <Servo.h>
 #include <wire.h>
 LiquidCrystal_I2C lcd(0x27,16,2);
 Servo door;
 int a=4;//ultrasonic distance limit
 int pos=0;//servo onitial
 const int TrigPin=2;
 const int EchoPin=3;
 int distance;
 float duration;
 String Password="1234";
 String input="";
 String Passkey="";
 SoftwareSerial BT(10, 11); //Rx-10, Tx-11
 
 void setup()
 {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
 pinMode(TrigPin,OUTPUT);
 pinMode(EchoPin,INPUT);
 pinMode(13,OUTPUT);
 door.attach(12);
 door.write(0);
 BT.begin(9600);
 }
 void loop()
 {
  //digitalWrite(trigpin,LOW);
  //delayMicroseconds(2);
  //digitalWrite(trigpin,HIGH);
  //delayMicroseconds(10);
  //digitalWrite(trigpin,LOW);
  
  /*duration=pulseIn(echopin,HIGH);
  distance=duration*0.034/2;
  if(distance<=a)
  {
    lcd.print("Enter password");
    delay(2000);
    lcd.clear();*/
 if (BT.available()) 
  {
    Passkey = BT.readString();
    if (Passkey && Passkey!='A') 
    {
      lcd.print(Passkey);
      input += Passkey;
    }
      if(Passkey == 'A')
      {
        lcd.clear();
        //int i=3;
        if (input == Password )
        {
          //lcd.print("Door Open");
          BT.println("Door open");
          digitalWrite(13,HIGH);
          //door.Write(90);  
         // i++;
        }
        else if(input != Password)
        {
          digitalWrite(13,LOW);
        // lcd.clear()
        // lcd.print( "2 Attempts Left");
         //Door.Write(0);
        }

      }
  }
 }