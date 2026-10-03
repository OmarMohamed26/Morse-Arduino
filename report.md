---
# ==============================================================================
#  REPORT CONFIGURATION (EDIT THIS SECTION ONLY)
# ==============================================================================
header-includes:
    # 1. Report Details
    - '\newcommand{\reportTitle}{Microcontroller Lab 1}'
    - '\newcommand{\reportSubtitle}{Morse Code Generator using Arduino UNO}'
    
    # 2. Course Details
    - '\newcommand{\courseName}{Computer Organization}'
    - '\newcommand{\courseCode}{CSE321}'
    
    # 3. Student Details
    - '\newcommand{\studentName}{Omar Mohamed Abd-El-Mohsen Moustafa}'
    - '\newcommand{\studentID}{24010467}'
    - '\newcommand{\studentTwoName}{Abd-El-Rhaman Mohamed Mohamed Seif}'
    - '\newcommand{\studentTwoID}{24010397}'
    
    # --------------------------------------------------------------------------
    #  Formatting Packages (Do not edit below unless necessary)
    # --------------------------------------------------------------------------
    - '\usepackage{fancyhdr}'
    - '\usepackage{graphicx}'
    - '\usepackage{listings}'
    - '\usepackage{xcolor}'
    - '\usepackage{lastpage}'
    - '\usepackage{titling}'
    - '\pagestyle{fancy}'
    - '\fancyhead[L]{Alexandria University \\ Faculty of Engineering}'
    - '\fancyhead[R]{Computer and Systems Engineering \\ \courseName\ (\courseCode)}'
    - '\fancyfoot[L]{}'
    - '\fancyfoot[C]{Page \thepage\ of \pageref{LastPage}}'
    - '\fancyfoot[R]{}'
    - '\definecolor{codegreen}{rgb}{0,0.6,0}'
    - '\definecolor{codegray}{rgb}{0.5,0.5,0.5}'
    - '\definecolor{codepurple}{rgb}{0.58,0,0.82}'
    - '\definecolor{backcolour}{rgb}{0.95,0.95,0.92}'
    - '\lstdefinestyle{mystyle}{backgroundcolor=\color{backcolour}, commentstyle=\color{codegreen}, keywordstyle=\color{magenta}, numberstyle=\tiny\color{codegray}, stringstyle=\color{codepurple}, basicstyle=\ttfamily\footnotesize, breakatwhitespace=false, breaklines=true, captionpos=b, keepspaces=true, numbers=left, numbersep=5pt, showspaces=false, showstringspaces=false, showtabs=false, tabsize=2}'
    - '\usepackage{caption}'
    - '\DeclareCaptionFormat{listing}{\colorbox{gray!20}{\parbox{\dimexpr\linewidth-2\fboxsep\relax}{#1#2#3}}}'
    - '\captionsetup[lstlisting]{format=listing, labelfont={color=black}, textfont={color=black}, singlelinecheck=false, margin=0pt, font={bf,footnotesize}}'
    - '\lstset{style=mystyle, frame=single, frameround=tttt, rulecolor=\color{black}, numbers=none}'
    - '\usepackage{caption}'
    - '\captionsetup[figure]{font=small,labelfont=bf}'
    - '\usepackage{float}' # Keeps images where you put them
    - '\floatplacement{figure}{H}'

    
    # Set PDF Metadata
    - '\hypersetup{pdftitle={\reportTitle}, pdfauthor={\studentName, \studentTwoName}}'

# ==============================================================================
#  PANDOC SETTINGS
# ==============================================================================
geometry: margin=1in
colorlinks: true
linkcolor: violet
urlcolor: blue
toccolor: black
fontsize: 12pt
numbersections: true

# Note: title, author, and date are intentionally removed to prevent a duplicate title page
---

\begin{center}
\vspace{2cm}

\Huge \textbf{\reportTitle} \\
\Large \textbf{\reportSubtitle}

\vspace*{1cm}
\Large \textbf{Alexandria University} \\
\large Faculty of Engineering \\
Computer and Systems Engineering Department


\vspace{1cm}

\large \textbf{Course:} \courseName\ (\courseCode)

\vspace{2cm}

\textbf{Submitted by:} \\
\studentName\ (ID: \studentID) \\
\studentTwoName\ (ID: \studentTwoID)

\vspace{1.5cm}

\today

\end{center}

\newpage

\tableofcontents

\newpage

# Introduction & Lab Objectives

## Introduction
Digital output manipulation is a foundational concept in microcontroller programming. By controlling the voltage level of general-purpose input/output (GPIO) pins, microcontrollers can interface with various physical transducers such as LEDs, buzzers, relays, and displays. This laboratory assignment focuses on applying digital output operations using the Arduino UNO platform to generate International Morse Code signals.

## Lab Objectives
- Understand and configure digital output pins on the Arduino UNO.
- Implement precise timing control using delay functions to represent temporal elements of Morse Code.
- Generate the universal distress signal **SOS** (`... --- ...`) using an onboard LED indicator.

---

# International Morse Code Specifications

International Morse Code encodes characters using sequences of short and long signals (dots and dashes) along with defined temporal pauses between elements, letters, and words. The standard timing rules are defined as follows:

- **Dot (dit) ($\cdot$):** A short mark; duration is one time unit ($1u$).
- **Dash (dah) ($-$):** A longer mark; duration is three time units ($3u$).
- **Inter-element gap:** The pause between dots and dashes within a single character; duration is one time unit ($1u$).
- **Short gap (between letters):** The pause between characters; duration is three time units ($3u$).
- **Medium gap (between words):** The pause between words; duration is seven time units ($7u$).

For this assignment, the primary message to transmit is **SOS**:
- **S** ($\cdot \cdot \cdot$): Three dots separated by single dot pauses.
- **O** ($- - -$): Three dashes separated by single dot pauses.
- **S** ($\cdot \cdot \cdot$): Three dots separated by single dot pauses.

---

# Hardware Description & Schematic

## Hardware Components
1. **Arduino UNO R3 Board:** Powered by the ATmega328P microcontroller operating at 16 MHz.
2. **LED Indicator:** The built-in surface-mount LED connected to digital pin 13 (`LED_BUILTIN`), eliminating the need for an external breadboard circuit while allowing direct visual verification.
3. **USB Cable:** Used for programming and powering the Arduino board from a development workstation.

## Schematic Diagram & Circuit Description
The Arduino UNO controls the indicator LED through digital pin 13. Internally, pin 13 is connected to an onboard current-limiting resistor and the cathode/anode of the built-in LED. Setting pin 13 to `HIGH` sources current through the LED, illuminating it. Setting pin 13 to `LOW` turns the LED off.

```
      +-------------------------------------------------------+
      |                      Arduino UNO                      |
      |                                                       |
      |   [PIN 13 (LED_BUILTIN)] --- [ 1kΩ Resistor ] --- [LED] --- (GND)
      +-------------------------------------------------------+
```

---

# Software Implementation & Architecture

While the baseline lab requirement specifies the transmission of the "SOS" distress signal, we added an **extra piece of work**: a robust, generalized Morse Code translation engine supporting all alphanumeric characters (A-Z, 0-9) with optimized memory usage.

## Bit-Packing Strategy & Flash Memory Optimization (`PROGMEM`)
To store Morse code representations efficiently without wasting SRAM on the ATmega328P, each character's Morse sequence is bit-packed into a single `uint8_t`:
- **Bits [7:3]:** Store dots (`0`) and dashes (`1`) starting from the Most Significant Bit (MSB).
- **Bits [2:0]:** Store the exact sequence length (1 to 5 elements).
- **`PROGMEM`:** The lookup table is stored in Flash memory to preserve SRAM.

```cpp
// Bit-packed lookup table stored in Flash memory (PROGMEM)
const PROGMEM uint8_t lookup[] = {
    0b01000010, // A (.-, length 2)
    0b10000100, // B (-..., length 4)
    0b11100011, // O (---, length 3)
    0b00000011, // S (... , length 3)
    // ... (A-Z, 0-9)
};

const uint8_t code_mask = 0b11111000;
const uint8_t length_mask = ~code_mask;
```

## Core Translation and Timing Algorithm
The `str_to_morse` function iterates through each character, retrieves its bit-packed code from Flash memory via `pgm_read_byte()`, and drives the digital pin with precise timing delays. 

Note on timing logic: To achieve the standard 3-unit short gap between letters and 7-unit medium gap between words, the code accounts for pauses already executed at the end of each dot/dash (1 unit) and each letter (3 units). Thus, the short gap delay is set to `2` ($3u - 1u$) and the word gap delay is set to `4` ($7u - 3u$).

```cpp
void str_to_morse(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (isalnum(str[i]))
        {
            size_t index = char_to_lut_index(str[i]);
            int code = pgm_read_byte(lookup + index);
            int length = code & length_mask;

            // Extract bit information (dot / dash)
            for (int j = 7; j >= 8 - length; j--)
            {
                int bit = bitRead(code, j);
                digitalWrite(OUTPUT_PIN, HIGH);
                if (bit == 0) {
                    delay(DOT_PULSE_DURATION); // Dot (1u)
                } else {
                    delay(DOT_PULSE_DURATION * 3); // Dash (3u)
                }
                digitalWrite(OUTPUT_PIN, LOW);
                delay(DOT_PULSE_DURATION); // Inter-element gap (1u)
            }
            // Short gap between letters (3u total).
            // Set to 2 instead of 3 because 1 unit
            // was already waited after the last dot/dash.
            digitalWrite(OUTPUT_PIN, LOW);
            delay(DOT_PULSE_DURATION * 2);
        }
        else if (isSpace(str[i]))
        {
            // Medium gap between words (7u total).
            // Set to 4 instead of 7 because 3 units
            // were already waited after the previous letter.
            digitalWrite(OUTPUT_PIN, LOW);
            delay(DOT_PULSE_DURATION * 4);
        }
    }
}
```

---

# Testing & Results

1. **Compilation and Deployment:** The code was compiled successfully and uploaded to the Arduino UNO.
2. **Visual Verification:** The onboard LED (`LED_BUILTIN`) successfully transmitted the **SOS** message (`... --- ...`).
3. **Debugging and Verification (`#ifdef DEBUG`):** To verify the correctness of the lookup table and bit decoding without relying solely on LED observation, a `#define DEBUG` preprocessor block was implemented. When enabled, it initializes `Serial.begin(9600)` and prints out each character along with its decoded dot/dash sequence read from Flash memory, ensuring accuracy across all 36 alphanumeric characters.

---

# Conclusion

This laboratory assignment successfully demonstrated the application of digital output control on the Arduino UNO. By implementing both the baseline requirement (transmitting **SOS**) and an advanced generalized Morse Code translation engine using Flash memory optimization (`PROGMEM`) and bit-packing, the project achieved robust performance, code reusability, and efficient resource utilization on the ATmega328P microcontroller.
