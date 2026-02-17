#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <AccelStepper.h>
#include <HX711.h>

// --- Configuration ---
#define STEPPER_TYPE 1 // A4988 = Driver
#define STEPS_PER_REV 200

// Pins
#define PIN_COIN 27
#define PIN_BTN1 34 // Rice 1
#define PIN_BTN2 35 // Rice 2
#define PIN_BTN3 36 // Beans
#define PIN_BTN_CONFIRM 39

// Stepper Pins (Step, Dir)
#define M1_STEP 16
#define M1_DIR 17
#define M2_STEP 18
#define M2_DIR 19
#define M3_STEP 4
#define M3_DIR 5
#define M_ENABLE 12

// Load Cell
#define LC_DT 32
#define LC_SCK 33

// LCD (I2C Addr usually 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Steppers
AccelStepper stepper1(STEPPER_TYPE, M1_STEP, M1_DIR);
AccelStepper stepper2(STEPPER_TYPE, M2_STEP, M2_DIR);
AccelStepper stepper3(STEPPER_TYPE, M3_STEP, M3_DIR);

// Load Cell
HX711 scale;
float calibration_factor = 2280.0; // Adjust this value

// Variables
volatile int coinPulses = 0;
unsigned long lastPulseTime = 0;
int currentCredit = 0;
bool isDispensing = false;

// Prices
const int PRICE_RICE_1 = 10;
const int PRICE_RICE_2 = 15;
const int PRICE_BEANS = 20;

// Interrupt Service Routine for Coin Acceptor
void IRAM_ATTR onCoinPulse() {
  coinPulses++;
  lastPulseTime = millis();
}

void setup() {
  Serial.begin(115200);
  
  // LCD Init
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Grain Vending");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  // Pin Modes
  pinMode(PIN_COIN, INPUT_PULLUP);
  pinMode(PIN_BTN1, INPUT);
  pinMode(PIN_BTN2, INPUT);
  pinMode(PIN_BTN3, INPUT);
  pinMode(PIN_BTN_CONFIRM, INPUT);
  pinMode(M_ENABLE, OUTPUT);
  digitalWrite(M_ENABLE, LOW); // Enable Steppers (Active LOW)

  // Interrupt
  attachInterrupt(digitalPinToInterrupt(PIN_COIN), onCoinPulse, FALLING);

  // Load Cell
  scale.begin(LC_DT, LC_SCK);
  scale.set_scale(calibration_factor);
  scale.tare(); // Reset scale to 0

  // Stepper Config
  stepper1.setMaxSpeed(1000);
  stepper1.setAcceleration(500);
  stepper2.setMaxSpeed(1000);
  stepper2.setAcceleration(500);
  stepper3.setMaxSpeed(1000);
  stepper3.setAcceleration(500);

  delay(2000);
  lcd.clear();
  updateDisplay();
}

void updateDisplay() {
  lcd.setCursor(0, 0);
  lcd.print("Credit: " + String(currentCredit) + " THB   ");
  lcd.setCursor(0, 1);
  lcd.print("1.Rice A: " + String(PRICE_RICE_1) + " B");
  lcd.setCursor(0, 2);
  lcd.print("2.Rice B: " + String(PRICE_RICE_2) + " B");
  lcd.setCursor(0, 3);
  lcd.print("3.Beans : " + String(PRICE_BEANS) + " B");
}

/**
 * @brief Anti-Jamming Function (Unstuck)
 * Rotates the motor backward for 1/4 revolution, then forward to clear blockage.
 * @param motor Pointer to the stuck stepper motor
 */
void unstuck(AccelStepper* motor) {
    Serial.println("Creating agitation sequence (Unstuck)...");
    
    // Save current settings
    float oldSpeed = motor->maxSpeed();
    float oldAccel = motor->acceleration();
    
    // Set aggressive torque settings for unjamming
    motor->setMaxSpeed(500);
    motor->setAcceleration(1000);

    // 1. Move BACKWARDS (Reverse 1/4 turn = 50 steps)
    // Note: move() is relative, moveTo() is absolute
    motor->move(-50); 
    while (motor->distanceToGo() != 0) {
        motor->run();
    }
    delay(200); // Wait for mechanics to settle

    // 2. Move FORWARD slightly past original point
    motor->move(60); 
    while (motor->distanceToGo() != 0) {
        motor->run();
    }

    // Restore settings
    motor->setMaxSpeed(oldSpeed);
    motor->setAcceleration(oldAccel);
}

void dispenseItem(int itemIndex, int price) {
  if (currentCredit < price) {
    lcd.clear();
    lcd.setCursor(0, 1);
    lcd.print("Not Enough Credit!");
    lcd.setCursor(0, 2);
    lcd.print("Need: " + String(price) + " THB");
    delay(2000);
    lcd.clear();
    updateDisplay();
    return;
  }

  isDispensing = true;
  currentCredit -= price;
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dispensing...");
  
  AccelStepper* motor;
  switch (itemIndex) {
    case 1: motor = &stepper1; break;
    case 2: motor = &stepper2; break;
    case 3: motor = &stepper3; break;
    default: return;
  }

  // --- Smart Dispensing Logic ---
  // Target: Dispense until weight is reached OR steps limit (safety)
  // For Prototype: Simulate weight monitoring
  
  long targetSteps = 4000; // Est. for 1 serving
  motor->move(targetSteps);

  unsigned long startTime = millis();
  float lastWeight = scale.get_units(5); // Initial weight
  
  while (motor->distanceToGo() != 0) {
    motor->run();

    // JAM DETECTION LOGIC (Simplified)
    // If running > 2 seconds AND Weight hasn't increased -> STUCK?
    if (millis() - startTime > 2000) {
        float currentWeight = scale.get_units(1); // Fast read
        
        // If weight increased less than 5g in 2 seconds of running
        if (currentWeight - lastWeight < 0.005) { 
             lcd.setCursor(0, 1);
             lcd.print("Jam Detected!   ");
             unstuck(motor); // Trigger Anti-Jam
             
             // Reset timers/checkers after unstuck
             startTime = millis(); 
             lastWeight = currentWeight;
             
             // Resume original path
             motor->move(motor->distanceToGo()); 
             lcd.setCursor(0, 1);
             lcd.print("Resuming...     ");
        }
    }
  }
  
  // Final Shake (Prevent dripping)
  motor->move(-10); 
  while (motor->distanceToGo() != 0) { motor->run(); }

  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("Thank You!");
  delay(2000);
  
  isDispensing = false;
  lcd.clear();
  updateDisplay();
}

void loop() {
  // Check Coin Pulse Timeout (e.g. 500ms after last pulse)
  if (coinPulses > 0 && (millis() - lastPulseTime > 500)) {
    noInterrupts();
    currentCredit += coinPulses; // Assuming 1 pulse = 1 THB
    coinPulses = 0;
    interrupts();
    updateDisplay();
  }

  // Button Handling
  if (!isDispensing) {
    if (digitalRead(PIN_BTN1) == HIGH) { dispenseItem(1, PRICE_RICE_1); delay(500); }
    if (digitalRead(PIN_BTN2) == HIGH) { dispenseItem(2, PRICE_RICE_2); delay(500); }
    if (digitalRead(PIN_BTN3) == HIGH) { dispenseItem(3, PRICE_BEANS); delay(500); }
  }
}
