/*
╔══════════════════════════════════════════════╗
║           SMART DUSTBIN PROJECT             ║
║      AUTOMATIC TOUCH FREE DUSTBIN           ║
╠══════════════════════════════════════════════╣
║  Developed By : Harpal Makwana              ║
║  Organization : Future Science Hub          ║
║  Project Type : Arduino Automation Project  ║
║  Version      : 2.0                         ║
╚══════════════════════════════════════════════╝

📌 Components Used:
----------------------------------------
➤ Arduino UNO
➤ Ultrasonic Sensor HC-SR04
➤ Servo Motor
➤ LED
➤ Jumper Wires

📌 Features:
----------------------------------------
✔ Automatic Lid Open/Close
✔ Touch Free System
✔ Smart Hygiene Project
✔ Ultrasonic Detection
✔ Servo Automation

📌 Follow Future Science Hub:
----------------------------------------
📺 YouTube  : Future Science Hub
📸 Instagram: @future_science_Hub
📞 WhatsApp : +91 9313758130

*/

#include <Servo.h>   // Servo Library

Servo servo;

// Pin Definitions
int trigPin  = 5;
int echoPin  = 6;
int servoPin = 7;
int led      = 10;

// Variables
long duration, dist, average;
long aver[3];


// ======================================================
//                    SETUP FUNCTION
// ======================================================

void setup()
{
    Serial.begin(9600);

    servo.attach(servoPin);

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(led, OUTPUT);

    // Close Dustbin Lid Initially
    servo.write(150);

    delay(1000);

    servo.detach();

    Serial.println("=================================");
    Serial.println("   FUTURE SCIENCE HUB PROJECT    ");
    Serial.println("      SMART DUSTBIN READY        ");
    Serial.println("=================================");
}


// ======================================================
//                ULTRASONIC MEASURE FUNCTION
// ======================================================

void measure()
{
    digitalWrite(led, HIGH);

    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(15);

    digitalWrite(trigPin, LOW);

    pinMode(echoPin, INPUT);

    duration = pulseIn(echoPin, HIGH);

    // Distance Calculation
    dist = (duration / 2) / 29.1;
}


// ======================================================
//                     MAIN LOOP
// ======================================================

void loop()
{
    // Take Average Distance Reading
    for (int i = 0; i <= 2; i++)
    {
        measure();

        aver[i] = dist;

        delay(10);
    }

    dist = (aver[0] + aver[1] + aver[2]) / 3;


    // ==================================================
    //           OBJECT DETECTED CONDITION
    // ==================================================

    if (dist < 50)
    {
        Serial.println("🟢 Human Detected -> Opening Dustbin");

        servo.attach(servoPin);

        delay(1);

        // Open Lid
        servo.write(0);

        delay(3000);

        // Close Lid
        servo.write(150);

        delay(1000);

        servo.detach();
    }


    // Serial Monitor Output
    Serial.print("Distance : ");
    Serial.print(dist);
    Serial.println(" cm");

    delay(100);
}


/*
╔══════════════════════════════════════════════╗
║              FUTURE SCIENCE HUB             ║
║         LEARN • INNOVATE • INSPIRE          ║
╚══════════════════════════════════════════════╝
*/
