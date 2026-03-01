/**
 * State machine trafic light.
 * 
 * This sketch illustrates the use of a state machine
 * to drive a traffic light. A series of red, amber
 * and green LEDs are flashed on and off in approximately the same
 * order as a British traffic light.
 * 
 * Authro: Mario Gianota <gianotamario@gmail.com> 15 March 2021
 */

int nextState;                // The next state the machine will enter
int currentState;             // The current state the machine is in

unsigned long startTime;      // Holds a record of the loop start time
unsigned long elapsedTime;    // Accumulates the loop time

//
// States the machine can be in
//
#define STATE_GREEN_INIT 1
#define STATE_GREEN 2
#define STATE_FLASHING_AMBER_ON 3
#define STATE_FLASHING_AMBER_OFF 4
#define STATE_FLASHING_AMBER_TIMEOUT 5
#define STATE_RED 12

int numAmberFlashes;        // The number of times the amber light flashes

void setup() {
  nextState = STATE_GREEN;
  currentState = nextState;
  numAmberFlashes = 0;
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
}

void loop() {
  // record the time
  startTime = millis();
  
  // Decode and execute the current state
  switch(currentState) {
    case STATE_GREEN:
      showGreen();
      if( elapsedTime >= 1000 * 5 ) { // 5 second timeout
        elapsedTime = 0;
        nextState = STATE_FLASHING_AMBER_ON;
      }
    break;
    case STATE_FLASHING_AMBER_ON:
      flashAmberOn();
      if( elapsedTime >= 1000 ) { // 1 second timeout
        elapsedTime = 0;
        
        numAmberFlashes++;
        if( numAmberFlashes < 5 ) {
          nextState = STATE_FLASHING_AMBER_OFF;
        } else {
          numAmberFlashes = 0;
          nextState = STATE_RED;          
        }
      }
    break;
    case STATE_FLASHING_AMBER_OFF:
      flashAmberOff();
      if( elapsedTime >= 1000 ) { // 1 second timeout
        elapsedTime = 0;
        nextState = STATE_FLASHING_AMBER_ON;
      }
    break;
    case STATE_RED:
      showRed();
      if( elapsedTime >= 1000 * 5) { // 5 second timeout
        elapsedTime = 0;
        nextState = STATE_GREEN;
      }
    break;
  }

  // switch to the next state
  currentState = nextState;
  
  // Accumulate elapsed time
  elapsedTime += millis() - startTime;
}

void showGreen() {
  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);
}

void flashAmberOn() {
  digitalWrite(2, LOW);
  digitalWrite(3, HIGH);
  digitalWrite(4, LOW);  
}

void flashAmberOff() {
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);  
}

void showRed() {
  digitalWrite(2, LOW);
  digitalWrite(3, LOW);
  digitalWrite(4, HIGH);  
  
}
