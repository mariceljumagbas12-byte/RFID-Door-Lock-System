
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// RFID reader pins
#define SS_PIN 10
#define RST_PIN 9

// Output pins
#define SERVO_PIN 6
#define GREEN_LED 4
#define RED_LED 5
#define BUZZER 7

MFRC522 rfid(SS_PIN, RST_PIN);
Servo doorServo;

// DFA states
enum State {
  LOCKED,
  GRANTED,
  DENIED
};

State currentState = LOCKED;

// Replace this example UID with your own RFID card UID
byte authorizedUID[] = {0xA3, 0xB2, 0xC1, 0xD4};
const byte UID_LENGTH = 4;

unsigned long stateStartTime = 0;

const unsigned long UNLOCK_TIME = 5000;
const unsigned long DENIED_TIME = 2000;

bool isAuthorizedCard() {
  if (rfid.uid.size != UID_LENGTH) {
    return false;
  }

  for (byte i = 0; i < UID_LENGTH; i++) {
    if (rfid.uid.uidByte[i] != authorizedUID[i]) {
      return false;
    }
  }

  return true;
}

void lockDoor() {
  doorServo.write(0);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void enterLockedState() {
  currentState = LOCKED;
  lockDoor();
  Serial.println("STATE S0: DOOR LOCKED");
}

void enterGrantedState() {
  currentState = GRANTED;
  stateStartTime = millis();

  doorServo.write(90);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.println("STATE S1: ACCESS GRANTED");
  Serial.println("Door unlocked for 5 seconds.");
}

void enterDeniedState() {
  currentState = DENIED;
  stateStartTime = millis();

  doorServo.write(0);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER, HIGH);

  Serial.println("STATE S2: ACCESS DENIED");
}

void setup() {
  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  doorServo.attach(SERVO_PIN);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  enterLockedState();

  Serial.println("RFID DOOR LOCK SYSTEM READY");
  Serial.println("Scan your RFID card.");
}

void loop() {

  // S1: Wait for automatic relocking
  if (currentState == GRANTED) {
    if (millis() - stateStartTime >= UNLOCK_TIME) {
      enterLockedState();
      Serial.println("Automatic relocking completed.");
    }
    return;
  }

  // S2: Wait for denial alert to finish
  if (currentState == DENIED) {
    if (millis() - stateStartTime >= DENIED_TIME) {
      digitalWrite(RED_LED, LOW);
      digitalWrite(BUZZER, LOW);

      enterLockedState();
      Serial.println("System ready for another scan.");
    }
    return;
  }

  // S0: Read RFID card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  Serial.print("Card UID: ");

  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }

  Serial.println();

  if (isAuthorizedCard()) {
    enterGrantedState();
  } else {
    enterDeniedState();
  }

  // Stop communication with the scanned card
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
