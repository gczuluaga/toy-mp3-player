#include "U8g2lib.h"

//U8GLIB_SH1106_128X64 u8g(U8G_I2C_OPT_NONE);
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);


//# define ACTIVATED LOW

boolean on_new  = true;
byte playButtonState = 0;
byte nextButtonState = 0;
byte prevButtonState = 0;
byte playlastButtonState = LOW;
byte nextlastButtonState = LOW;
byte prevlastButtonState = LOW;

// initial states
boolean isPlaying = false;
boolean updateScreen = false;

// Buttons
int buttonPlayPause = 3;
int buttonNext = 2;
int buttonPrev = 4;
int testLed = 6;


// Debounce buffer vars
unsigned long debounceDuration = 50; // millis
unsigned long lastTimeButtonStateChanged = 0;

// List of songs
int songArraySize = 2;
String songs[2] = {"The moon", "Fred"};
String name_song;
int songCounter;

void setup() {

  pinMode(testLed, OUTPUT);
  digitalWrite(testLed, LOW);
  pinMode(buttonPlayPause, INPUT);
  pinMode(buttonNext, INPUT);
  pinMode(buttonPrev, INPUT);

  Serial.begin(115200); // Serial connecting computer and Arduino

  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));

  
  Serial.println(F("DFPlayer Mini online."));

  isPlaying = false;

  // DISPLAY INTRO PAGE
  u8g2.begin();
  u8g2.firstPage(); 
  do{
    flashPage();  
  }while(u8g2.nextPage());
  delay(500);
  
}


void loop() {

  //Serial.println(F("Begining of loop") );

  // Initial idle state after turning on
  if(on_new){
      Serial.println(F("Waiting for action ...") );
      while (on_new) {
        if ((millis() - lastTimeButtonStateChanged) > debounceDuration) {
          byte playButtonState = digitalRead(buttonPlayPause);
          if (playButtonState != playlastButtonState) {
            Serial.print(F("Initializing"));
            lastTimeButtonStateChanged = millis();
            playlastButtonState = playButtonState;
            digitalWrite(testLed, HIGH);
            isPlaying = true;
            on_new = false; // Escape while loop
            u8g2.firstPage();  
    do {player();
      updateScreen = false;
      }while ( u8g2.nextPage() );
            delay(500); //Purge debounce buffer
        }
      }
    }
  }

  // PLAY/PAUSE
  if (!on_new){
    
    // Check for button state change
    playButtonState = digitalRead(buttonPlayPause);
    nextButtonState = digitalRead(buttonNext);
    prevButtonState = digitalRead(buttonPrev);

    Serial.print(F("buttonPlayPause STATUS: "));
    Serial.println(nextButtonState);
    Serial.println(nextlastButtonState);

    if (playButtonState != playlastButtonState) {
      lastTimeButtonStateChanged = millis();
      delay(debounceDuration + 1);
    }

    if (nextButtonState != nextlastButtonState) {
      lastTimeButtonStateChanged = millis();
      delay(debounceDuration + 1);
    }

    if (prevButtonState != prevlastButtonState) {
      lastTimeButtonStateChanged = millis();
      delay(debounceDuration + 1);
    }


    Serial.println(millis());
    // Debounce buffer time
    if ((millis() - lastTimeButtonStateChanged) > debounceDuration) {
        Serial.println(F("HERE 2"));
//        Serial.print(F("buttonPlayPause STATUS: "));
//        Serial.println(nextButtonState);
        
        if (playButtonState == HIGH) {
          //STOP or START
          if(isPlaying == 1){
            Serial.println(F("STOP"));
            digitalWrite(testLed, LOW);
            isPlaying = false;
          } else if(isPlaying == 0){
            Serial.println(F("START"));
            digitalWrite(testLed, HIGH);
            isPlaying = true;
          }
          updateScreen = true;
          playlastButtonState = playButtonState;
          delay(200); 
        } 

        if (nextButtonState == HIGH) {
          Serial.println(F("NEXT"));
          if (songCounter == songArraySize){
            songCounter = 1;
          } else {
              songCounter = songCounter + 1;
          }
          updateScreen = true;
          nextlastButtonState = nextButtonState;
          delay(200); 
      } 

        if (prevButtonState == HIGH) {
          Serial.println(F("NEXT"));
          if (songCounter == songArraySize){
            songCounter = 1;
          } else {
              songCounter = songCounter - 1;
          }
          updateScreen = true;
          prevlastButtonState = prevButtonState;
          delay(200); 
      } 
      
    }
    
    // save the reading. Next time through the loop, it'll be the lastButtonState:
//    lastButtonState = buttonState;
    delay(100);
    }
    //updateScreen = true;

//  // PREVIOUS
//  if (digitalRead(buttonPrev) == ACTIVATED){
//    if(isPlaying)
//    {
//
//     if (songCounter == 1){
//        songCounter = songArraySize;
//      } else {
//          songCounter = songCounter-1;
//        }
//      delay(500);
//      
////      u8g.firstPage();
////      do {
////        draw_new_song(songCounter);
////      } while (u8g.nextPage() );
////      delay(1000);
//      
//     updateScreen = true;
//     delay(50);
//    }
//  }
  
  //Updating the dispaly

  
  if(updateScreen)
  {
    u8g2.firstPage();  
    do {player();
      updateScreen = false;
      }while ( u8g2.nextPage() );
  }

}
