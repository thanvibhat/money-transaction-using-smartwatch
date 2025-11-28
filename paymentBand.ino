#include <LiquidCrystal_I2C_Hangul.h>
LiquidCrystal_I2C_Hangul lcd(0x27, 16, 2);
#include <IOXhop_FirebaseESP32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#include <MFRC522.h>
#define SS_PIN 5
#define RST_PIN 2
const int buzzer = 13;

// OLED display width and height, in pixels
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Create display object (I2C address 0x3C is common for most OLEDs)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
MFRC522 mfrc522(SS_PIN, RST_PIN);
int walletbalance1;
int updatedbal1;

#define FIREBASE_HOST "cardless-a84d1-default-rtdb.firebaseio.com"                         // the project name address from firebase id
#define FIREBASE_AUTH "YNTfk2j44zubhVxwBjZykAXH9LidSKRbIkhSWniL"            // the secret key generated from firebase
#define WIFI_SSID "Vaibhav"                                           // input your home or public wifi name 
#define WIFI_PASSWORD "8147882612"

void setup() {
  // Initialize serial
  Serial.begin(115200);
  Serial.println("OLED Test Starting...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("connecting");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  delay(200);
  Serial.println();
  Serial.print("connected: ");
  Serial.println(WiFi.localIP());

  delay(200);
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
  delay(200);
  SPI.begin();      // Initiate  SPI bus
  mfrc522.PCD_Init();   // Initiate MFRC522
  Serial.println("Approximate your card to the reader...");
  Serial.println();
  pinMode(buzzer, OUTPUT);
  // Initialize display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }

  // Clear the buffer
  display.clearDisplay();

  // Set text size and color
  display.setTextSize(1);               // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);  // Draw white text

  // Display text
  display.setCursor(0, 0);
  display.println("WELCOME");
  //display.setTextSize(2);
  display.setCursor(0, 40);
  display.println("Wallet Balance:");
  //  display.setCursor(0, 50);
  //  display.println("Amount");
  display.setTextSize(1);
  display.display();
  buzzeron();
}

void readrfid()
{
  // Look for new cards
  if ( ! mfrc522.PICC_IsNewCardPresent())
  {
    return;
  }
  // Select one of the cards
  if ( ! mfrc522.PICC_ReadCardSerial())
  {
    return;
  }
  //Show UID on serial monitor
  Serial.print("UID tag :");
  String content = "";
  byte letter;
  for (byte i = 0; i < mfrc522.uid.size; i++)
  {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  Serial.println();
  Serial.print("Message : ");
  content.toUpperCase();
  if ((content.substring(1) == "1A 2E 09 81") ) //change here the UID of the card/cards that you want to give access
  {
    buzzeron();
    Serial.println("Authorized access ");
    Serial.println();
    content = "";
    lcd.clear();
    lcd.setCursor(0, 1);
    lcd.print("Authorized Access");
    delay(1000);
    walletbalance1 = Firebase.getFloat("walletbalance1");
    Serial.println(walletbalance1);
    updatedbal1 = walletbalance1 - 20;
    Firebase.setFloat("walletbalance1", updatedbal1);
    delay(100);
    display.setCursor(0, 50);
    display.println(updatedbal1);
    display.setTextSize(1);
    display.display();

  }

  if ((content.substring(1) == "B9 92 9E 68") ) //change here the UID of the card/cards that you want to give access
  {
    buzzeron();
    Serial.println("Authorized access ");
    Serial.println();
    content = "";
    lcd.clear();
    lcd.setCursor(0, 1);
    lcd.print("Authorized Access");
    delay(1000);
    walletbalance1 = Firebase.getFloat("walletbalance1");
    Serial.println(walletbalance1);
    updatedbal1 = walletbalance1 - 50;
    Firebase.setFloat("walletbalance1", updatedbal1);
    delay(100);
    display.setCursor(0, 50);
    display.println(updatedbal1);
    display.setTextSize(1);
    display.display();

  }
}

void buzzeron()
{
  digitalWrite(buzzer, HIGH);
  delay(200);
  digitalWrite(buzzer, LOW);
  delay(200);
}

void loop()
{
  readrfid();
}
