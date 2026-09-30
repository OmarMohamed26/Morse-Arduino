
size_t char_to_lut_index(char c);
void str_to_morse(const char *str);

// the . will be represented with 0 and - will be represented with 1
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

// LED_BUILTIN is wired to pin 13 on the arduino uno r3 board
const int OUTPUT_PIN = LED_BUILTIN;
// the duration is in ms
const unsigned long DOT_PULSE_DURATION = 500;

// the custom str that we want to display the morse code of
const char *str = "SOS";

#define UNDEFINED_CHAR 256

// comment this line in the final binary it's just used to make sure that
// the program stores morse code for every supported char correctly
// #define DEBUG

#ifdef DEBUG
void decode_morse_debug(Morse code)
{
    int length = code & length_mask;
    for (int i = 7; i >= 8 - length; i--)
    {
        int bit = bitRead(code, i);
        if (bit == 0)
        {
            Serial.print(".");
        }
        else
        {
            Serial.print("-");
        }
    }
    Serial.println();
}
#endif

void setup()
{

#ifdef DEBUG
    // 9600 is the bits per second rate (baud) used to send data
    // we use 9600 because it's the default and it's more than enough for our use case
    Serial.begin(9600);
    for (int i = 0; i < 36; i++)
    {
        // we can't treat the lookup table as a normal array because it's stored
        // in the flash memory of our program not in SRAM as normal variables
        Morse code = pgm_read_byte(lookup + i);
        bool is_letter = i <= 25 ? true : false;
        if (is_letter)
        {
            Serial.print(char('A' + i));
        }
        else
        {
            Serial.print(char(i - ('Z' - 'A') - 1 + '0'));
        }
        Serial.print(" ");
        decode_morse_debug(code);
    }
#endif

    // setting up the led that we will use for output
    pinMode(OUTPUT_PIN, OUTPUT);
}

void loop()
{
    str_to_morse(str);
}

// takes a given character and returns the its index in the LUT
// this function handles unsupported characters well

// the last return case shouldn't be reachable with our code but just to avoid
// undefined behaviour if it was reached with other code using this function
size_t char_to_lut_index(char c)
{
    char ch = toupper(c);
    if (isAlpha(ch))
    {
        return ch - 'A';
    }
    else if (isDigit(ch))
    {
        return ch - '0' + ('Z' - 'A') + 1;
    }
    return UNDEFINED_CHAR;
}

void str_to_morse(const char *str)
{
    // loop over all the characters one by one
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (isalnum(str[i]))
        {
            size_t index = char_to_lut_index(str[i]);

            // we can't treat the lookup table as a normal array because it's stored
            // in the flash memory of our program not in SRAM as normal variables
            int code = pgm_read_byte(lookup + index);
            int length = code & length_mask;
            // extract bit information (dot / dash about a given character)
            for (int j = 7; j >= 8 - length; j--)
            {
                int bit = bitRead(code, j);
                digitalWrite(OUTPUT_PIN, HIGH);
                if (bit == 0)
                {
                    // dot
                    delay(DOT_PULSE_DURATION);
                }
                else
                {
                    // dash
                    delay(DOT_PULSE_DURATION * 3);
                }
                // inter element gap
                digitalWrite(OUTPUT_PIN, LOW);
                delay(DOT_PULSE_DURATION);
            }
            // short gap between letters
            digitalWrite(OUTPUT_PIN, LOW);
            // this is correct I have set it to 2 not 3 because it has already
            // waited 1 after the end of the previous dot/dash
            delay(DOT_PULSE_DURATION * 2);
        }
        else if (isSpace(str[i]))
        {
            // medium gap between words

            digitalWrite(OUTPUT_PIN, LOW);
            // this is correct I have set it to 4 not 7 because it has already
            // waited 3 after the end of the previous letter
            delay(DOT_PULSE_DURATION * 4);
        }
        else
        {
            continue;
        }
    }
}
