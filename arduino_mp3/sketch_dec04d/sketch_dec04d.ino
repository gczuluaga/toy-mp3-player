//////////////////////////////////////////
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"


SoftwareSerial mySoftwareSerial(10, 11); // RX TX
DFRobotDFPlayerMini myDFPlayer;

# define Start_Byte 0x7E
# define Version_Byte 0xFF
# define Command_Length 0x06
# define End_Byte 0xEF
# define Acknowledge 0x00 //Returns info with command 0x41 [0x01: info, 0x00: no info]
# define ACTIVATED LOW

const int DEBOUNCE_DELAY_V = 30;        // Debounce delay for potmeter - can be adjusted if potmeter reacts to fast/slow

const int potpin = 1;                   // Variables to store potentiometer pin, and states to control for debounce
int lastSteadyStateV = 15;
int lastFlickerableStateV = 15;
int currentStateV;
unsigned long lastDebounceTimeV = 0;


int buttonNext = 2;
int buttonPlayPause = 3;
int buttonPrev = 4;
int testLed = 6;
boolean isPlaying = false;

boolean updateScreen = false;

int songArraySize = 2;
String songs[2] = {"The moon", "Fred"};

String name_song;
int songCounter;


void setup () {

  pinMode(testLed, OUTPUT);
  digitalWrite(testLed, HIGH);
  pinMode(buttonPlayPause, INPUT);
  digitalWrite(buttonPlayPause,HIGH);
  pinMode(buttonNext, INPUT);
  digitalWrite(buttonNext,HIGH);
  pinMode(buttonPrev, INPUT);
  digitalWrite(buttonPrev,HIGH);

  mySoftwareSerial.begin(9600);
  Serial.begin(115200); // Serial connecting computer and Arduino

  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));
  
  if (!myDFPlayer.begin(mySoftwareSerial)) {  //Use softwareSerial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true);
  }
  Serial.println(F("DFPlayer Mini online."));
  
  
  myDFPlayer.volume(15);  //Set volume value. From 0 to 30
  songCounter = 1;
  myDFPlayer.play(songCounter);  //Play the first mp3
  
  isPlaying = true;
  
}

void loop () {

  Serial.write(analogRead(A5)/4);
  //delay(10000);

  // PLAY/PAUSE
  if (digitalRead(buttonPlayPause) == ACTIVATED){
    if(isPlaying)
    {
      digitalWrite(testLed, LOW);
      myDFPlayer.pause();
      delay(500);
      isPlaying = false;

            updateScreen = true;
      delay(50);
    }else
    {
      digitalWrite(testLed, HIGH);
      myDFPlayer.start();
      delay(500);
      isPlaying = true;
    }
  }

  // NEXT
  if (digitalRead(buttonNext) == ACTIVATED){
    if(isPlaying)
    {
      if (songCounter == songArraySize){
        songCounter = 1;
      } else {
          songCounter = songCounter + 1;
        }

      delay(500);
      
    myDFPlayer.next();
    delay(500);

          updateScreen = true;
      delay(50);
    }
  }

  // PREVIOUS
  if (digitalRead(buttonPrev) == ACTIVATED){
    if(isPlaying)
    {

     if (songCounter == 1){
        songCounter = songArraySize;
      } else {
          songCounter = songCounter -1;
        }
      delay(500);

      delay(1000);
      
      myDFPlayer.previous();
      delay(500);
      updateScreen = true;
      delay(50);
    }
  }


  //Volume control with debounce
  currentStateV = map(analogRead(potpin), 0, 1023, 1, 30); // read variable and map
  delay(1);
    if(isPlaying){
      if (currentStateV != lastFlickerableStateV) {        
        lastDebounceTimeV = millis();
        lastFlickerableStateV = currentStateV;
      }
      
      if ((millis() - lastDebounceTimeV) > DEBOUNCE_DELAY_V) {
        if (lastSteadyStateV != currentStateV) {

          myDFPlayer.volume(currentStateV);
        }
        lastSteadyStateV = currentStateV;
      }
            updateScreen = true;
      delay(50);

    }



}
