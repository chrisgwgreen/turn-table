
#include <Arduino.h>
#include <WiFiManager.h>
#include <ESP8266WiFi.h>
#include <FirebaseClient.h>
#include <WiFiClientSecure.h>
#include <AccelStepper.h>

#define API_KEY "AIzaSyCHYw336mgojZHwjuzyHmH-QHoqdJltHrI"
#define USER_EMAIL "chrisgwgreen@gmail.com"
#define USER_PASSWORD "G8StR21ncy9]"
#define DATABASE_URL "turn-table-3c1de-default-rtdb.europe-west1.firebasedatabase.app"

#define HALFSTEP 8
#define motorPin1 D4
#define motorPin2 D3
#define motorPin3 D2
#define motorPin4 D1

#define ledPin D5

void asyncCB(AsyncResult &aResult);
void printResult(AsyncResult &aResult);

FirebaseApp app;
DefaultNetwork network;
RealtimeDatabase Database;
WiFiClientSecure ssl_client1, ssl_client2;
AccelStepper stepper(HALFSTEP, motorPin1, motorPin3, motorPin2, motorPin4);
UserAuth user_auth(API_KEY, USER_EMAIL, USER_PASSWORD);

using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client1, getNetwork(network)), aClient2(ssl_client2, getNetwork(network));

int endPoint = 1000000;
int direction = 0;
bool isConnected = false;

void blink() {
  digitalWrite(D5, LOW);
  delay(100);
  digitalWrite(D5, HIGH);
  delay(100);
  digitalWrite(D5, LOW);
  delay(100);
  digitalWrite(D5, HIGH);
  delay(100);
  digitalWrite(D5, LOW);
  delay(100);
  digitalWrite(D5, HIGH);
  delay(100);
  digitalWrite(D5, LOW);
  delay(100);
  digitalWrite(D5, HIGH);
  delay(100);
  digitalWrite(D5, LOW);
  delay(100);
}

void setup() {

  Serial.begin(115200);
  
  // LED
  pinMode(D5, OUTPUT);
  digitalWrite(D5, HIGH);
  
  // STEPPER
  stepper.setMaxSpeed(600);
  stepper.setAcceleration(200);
  stepper.moveTo(5000);

  // WIFI
  WiFiManager wm;

  // wm.resetSettings();

  bool res;
  res = wm.autoConnect("Turn Table");  // anonymous ap

  if (!res) {
    Serial.println("Failed to connect");
    // ESP.restart();
  } else {
    Serial.println("Connected");
  }

  blink();

  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();

  // FIREBASE
  Firebase.printf("Firebase Client v%s\n", FIREBASE_CLIENT_VERSION);

  Serial.println("Initializing app...");

  ssl_client1.setInsecure();
  ssl_client2.setInsecure();
  ssl_client1.setBufferSizes(4096, 1024);
  ssl_client2.setBufferSizes(4096, 1024);

  initializeApp(aClient2, app, getAuth(user_auth), asyncCB, "authTask");

  app.getApp<RealtimeDatabase>(Database);

  Database.url(DATABASE_URL);
  Database.setSSEFilters("get,put,patch,keep-alive,cancel,auth_revoked");
  Database.get(aClient, "/direction", asyncCB, true, "streamTask");

  digitalWrite(D5, HIGH);
}

void loop() {
  app.loop();
  Database.loop();

  if (direction == -1 || direction == 1) {
    stepper.run();
  }

  if (!isConnected && app.ready()) {
    blink();

    isConnected = true;
  }
}

void asyncCB(AsyncResult &aResult) {
  printResult(aResult);
}

void printResult(AsyncResult &aResult) {
  if (aResult.isEvent()) {
    Firebase.printf("Event task: %s, msg: %s, code: %d\n", aResult.uid().c_str(), aResult.appEvent().message().c_str(), aResult.appEvent().code());
  }

  if (aResult.isDebug()) {
    Firebase.printf("Debug task: %s, msg: %s\n", aResult.uid().c_str(), aResult.debug().c_str());
  }

  if (aResult.isError()) {
    Firebase.printf("Error task: %s, msg: %s, code: %d\n", aResult.uid().c_str(), aResult.error().message().c_str(), aResult.error().code());
  }

  if (aResult.available()) {
    RealtimeDatabaseResult &RTDB = aResult.to<RealtimeDatabaseResult>();
    if (RTDB.isStream()) {
      Serial.println("----------------------------");
      Firebase.printf("task: %s\n", aResult.uid().c_str());
      Firebase.printf("event: %s\n", RTDB.event().c_str());
      Firebase.printf("path: %s\n", RTDB.dataPath().c_str());
      Firebase.printf("data: %s\n", RTDB.to<const char *>());
      Firebase.printf("type: %d\n", RTDB.type());

      direction = RTDB.to<int>();

      if (direction == -1) {
        stepper.moveTo(-endPoint);
        digitalWrite(D5, HIGH);
      }

      if (direction == 1) {
        stepper.moveTo(endPoint);
        digitalWrite(D5, HIGH);
      }

      if (direction == 0) {
        stepper.stop();
        stepper.setCurrentPosition(0);
        digitalWrite(D5, LOW);
      }

    } else {
      Serial.println("----------------------------");
      Firebase.printf("task: %s, payload: %s\n", aResult.uid().c_str(), aResult.c_str());
    }

    Firebase.printf("Free Heap: %d\n", ESP.getFreeHeap());
  }
}
