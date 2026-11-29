#include <Wire.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);


SoftwareSerial gps(11, 12);


SoftwareSerial gsm(4, 10);

#define EN1 5
#define IN1 13
#define IN2 3

#define LED1 6
#define LED2 7
#define BUZZER 8
#define EYE_SENSOR 9

#define ALCOHOL A0
#define IR_SENSOR 2

int alcoholValue = 0;

// Eye
unsigned long eyeClosedStart = 1;
bool eyeClosed = false;

// Buzzer
unsigned long lastToggleTime = 1;
bool buzzerState = false;

// MPU
const int MPU = 0x68;
int16_t AcX, AcY, AcZ;

// IR RPM
volatile int pulseCount = 0;
int rpm = 0;
unsigned long lastRPMTime = 0;

// SMS cooldown
unsigned long lastSMS = 0;
const long smsDelay = 20000;


String numbers[] = {
  "+91XXXXXXXXXX",
  "+91XXXXXXXXXX"
};


void IR_ISR() {
  pulseCount++;
}

void setup() {

  pinMode(EN1, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(EYE_SENSOR, INPUT);
  pinMode(IR_SENSOR, INPUT);

  Serial.begin(9600);
  gps.begin(9600);
  gsm.begin(9600);

  Wire.begin();

  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();

  // MPU INIT
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  attachInterrupt(digitalPinToInterrupt(IR_SENSOR), IR_ISR, RISING);

  setSpeed(255);
  digitalWrite(LED1, HIGH);
}

void loop() {

 
  alcoholValue = analogRead(ALCOHOL);

  int speedVal = map(alcoholValue, 0, 300, 255, 0);
  speedVal = constrain(speedVal, 0, 255);

  bool alcoholAlert = false;

  if (alcoholValue > 300) {
    speedVal = 0;
    alcoholAlert = true;
    digitalWrite(LED1, LOW);
  } else {
    digitalWrite(LED1, HIGH);
  }

  setSpeed(speedVal);
  digitalWrite(LED2, (alcoholValue > 100));

  
  bool eyeAlert = false;
  int eyeState = digitalRead(EYE_SENSOR);

  if (eyeState == HIGH) {
    if (!eyeClosed) {
      eyeClosedStart = millis();
      eyeClosed = true;
    }
    if (millis() - eyeClosedStart >= 2000) {
      eyeAlert = true;
    }
  } else {
    eyeClosed = false;
  }

  // 🔹 MPU
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);

  AcX = Wire.read() << 8 | Wire.read();
  AcY = Wire.read() << 8 | Wire.read();
  AcZ = Wire.read() << 8 | Wire.read();

  bool tilt = (abs(AcX) > 8000 || abs(AcY) > 8000);

  // 🔹 RPM
  if (millis() - lastRPMTime >= 1000) {
    rpm = pulseCount * 60;
    pulseCount = 0;
    lastRPMTime = millis();
  }

  bool rpmAlert = (rpm > 900);

 
  if ((alcoholAlert || eyeAlert || tilt || rpmAlert) &&
      millis() - lastSMS > smsDelay) {

    String msg = "ALERT!\n";

    if (alcoholAlert) msg += "Alcohol\n";
    if (eyeAlert) msg += "Sleep\n";
    if (tilt) msg += "Tilt\n";
    if (rpmAlert) msg += "High RPM\n";

    msg += getGPS();

    sendSMS(msg);
    lastSMS = millis();
  }

  
  bool alert = (alcoholAlert || eyeAlert || tilt || rpmAlert);

  if (alert) {
    if (millis() - lastToggleTime >= 300) {
      lastToggleTime = millis();
      buzzerState = !buzzerState;
      digitalWrite(BUZZER, buzzerState);
    }
  } else {
    digitalWrite(BUZZER, LOW);
    buzzerState = false;
  }

 
  lcd.setCursor(0, 0);
  lcd.print("Alc:");
  lcd.print(alcoholValue);
  lcd.print(" RPM:");
  lcd.print(rpm);

  lcd.setCursor(0, 1);

  if (alcoholAlert) lcd.print("ALCOHOL ALERT ");
  else if (eyeAlert) lcd.print("SLEEP ALERT   ");
  else if (tilt) lcd.print("TILT ALERT    ");
  else if (rpmAlert) lcd.print("HIGH RPM      ");
  else lcd.print("NORMAL        ");

  delay(300);
}

// MOTOR
void setSpeed(int speedVal) {
  analogWrite(EN1, speedVal);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

// GPS
String getGPS() {
  return "https://maps.google.com/?q=28.7041,77.1025";
}

// SMS
void sendSMS(String msg) {
  for (int i = 0; i < 2; i++) {

    gsm.println("AT");
    delay(800);

    gsm.println("AT+CMGF=1");
    delay(800);

    gsm.print("AT+CMGS=\"");
    gsm.print(numbers[i]);
    gsm.println("\"");
    delay(800);

    gsm.print(msg);
    delay(800);

    gsm.write(26);

    delay(3000);
  }
}