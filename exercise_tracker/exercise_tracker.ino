#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
// -----Pins-----
const int up_buttonPin = 2; 
const int down_buttonPin = 3;
const int confirm_buttonPin = 4;
const int potPin = A0;
const int ledPin = 5;


// ------Variables-----
const unsigned long reminder_ms{60UL * 1000}; // Use 1 min for demonstration purpose, intended to be 24h
unsigned long last_training_time{0};
int optionState = 0;
bool up_lastButtonState = HIGH;  
bool down_lastButtonState = HIGH;  
bool confirm_lastButtonState = HIGH;  
String CCCARE_PHONE_NUMBER = "555-0100";

// -----Workout Plan-----
String exercise_names[8] = {"Arm rainbows", "Ball squats", "Push-Ups", "Glute Bridge", "Cable curls", "Plank", "Calf Stretch", "Child's Pose"};
int amount[8] = {10, 10, 10, 10, 10, 10, 10, 10};
bool is_time[8] = {0, 0, 0, 0, 0, 1, 0, 0};
int difficulty[8];
int pain[8];

// -----Initial Setup-----
void setup() {
  Serial.begin(9600);
  pinMode(up_buttonPin, INPUT_PULLUP); 
  pinMode(down_buttonPin, INPUT_PULLUP); 
  pinMode(confirm_buttonPin, INPUT_PULLUP); 
  pinMode(ledPin, OUTPUT);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  
  display.clearDisplay();     
  display.setTextSize(1);     
  display.setTextColor(WHITE); 
  display.setCursor(0, 0);     
  display.clearDisplay();
  updatemenuScreen();
}

void loop() {
  selection_menu();
  reminder_led();
}

// ------LED Reminder------
void reminder_led(){
  if(millis() - last_training_time >= reminder_ms){
    if ((millis() / 1000) % 2){
      digitalWrite(ledPin, HIGH);
    } else{
      digitalWrite(ledPin, LOW);
    }
  }else{
    digitalWrite(ledPin,LOW);
  }
}

// ------Button------
bool pressed(int pin, bool &lastState){
  bool reading = digitalRead(pin);
  if(reading != lastState){
    delay(20);
    lastState = reading;
    return reading == LOW;
  }
  return false;
}

void WaitForConfirm(){
  while (!pressed(confirm_buttonPin, confirm_lastButtonState)){};
}

//-----Menu------

//Initial menu
void selection_menu() {
  if (pressed(up_buttonPin, up_lastButtonState)) {
    delay(50);
    optionState++;
    updatemenuScreen();
  }else if(pressed(down_buttonPin, down_lastButtonState)){
    delay(50);
    optionState--;
    updatemenuScreen();
  }else if(pressed(confirm_buttonPin, confirm_lastButtonState)){
    if(optionState %2 == 0){
      start_training();
    }
    else{
      export_data();
    }
    updatemenuScreen();
  }
}

//Change the highlighted option
void updatemenuScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 15);
  if (optionState %2 == 0) {
  display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); 
  } else{
    display.setTextColor(SSD1306_WHITE);
  }
  display.print("Start training");
  display.setTextSize(1);
  if (optionState %2 == 0) {
  display.setTextColor(SSD1306_WHITE);
  } else{
  display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); 
  }
  display.setCursor(20, 25);
  display.print("Export Data");
  display.display();
}



// -----Display-----

void print_centered(String text, int y){
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((128-w) / 2, y);
  display.print(text);
}


void showDisplay(const char* line1, const char* line2 = nullptr){
  bool small = strlen(line1) < 10 ||  (line2 && strlen(line2) < 10);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  if(small == true){
    display.setTextSize(2);
  }else{
    display.setTextSize(1);
  }
  if(line2){
    if(small == true){
      print_centered(line1, 20);
      print_centered(line2, 34);
    }
    else{
      print_centered(line1, 12);
      print_centered(line2, 36);
    }
  }
  else{
    print_centered(line1, 25);
  }
  
  display.display();
  delay(1500);
}

// -----Training------

//Training Initializer
void start_training(){
  if(getCount() + 8 > 200){
    showDisplay("Memory Full", "Export now");
    return;
  }
  byte session = getSession() + 1;
  digitalWrite(ledPin, LOW);
  for(int i{0}; i < 8; i++){
    DisplayExercise(i);
    WaitForConfirm();
    if(is_time[i]){
      time_exercise(amount[i], i);
    }
    pain[i] = askInput("How much pain", "do you feel?");
    if(pain[i] >= 7){
      painAlert();
    } 
    difficulty[i] = askInput("How difficult",  "was it?");
    save_entry(session, i, amount[i], difficulty[i], pain[i]);
  }
  last_training_time = millis();
  showDisplay("Done!");
}


// Custom Display only for exercises
void DisplayExercise(int i) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    print_centered(exercise_names[i], 10);
    String quantity = "";
    String confirmation = "";
    if(is_time[i]){
      quantity = String(amount[i]) + " s";
      confirmation = "Confirm when start";
    }
    else{
      quantity = String(amount[i]) + " rep";
      confirmation = "Confirm when done";
    }
    print_centered(quantity, 25);
    print_centered(confirmation, 50);
    display.display();
}

//Timer for the timed exercises
void time_exercise(int seconds, int i){
  for(int s{seconds}; s >= 0; s--){
    time_exercise_display(s, i);
    delay(1000);
  }
}

//Display for timed exercises
void time_exercise_display(int s, int i){
  char buf[6];
  sprintf(buf, "%02d:%02d", s / 60, s%60);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  print_centered(exercise_names[i], 5);
  display.setTextSize(3);
  print_centered(buf, 30);
  display.display();
}

void painAlert(){
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  print_centered("Too much pain!", 0);
  print_centered("Contact CCCare:", 16);
  print_centered(CCCARE_PHONE_NUMBER, 30);
  print_centered("Press Confirm", 54);
  display.display();
  WaitForConfirm();
}


//Display of user input using potentiometer
byte askInput(const char* line1, const char* line2){
  int value{0};
  do {
    value = analogRead(potPin) / 94;
    display.clearDisplay();
    display.setTextSize(1);
    print_centered(line1, 0);
    print_centered(line2, 10);
    display.setTextSize(3);
    print_centered(String(value), 30);
    display.display();
  } 
  while(!pressed(confirm_buttonPin, confirm_lastButtonState));
  return value;
}

// -----Memory------

//Get number of stored entries
byte getCount(){
  byte count = EEPROM.read(0);
  if(count == 255){
    count = 0;
  }
  return count;
}

//Get Last Session number
byte getSession(){
  byte count = getCount();
  if(count == 0){
    return count;
  }
  return EEPROM.read(1 + (count - 1) * 5);
}

//Save the data
//Address 0 : number of stored entries
//Addr = 1 + 5n
//Addr 0 : Session number
//Addr 1 : Exercise Name
//Addr 2 : Number of Rep or Time(s)
//Addr 3 : Difficulty(User Input)
//Addr 4 : Pain(User Input)
void save_entry(byte session, byte exercise_name, byte amount, byte difficulty, byte pain){
  byte count = getCount();
  if(count >= 200){ //Limit due to the memory of the arduino (1024 bytes / 5 different variables = 204.8)
    return;
  }
  int addr{1 + count * 5};
  EEPROM.write(addr, session);
  EEPROM.write(addr + 1, exercise_name);
  EEPROM.write(addr + 2, amount);
  EEPROM.write(addr + 3, difficulty);
  EEPROM.write(addr + 4, pain);
  EEPROM.write(0, count + 1);
}

//Export in a CSV style
void export_data(){
  byte count = getCount();
  Serial.println("Session, Exercise Name, Amount, Difficulty, Pain");
  for (int i{0}; i < count; i++){
    int addr{1 + i * 5};
    byte ex = EEPROM.read(addr + 1);
    Serial.print(EEPROM.read(addr)); //Session
    Serial.print(',');
    Serial.print(exercise_names[ex]); //Exercise Name
    Serial.print(',');
    Serial.print(EEPROM.read(addr + 2)); //Amount
    Serial.print(',');
    Serial.print(EEPROM.read(addr + 3)); //Difficulty
    Serial.print(',');
    Serial.println(EEPROM.read(addr + 4)); //Pain
  }
  Serial.println("END");

   Serial.setTimeout(5000);
  if (Serial.find("OK")) {  // Clear only once the computer has saved the data
    EEPROM.update(0, 0); // Clear memory by resetting the entry count to 0
    showDisplay("Exported");
  } else {
    showDisplay("Not saved", "Try again");
  }
}
