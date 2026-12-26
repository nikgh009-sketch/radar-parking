#include <Servo.h>
Servo gateServo;

int SERVO_PIN = 2;
int TRIG_PIN = 8;
int ECHO_PIN = 9;
int SOUND_PIN = 6;

unsigned long LastMeasureTime = 0;
unsigned long MeasureTime = 50;
int Open[] = {0, 90, 180};

long dist = 999;
unsigned long LastBeepTime = 0;
bool Beepstate = false;

long getDistanceCm(){
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
  }

void updateBuzzer(unsigned long now, unsigned long OnTime, unsigned long OffTime){
  unsigned long interval = Beepstate ? OnTime : OffTime;
  if (now - LastBeepTime >=  interval){
    LastBeepTime = now;
    Beepstate = !Beepstate;
    digitalWrite(SOUND_PIN, Beepstate ? HIGH : LOW); 
  }
    
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(SOUND_PIN, OUTPUT);
  gateServo.attach(SERVO_PIN);
  gateServo.write(Open[0]);

}

void loop() {
  unsigned long now = millis();

  if (now - LastMeasureTime >= MeasureTime){
    LastMeasureTime = now;
    dist = getDistanceCm();
  }
  if (dist >= 40){
    Beepstate = false;
    digitalWrite(SOUND_PIN, LOW);
    gateServo.write(Open[0]);
  }
  else if (dist >= 15 && dist < 40){
    updateBuzzer(now, 200, 300);
    gateServo.write(Open[1]);
  }
  else{
    updateBuzzer(now, 200, 150);
    gateServo.write(Open[2]);
  }

}
