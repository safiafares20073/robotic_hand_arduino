#include <Servo.h>

Servo servothumb;
Servo servoindex;
Servo servomiddle;
Servo servoring;
Servo servopinky;

int servoPinky = 0;
int servoRing = 0;
int servoMiddle = 0;
int servoIndex = 0;
int servoThumb = 0;

String myRevivedString = "";

void setup() {
  Serial.begin(9600);

  servothumb.attach(9);
  servoindex.attach(10);
  servopinky.attach(11);
  servoring.attach(12);
  servomiddle.attach(13);

  Serial.println("READY");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '$') {
      myRevivedString = "";
    }
    else {
      myRevivedString += c;
    }

    if (myRevivedString.length() == 5) {
      servoPinky  = myRevivedString.charAt(0) - '0';
      servoRing   = myRevivedString.charAt(1) - '0';
      servoMiddle = myRevivedString.charAt(2) - '0';
      servoIndex  = myRevivedString.charAt(3) - '0';
      servoThumb  = myRevivedString.charAt(4) - '0';

      servopinky.write(servoPinky ? 180 : 0);
      servoring.write(servoRing ? 180 : 0);
      servomiddle.write(servoMiddle ? 180 : 0);
      servoindex.write(servoIndex ? 180 : 0);
      servothumb.write(servoThumb ? 180 : 0);

      Serial.print("RECEIVED: ");
      Serial.println(myRevivedString);

      myRevivedString = "";
    }
  }
}  