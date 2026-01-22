#include <time.h>

int redPin = 2;
int greenPin = 3;
int bluePin = 4;

int redButton = 5;
int greenButton = 6;
int blueButton = 7;

int redButtonVal;
int redButtonOld = 1;

int greenButtonVal;
int greenButtonOld = 1;

int blueButtonVal;
int blueButtonOld = 1;

int dt = 500;
int playerDT = 500;

int testArray[5];
int playerArray[5];

// Initial Sequence Sent to Player
void cpu_sequence()
{
  srand(time(NULL));
  for (int i = 0; i < sizeof(testArray)/2; i++)
  {
    int num = rand()%(4-2+1)+2;
    testArray[i] = num;
  }
  
  
  for (int i = 0; i < sizeof(testArray); i++) {
    digitalWrite(testArray[i], HIGH);
    delay(dt);
    digitalWrite(testArray[i], LOW);
    delay(dt);
  }
}

// Take Player Input
void player_input()
{
  int i = 0;
  while (i < sizeof(testArray)/2){
    redButtonVal = digitalRead(redButton);
    greenButtonVal = digitalRead(greenButton);
    blueButtonVal = digitalRead(blueButton);
    if (redButtonOld == 1 && redButtonVal == 0){
      playerArray[i] = redPin;
      i += 1;
      digitalWrite(redPin, HIGH);
      delay(playerDT);
      digitalWrite(redPin, LOW);
    }
    if (greenButtonOld == 1 && greenButtonVal == 0){
      playerArray[i] = greenPin;
      i += 1;
      digitalWrite(greenPin, HIGH);
      delay(playerDT);
      digitalWrite(greenPin, LOW);
    }
    if (blueButtonOld == 1 && blueButtonVal == 0){
      playerArray[i] = bluePin;
      i += 1;
      digitalWrite(bluePin, HIGH);
      delay(playerDT);
      digitalWrite(bluePin, LOW);
    }
    
    redButtonOld = redButtonVal;
    greenButtonOld = greenButtonVal;
    blueButtonOld = blueButtonVal;
    
  }
}

//Check Input
void check_input()
{
  int win = 0;
  for (int i = 0; i < sizeof(testArray)/2; i++)
  {
    if (testArray[i] != playerArray[i])
    {
      win = 0;
      break;
    } else 
    {
      win = 1;
    }

        
       
  }
  
  if (win == 0)
  {
    digitalWrite(redPin, HIGH);
    delay(dt);
    digitalWrite(redPin, LOW);
    delay(dt);
  } else {
    digitalWrite(greenPin, HIGH);
    delay(dt);
    digitalWrite(greenPin, LOW);
    delay(dt);
  }
  
  
}





void setup()
{
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  
  pinMode(redButton, INPUT_PULLUP);
  pinMode(greenButton, INPUT_PULLUP);
  pinMode(blueButton, INPUT_PULLUP);
  
  
  Serial.begin(9600);
  srand(time(0));
}

void loop()
{
  //redButtonVal = digitalRead(redButton);
  //greenButtonVal = digitalRead(greenButton);
  //blueButtonVal = digitalRead(blueButton);
  
  //Serial.print("Red State: ");
  //Serial.println(redButtonVal);
  //delay(dt);
  
  //Serial.print("Green State: ");
  //Serial.println(greenButtonVal);
  //delay(dt);
  
  //Serial.print("Blue State: ");
  //Serial.println(blueButtonVal);
  //delay(dt);

 
  
  cpu_sequence();
  player_input();
  check_input();
  
  
  
}


