
// CMPE 311 PROJECT-CE
// Cyclic Executive version of the Async LED Project
// Uses round-robin scheduling with function pointer array

const int led1Pin = 2;
const int led2Pin = 3;

unsigned long previousMillis1 = 0;
unsigned long previousMillis2 = 0;

unsigned long interval1 = 1000;
unsigned long interval2 = 1000;

bool led1State = LOW;
bool led2State = LOW;

int selectedLED = 0;
String inputBuffer = "";

// Function pointer type
typedef void (*TaskFunction)();

// Task prototypes
void taskBlinkLED1();
void taskBlinkLED2();
void taskHandleSerial();
void taskPromptUser();

// Task table (round-robin order)
TaskFunction taskTable[] = {
  taskBlinkLED1,
  taskBlinkLED2,
  taskHandleSerial,
  taskPromptUser
};

const int NUM_TASKS = sizeof(taskTable) / sizeof(taskTable[0]);
int currentTask = 0;

bool promptNeeded = false;

void setup() {
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);

  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);

  Serial.begin(9600);
  Serial.println("What LED? (1 or 2)");
}

void loop() {
  // Run one task per loop (cyclic executive)
  taskTable[currentTask]();

  currentTask++;
  if (currentTask >= NUM_TASKS) {
    currentTask = 0;
  }
}

// Task 1: LED1 blinking
void taskBlinkLED1() {
  unsigned long currentMillis = millis();

  if (interval1 > 0 && currentMillis - previousMillis1 >= interval1 / 2) {
    previousMillis1 = currentMillis;
    led1State = !led1State;
    digitalWrite(led1Pin, led1State);
  }
}

// Task 2: LED2 blinking
void taskBlinkLED2() {
  unsigned long currentMillis = millis();

  if (interval2 > 0 && currentMillis - previousMillis2 >= interval2 / 2) {
    previousMillis2 = currentMillis;
    led2State = !led2State;
    digitalWrite(led2Pin, led2State);
  }
}

// Task 3: Handle Serial input
void taskHandleSerial() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      processInput(inputBuffer);
      inputBuffer = "";
    } 
    else if (c != '\r') {
      inputBuffer += c;
    }
  }
}

// Task 4: Prompt user when needed
void taskPromptUser() {
  if (promptNeeded) {
    if (selectedLED == 0) {
      Serial.println("What LED? (1 or 2)");
    } else {
      Serial.println("What interval (in msec)?");
    }
    promptNeeded = false;
  }
}

// Input processing (same behavior as async version)
void processInput(String input) {
  input.trim();

  if (selectedLED == 0) {
    if (input == "1" || input == "2") {
      selectedLED = input.toInt();
      promptNeeded = true;
    } 
    else {
      Serial.println("Invalid LED. Enter 1 or 2.");
      promptNeeded = true;
    }
  } 
  else {
    unsigned long newInterval = input.toInt();

    if (selectedLED == 1) {
      interval1 = newInterval;
    } 
    else {
      interval2 = newInterval;
    }

    Serial.println("Interval updated.");
    selectedLED = 0;
    promptNeeded = true;
  }
}
