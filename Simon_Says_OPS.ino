// UF IEEE Open Project Space
// Lecture 5 Project: Simon Says
// Created: 11.28.26
// Updated: 11.28.26

//including and assigning for the lcd screen
#include <LiquidCrystal.h>
LiquidCrystal lcd(11, 12, A0, A1, A2, A3); // The order is RS, E, D4, D5, D6, D7

// made for assigning the level that we win at
const int WIN_LEVEL = 4;

// assigning names and pins to the buttons
const int RED_BUTTON = 6;
const int BLUE_BUTTON = 7;
const int YELLOW_BUTTON = 8;
const int GREEN_BUTTON = 9;

// assigning names and pins to the LEDs
const int RED_LED = 2;
const int BLUE_LED = 3;
const int YELLOW_LED = 4;
const int GREEN_LED = 5;

// assigning the name and pin to the passive buzzer
const int BUZZER = 10;

const int MAX_LENGTH = 100;  // longest that the pattern can be
int pattern[MAX_LENGTH];     // create an array (explored in L6) to store the growing pattern

// this function is what happens when they win
void victory() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("You Win!");
  lcd.setCursor(0, 1);
  lcd.print("Level ");
  lcd.print(WIN_LEVEL);
  lcd.print("!");
  Serial.println("You Win!");

  // PLACEHOLDER light show: chase through the colors 3 times
  for (int round = 0; round < 3; round++) {
    for (int c = 1; c <= 4; c++) {
      blink(c, 150);
    }
  }

  // PLACEHOLDER finale: all LEDs on with a high tone
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BLUE_LED, HIGH);
  digitalWrite(YELLOW_LED, HIGH);
  digitalWrite(GREEN_LED, HIGH);
  tone(BUZZER, 784);
  delay(800);
  noTone(BUZZER);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
}

// this is a band-aid until we learn about interrupts and debouncing,
// to prevent the user pressing a button being counted multiple times
void waitForRelease() {
  while (!digitalRead(RED_BUTTON) || !digitalRead(BLUE_BUTTON)
         || !digitalRead(YELLOW_BUTTON) || !digitalRead(GREEN_BUTTON))
    ;
  delay(30);
}

// to signal end of the game, flash all LEDs three times
// then print a message to the serial monitor
void gameOver() {
  // TODO
  for (int i = 0; i < 3; i++) {
    tone(BUZZER, 200);
    delay(400);
    noTone(BUZZER);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BLUE_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(GREEN_LED, HIGH);
    delay(100);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BLUE_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    delay(100);
  }
  Serial.println("Game Over! Please Play Again.");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.clear();
  lcd.print("Game Over!");
  lcd.setCursor(0, 1);
  lcd.print("Play Again!");

  delay(15000);
  
}

// flash a given LED for a set duration
// color numbers are arbitrary and limited to within this function
void blink(int color, int duration) {
  if (color == 1) {
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 330);
    delay(duration);
    noTone(BUZZER);  
    digitalWrite(RED_LED, LOW);

  } else if (color == 2) {
    digitalWrite(BLUE_LED, HIGH);
    tone(BUZZER, 196); 
    delay(duration);
    noTone(BUZZER);  
    digitalWrite(BLUE_LED, LOW);

  } else if (color == 3) {
    digitalWrite(YELLOW_LED, HIGH);
    tone(BUZZER, 260); 
    delay(duration);
    noTone(BUZZER);  
    digitalWrite(YELLOW_LED, LOW);

  } else if (color == 4) {
    digitalWrite(GREEN_LED, HIGH);
    tone(BUZZER, 392); 
    delay(duration);
    noTone(BUZZER);  
    digitalWrite(GREEN_LED, LOW);
  }
}

// continuously poll each button, until one is pressed
// then, return the number of the button that was pressed (same arbitrary value as before)
int readButton() {
  // TODO
  while (true) {
    if (digitalRead(RED_BUTTON) == LOW) {
      return 1;
    }
    if (digitalRead(BLUE_BUTTON) == LOW) {
      return 2;
    }
    if (digitalRead(YELLOW_BUTTON) == LOW) {
      return 3;
    }
    if (digitalRead(GREEN_BUTTON) == LOW) {
      return 4;
    }
  }
}

// we will wrap this in a function since we expect to use it often
// compare the two values, and return true if they match, otherwise false
bool checkInput(int expected, int actual) {
  // TODO
  if (expected != actual) {
    return false;
  } else {
    return true;
  }
}

void setup() {
  // setting up the lcd screen
  lcd.begin(16, 2);

  Serial.begin(9600);
  // establish pinMode(pin, mode) for each pushbutton and LED
  pinMode(RED_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  pinMode(RED_BUTTON, INPUT_PULLUP);
  pinMode(BLUE_BUTTON, INPUT_PULLUP);
  pinMode(YELLOW_BUTTON, INPUT_PULLUP);
  pinMode(GREEN_BUTTON, INPUT_PULLUP);

  // setting up the buzzer
  pinMode(BUZZER, OUTPUT);
}


// loop has been completed for you
void loop() {
  // put your main code here, to run repeatedly:

  //Clear the LCD Screen and show new text at the start of a new game
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Press to Start");

  // wait until the player presses a button to start the game
  waitForRelease();
  readButton();

  randomSeed(micros());  // this will randomize the game each time
  waitForRelease();
  lcd.clear();  // NEW: remove "Press to Start" once the game begins

  bool lost = false;
  int correctCount = 0;  // this keeps track of levels

  for (int i = 0; i < MAX_LENGTH && !lost; i++) {
    delay(500);
    pattern[i] = random(1, 5);      // upper bound is exclusive, so random integer from 1 to 4
    for (int j = 0; j <= i; j++) {  // iterate through existing pattern
      blink(pattern[j], 500);
      delay(100);  // small delay between flashes
    }
    waitForRelease();
    // now the user starts playing the game
    for (int j = 0; j <= i; j++) {
      int input = readButton();
      blink(input, 250);  // give the user some feedback as they press the buttons
      waitForRelease();
      if (!checkInput(pattern[j], input)) {
        lost = true;
        break;  // we can safely end loop execution early since the player already lost
      }
    }

    // runs once per round, after the player finishes entering the pattern
    if (!lost) {
      correctCount++;
      if (correctCount % 5 == 0) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Level ");
        lcd.print(correctCount / 5);
        lcd.setCursor(0, 1);
        lcd.print("Completed");
        delay(1500);
      }
      // NEW: reaching level 20 means 95 correct, so stop the game here
      if (correctCount >= WIN_LEVEL * 5) {
        break;  // leave the game loop with lost still false
      }
    }
  }

  // NEW: pick the ending
  if (lost) {
    gameOver();
  } else {
    victory();
  }
}