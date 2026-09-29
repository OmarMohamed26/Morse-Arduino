
size_t char_to_lut_index(char c);
void str_to_morse(char *str);


// the . will be represented with 0 and -- will be represented with 1
// the code will be stored starting from MSB
// the length of the code will be stored in the last 3 bits encoding from 1 to 5 inclusive
typedef uint8_t Morse;

// this lookup table will store codes for all alphanumeric morsecode characters
// it will start at index 0 with A until it reaches Z then it goes from 0 to 9
const PROGMEM Morse lookup[] = {
  0b01000010, // A
  0b10000100, // B
  0b10100100, // C
  0b10000011, // D
  0b00000001, // E
  0b00100100, // F
  0b11000011, // G
  0b00000100, // H
  0b00000010, // I
  0b01110100, // J
  0b10100011, // K
  0b01000100, // L
  0b11000010, // M
  0b10000010, // N
  0b11100011, // O
  0b01100100, // P
  0b11010100, // Q
  0b01000011, // R
  0b00000011, // S
  0b10000001, // T
  0b00100011, // U
  0b00010100, // V
  0b01100011, // W
  0b10010100, // X
  0b10110100, // Y
  0b11000100, // Z
  0b11111101, // 0
  0b01111101, // 1
  0b00111101, // 2
  0b00011101, // 3
  0b00001101, // 4
  0b00000101, // 5
  0b10000101, // 6
  0b11000101, // 7
  0b11100101, // 8
  0b11110101, // 9
};

const uint8_t code_mask = 0b11111000;
const uint8_t length_mask = ~code_mask;

const int OUTPUT_PIN = LED_BUILTIN;
const unsigned long DOT_PULSE_DURATION = 500;

const char *str = "SOS";

#define UNDEFINED_CHAR 256

// comment this line in the final binary it's just used to make sure that
// the program stores morse code for every supported char correctly
// #define DEBUG

#ifdef DEBUG
void decode_morse_debug(Morse code) {
  int length = code & length_mask;
  for (int i = 7; i >= 8 - length; i--) {
    int bit = bitRead(code, i);
    if (bit == 0) {
      Serial.print(".");
    } else {
      Serial.print("-");
    }
  }
  Serial.println();
}
#endif

void setup() {

  #ifdef DEBUG
  Serial.begin(9600);
  for (int i = 0; i < 36; i++) {
    Morse code = pgm_read_byte(lookup + i);
    bool is_letter = i <= 25 ? true : false;
    if (is_letter) {
      Serial.print(char('A' + i));
    } else {
      Serial.print(char(i - ('Z' - 'A') - 1 + '0'));
    }
    Serial.print(" ");
    decode_morse_debug(code);
  }
  #endif

  pinMode(OUTPUT_PIN, OUTPUT);
}

void loop() {
  str_to_morse(str);
}


// takes a given characters and returns the its index in the LUT
size_t char_to_lut_index(char c) {
  char ch = toupper(c);
  if (isAlpha(ch)) {
    return ch - 'A';
  } else if (isDigit(ch)) {
    return ch - '0' + ('Z' - 'A') + 1;
  }
  return UNDEFINED_CHAR;
}

void str_to_morse(char *str) {
  // loop over all the characters one by one
  for (int i = 0; str[i] != '\0'; i++) {
    if (isalnum(str[i])){
      size_t index = char_to_lut_index(str[i]);
      if (index == UNDEFINED_CHAR) {
        continue;
      }
      int code = pgm_read_byte(lookup + index);
      int length = code & length_mask;
      // extract bit information (dot / dash about a given character)
      for (int j = 7; j >= 8 - length; j--) {
        int bit = bitRead(code, j);
        digitalWrite(OUTPUT_PIN, HIGH);
        if (bit == 0) {
          // dot
          delay(DOT_PULSE_DURATION);
        } else {
          // dash
          delay(DOT_PULSE_DURATION * 3);
        }
        // inter element gap
        digitalWrite(OUTPUT_PIN, LOW);
        delay(DOT_PULSE_DURATION);
      }
      // short gap between letters
      digitalWrite(OUTPUT_PIN, LOW);
      delay(DOT_PULSE_DURATION * 3);
    } else if (isSpace(str[i])) {
      // meduim gap between words

      digitalWrite(OUTPUT_PIN, LOW);
      delay(DOT_PULSE_DURATION * 4); // this is correct I have set it to 4 not
    }
  }
}
