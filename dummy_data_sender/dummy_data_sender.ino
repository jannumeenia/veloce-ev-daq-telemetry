void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}
int i = 0;
void loop() {
  // put your main code here, to run repeatedly:
  i=i+1;
  String output = String(i) + "," +
                  String(40.56 + random(-25, 15), 1) + "," +
                  String(280.25 + random(-25, 15), 1) + "," +
                  String(42.48 + random(-25, 15), 1) + "," +
                  String(50.58 + random(-50, 150), 1) + "," +
                  String(50.57 + random(-50, 150), 1) + "," +
                  String(2.0184 + random(-2, 3), 3) + "," +
                  String(1.4948 + random(-1, 5), 3) + "," +
                  String(30 + random(-25, 45)) + "," +
                  String(30 + random(-25, 60)) + "," +
                  String(4 + random(-3, 5)) + "," +
                  String(12.154 + random(-2, 3), 1)+"," +

                  String(9.849 + random(-2, 3), 2)+"," +
                  String(9.85 + random(-2, 3), 2)+"," +
                  String(9.884+ random(-2, 3), 2)+"," +

                  String(9.858 + random(-2, 3), 1)+"," +
                  String(9.8549 + random(-2, 3), 2)+"," +
                  String(9.855 + random(-2, 3), 2)+"," +

                  String(9.84948 + random(-2, 3), 2)+"," +
                  String(9.858 + random(-2, 3), 2)+"," +
                  String(9.85484 + random(-2, 3), 2)+"," +

                  String(200.684 + random(-200, 380), 2)+"," +
                  String(200.684 + random(-200, 380), 2)+"," +
                  String(200.684 + random(-200, 380), 2)+"," +

                  String(90.684 + random(-200, 80), 2)+"," +
                  String(90.684 + random(-200, 80), 2)+"," +
                  String(90.684 + random(-200, 80), 2)+"," +

                  String(20.684 + random(-15, 80), 2)+"," +
                  String(20.684 + random(-15, 80), 2)+"," +
                  String(20.684 + random(-15, 80), 2)+"," +

                  String(0.684 + random(-0, 1), 5)+"," +
                  String(0.684 + random(-0, 1), 5)+"," +
                  String(0.684 + random(-0, 1), 5)+"," +
                  String(0.684 + random(-0, 1), 5)+"," +

                  String(40.56 + random(-25, 15), 1) + "," +

                  String(9.818 + random(-2, 3), 2)+"," +
                  String(9.818 + random(-2, 3), 2)+"," +
                  String(9.894 + random(-2, 3), 2)+"," +

                  String(200.684 + random(-200, 380), 2)+"," +
                  String(200.684 + random(-200, 380), 2)+"," +
                  String(200.684 + random(-200, 380), 2)+"," +

                  String(40.56 + random(-25, 15), 1) + "," +


                  String(9.818 + random(-2, 3), 2)+"," +
                  String(9.818 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +

                  String(200.684 + random(-200, 380), 2)+"," +
                  String(200.684 + random(-200, 380), 2)+"," +
                  String(200.684 + random(-200, 380), 2)+"," +

                  String(40.56 + random(-25, 15), 1) + "," +

                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +

                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +

                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +

                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"," +
                  String(9.81984 + random(-2, 3), 2)+"\n";

  Serial.print(output);

  if(i>6500){
    i = 2;
  }
delay(48);
}