#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "includes/seven_segment.h"
#include <hardware/timer.h>
#include "hardware/pwm.h"
#include "includes/potentiometer.h"


#define BUTTON_PIN          16  // Pin 21 (GPIO 16)
#define BUTTON_PIN_R        22  // Pin 19
#define BUZZER_PIN          17  // Pin 22 (GPIO 17)
#define R 13                  // RED
#define G 12                  // GREEN
#define B 11                  // BLUE

#define BRIGHTNESS 50
#define LOOP_SLEEP 10
#define MAX_COLOUR_VALUE 255
#define MAX_PWM_LEVEL 65535


// Global variables
char str[5] = "";               // Stores the Morse code sequence
char message[5] = "";           // Stores the letters 
int i = 0;                      // Index for str
int j = 0;                      // Index for message 
uint64_t press_start_time = 0;
uint64_t press_end_time = 0;
uint64_t last_press_end_time = 0;
uint64_t signal_gap = 0;
bool button_was_pressed = false;
char signal = '/';
char letter = '\0';
int timer = 4;
uint64_t last_letter_time = 0;  // Tracks when the last letter was processed
bool timer_stopped = false;




void buzzer_init();
void buzzer_enable();
void buzzer_disable();
void play_sound(int duration_ms);
void error_sound();
void letter1();
void display_and_reset();
void decoder();
void checkButton(uint64_t time_taken);
uint64_t TimeTakenRec();
void buff();






void setup_rgb()
{
   
    gpio_set_function(R, GPIO_FUNC_PWM);
    gpio_set_function(G, GPIO_FUNC_PWM);
    gpio_set_function(B, GPIO_FUNC_PWM);

   
    uint slice_num = pwm_gpio_to_slice_num(R);
    
    
    pwm_config config = pwm_get_default_config();
    
    pwm_init(slice_num, &config, true);

    slice_num = pwm_gpio_to_slice_num(G);
    pwm_init(slice_num, &config, true);

    slice_num = pwm_gpio_to_slice_num(B);
    pwm_init(slice_num, &config, true);
}
void show_rgb(int r, int g, int b)
{
    pwm_set_gpio_level(R, ~(MAX_PWM_LEVEL * r / MAX_COLOUR_VALUE * BRIGHTNESS / 100));
    pwm_set_gpio_level(G, ~(MAX_PWM_LEVEL * g / MAX_COLOUR_VALUE * BRIGHTNESS / 100));
    pwm_set_gpio_level(B, ~(MAX_PWM_LEVEL * b / MAX_COLOUR_VALUE * BRIGHTNESS / 100));
}



void buzzer_init() {
    gpio_init(BUZZER_PIN);
    gpio_set_dir(BUZZER_PIN, GPIO_OUT);
    buzzer_disable();
}

void buzzer_enable() {
    gpio_put(BUZZER_PIN, 1);
}

void buzzer_disable() {
    gpio_put(BUZZER_PIN, 0);
}

void play_sound(int duration_ms) {
    buzzer_enable();
    sleep_ms(duration_ms / 2);  
    buzzer_disable();   
}


void error_sound() {
    for (int i = 0; i < 3; i++) {
        play_sound(100);
        sleep_ms(100);
        show_rgb(255,0,0);
        sleep_ms(500);
        show_rgb(0,0,0);
    }
}
void play_tune() {
    
    play_sound(1000);  
    sleep_ms(100);
    play_sound(300);  
    sleep_ms(100);
    play_sound(400);
    sleep_ms(1000);   
    play_sound(1000);
    sleep_ms(10);
    play_sound(2000); 
}


void letter1() {
    if (strcmp(str, ".-") == 0) {
        letter = 'A';
        seven_segment_show(10);
        sleep_ms(500);
        seven_segment_off();
        printf("A\n");
    
    } else if (strcmp(str, "-...") == 0) {
        letter = 'B';
        seven_segment_show(11);
        sleep_ms(500);
        seven_segment_off();
        printf("B\n");
        
    } else if (strcmp(str, "-.-.") == 0) {
        letter = 'C';
        seven_segment_show(12);
        sleep_ms(500);
        seven_segment_off();
        printf("C\n");
        
    } else if (strcmp(str, "-..") == 0) {
        letter = 'D';
        seven_segment_show(13);
        sleep_ms(500);
        seven_segment_off();
        printf("D\n");
       
    } else if (strcmp(str, ".") == 0) {
        letter = 'E';
        seven_segment_show(14);
        sleep_ms(500);
        seven_segment_off();
        printf("E\n");
        
    } else if (strcmp(str, "..-.") == 0) {
        letter = 'F';
        seven_segment_show(15);
        sleep_ms(500);
        seven_segment_off();
        printf("F\n");
     
    } else if (strcmp(str, "--.") == 0) {
        letter = 'G';
        seven_segment_show(16);
        sleep_ms(500);
        seven_segment_off();
        printf("G\n");
        
    } else if (strcmp(str, "....") == 0) {
        letter = 'H';
        seven_segment_show(17);
        sleep_ms(500);
        seven_segment_off();
        printf("H\n");
        
    } else if (strcmp(str, "..") == 0) {
        letter = 'I';
        seven_segment_show(18);
        sleep_ms(500);
        seven_segment_off();
        printf("I\n");
    
    } else if (strcmp(str, ".---") == 0) {
        letter = 'J';
        seven_segment_show(19);
        sleep_ms(500);
        seven_segment_off();
        printf("J\n");
      
    } else if (strcmp(str, "-.-") == 0) {
        letter = 'K';
        seven_segment_show(20);
        sleep_ms(500);
        seven_segment_off();
        printf("K\n");
        
    } else if (strcmp(str, ".-..") == 0) {
        letter = 'L';
        seven_segment_show(21);
        sleep_ms(500);
        seven_segment_off();
        printf("L\n");
        
    } else if (strcmp(str, "--") == 0) {
        letter = 'M';
        seven_segment_show(22);
        sleep_ms(500);
        seven_segment_off();
        printf("M\n");
       
    } else if (strcmp(str, "-.") == 0) {
        letter = 'N';
        seven_segment_show(23);
        sleep_ms(500);
        seven_segment_off();
        printf("N\n");
       
    } else if (strcmp(str, "---") == 0) {
        letter = 'O';
        seven_segment_show(24);
        sleep_ms(500);
        seven_segment_off();
        printf("O\n");
        
    } else if (strcmp(str, ".--.") == 0) {
        letter = 'P';
        seven_segment_show(25);
        sleep_ms(500);
        seven_segment_off();
        printf("P\n");
        
    } else if (strcmp(str, "--.-") == 0) {
        letter = 'Q';
        seven_segment_show(26);
        sleep_ms(500);
        seven_segment_off();
        printf("Q\n");
        
    } else if (strcmp(str, ".-.") == 0) {
        letter = 'R';
        seven_segment_show(27);
        sleep_ms(500);
        seven_segment_off();
        printf("R\n");
    } else if (strcmp(str, "...") == 0) {
        letter = 'S';
        seven_segment_show(28);
        sleep_ms(500);
        seven_segment_off();
        printf("S\n");
        
    } else if (strcmp(str, "-") == 0) {
        letter = 'T';
        seven_segment_show(29);
        sleep_ms(500);
        seven_segment_off();
        printf("T\n");
        
    } else if (strcmp(str, "..-") == 0) {
        letter = 'U';
        seven_segment_show(30);
        sleep_ms(500);
        seven_segment_off();
        printf("U\n");
      
    } else if (strcmp(str, "...-") == 0) {
        letter = 'V';
        seven_segment_show(31);
        sleep_ms(500);
        seven_segment_off();
        printf("V\n");
      
    } else if (strcmp(str, ".--") == 0) {
        letter = 'W';
        seven_segment_show(32);
        sleep_ms(500);
        seven_segment_off();
        printf("W\n");
       
    } else if (strcmp(str, "-..-") == 0) {
        letter = 'X';
        seven_segment_show(33);
        sleep_ms(500);
        seven_segment_off();
        printf("X\n");
    } else if (strcmp(str, "-.--") == 0) {
        letter = 'Y';
        seven_segment_show(34);
        sleep_ms(500);
        seven_segment_off();
        printf("Y\n");
     
    } else if (strcmp(str, "--..") == 0) {
        letter = 'Z';
        seven_segment_show(35);
        sleep_ms(500);
        seven_segment_off();
        printf("Z\n");
        
    } else {
        printf("Invalid Morse Code: %s\n", str);
        seven_segment_show(8);  
        error_sound();
        show_rgb(255,0,0);
        sleep_ms(500);
        show_rgb(0,0,0);
        letter = '\0';

    }

    
    str[0] = '\0';
    i = 0;
}


void clear_message() {
    memset(message, 0, sizeof(message)); 
    j = 0;  
    printf("Message has been cleared.\n");
}


// Display the decoded letter and reset state
void display_and_reset() {
    letter1();  

    if (letter != '\0') {  
        printf("Decoded letter: %c\n", letter);
        show_rgb(0, 255, 0);  
        sleep_ms(500);
        show_rgb(0, 0, 0);

        if (j < sizeof(message) - 1) { 
            message[j++] = letter;
            message[j] = '\0';  
            
            // Check if 4 letters have been decoded
            if (j == 4) {
                printf("4 letters decoded! Playing tune.\n");
                play_tune();  
                timer_stopped = true;

                j=0;

                printf("Press left button if you'd like to continue, right button to terminate: ");
                sleep_ms(3000);
                buff();
    

            }
        } else {
            printf("Message buffer full. Clearing.\n");
            clear_message();
        }

        printf("Current message is: %s\n", message);
    } else {
        printf("No valid letter to append.\n");
    }

    memset(str, 0, sizeof(str));  // Clear the Morse buffer
    i = 0;  // Reset Morse index
}



// Decoder to process the Morse code string
void decoder() {
    if (i > 0) {  // Process if Morse code sequence exists
        display_and_reset();
        last_letter_time = time_us_64();  // Update the timer after processing
    }
}




// Check button press duration to determine if it's a dot or dash
void checkButton(uint64_t time_taken) {
    if (time_taken <= 250) {
        signal = '.';
    } else if (time_taken > 250 && time_taken <= 700) {
        signal = '-';
    } else {
        printf("Invalid signal duration: %llu ms\n", time_taken);
        error_sound();
        return;
    }
    if (signal_gap > 400){
        decoder();
    } else{
            if (i < 4 ) {  // Ensure we don't exceed the string buffer
            str[i++] = signal;
            str[i] = '\0';  // Null-terminate the string
            printf("Current Morse code: %s\n", str);
            play_sound(signal == '.' ? 200 : 500);
    }   else {
            printf("Buffer full, processing...............\n");
            display_and_reset();  // Process and reset if the buffer is full
    }

    
    
}
}

// Handle button press timing
uint64_t TimeTakenRec() {
    static uint64_t last_debounce_time = 0; // Store the last debounce timestamp
    const uint64_t debounce_delay = 50;    // 50 ms debounce delay
    uint64_t now = time_us_64();  // Get the current time

    if (timer_stopped) {
        return 0;  // Return immediately if the timer is stopped
    }
    // Check if the timer has expired for entering the next letter
    if (last_letter_time > 0 && (now - last_letter_time) / 1000 > timer * 1000) {
        printf("Time limit exceeded. Error!\n");
        error_sound();
        clear_message();  // Clear the message buffer on timeout
        last_letter_time = 0;  // Reset the timer
    }

    // Check if the button is pressed
    if (gpio_get(BUTTON_PIN) == 1 && !button_was_pressed) {
        // Apply debounce logic
        if (now - last_debounce_time > debounce_delay) {
            press_start_time = now;  // Record press start time
            button_was_pressed = true;
        }

        last_debounce_time = now;  // Update debounce time
    }
    // Check if the button is released
    else if (gpio_get(BUTTON_PIN) == 0 && button_was_pressed) {
        press_end_time = now;  // Record press end time

        uint64_t press_duration = (press_end_time - press_start_time) / 1000; // ms
        printf("Button pressed for %llu ms\n", press_duration);

        if (last_press_end_time > 0) {
            signal_gap = (press_start_time - last_press_end_time) / 1000; // ms
            printf("Signal gap: %llu ms\n", signal_gap);

            // Decode immediately after sufficient gap
            if (signal_gap > 400 && i > 0) {
                decoder();
            }
        }

        // Process the button press duration to determine the signal
        checkButton(press_duration);
        last_press_end_time = press_end_time;
        last_letter_time = now;  // Update last letter time
        button_was_pressed = false;
    }
}




// Handle program termination button
void buff() {
    if (gpio_get(BUTTON_PIN_R)) {
        printf("Program terminated.\n");
        show_rgb(255,0,0);
        sleep_ms(500);
        show_rgb(0,0,0);
        exit(0);

    // Reset the program when left button is pressed
    if (gpio_get(BUTTON_PIN)) {
        printf("Resetting the program...\n");
        clear_message();  
        j = 0;
       
    }
        

    }
}

// Main function
int main() {
    timer_hw->dbgpause = 0;
    stdio_init_all();
    buzzer_init();
    seven_segment_init();
    seven_segment_off();
    setup_rgb();
    show_rgb(0,0,0);
    potentiometer_init();

    


    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_down(BUTTON_PIN);

    gpio_init(BUTTON_PIN_R);
    gpio_set_dir(BUTTON_PIN_R, GPIO_IN);
    gpio_pull_down(BUTTON_PIN_R);

    printf("Welcome Message \n");
    seven_segment_show(8);
    sleep_ms(2000);
    seven_segment_off();
    printf("Pick a time limit 1-9\n");
    sleep_ms(5000);




    int timelimit = potentiometer_read(9);  
    if (timelimit  > 0) {  
        timer = timelimit;  
    } else {
        timer = 4;  
    }
     printf("The time limit is %d\n", timer);

    while (true) {
        TimeTakenRec();
        
    }
}

