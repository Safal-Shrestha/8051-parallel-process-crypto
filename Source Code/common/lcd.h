#include <reg51.h>
#include <intrins.h>
#include "lcd.h"
#include "keypad.h"
#include "enc_dec.h"

// Function prototypes
void delay_med(void);
void delay_long(void);
void system_init(void);
void show_data(void);
void process_data(void);
void lcd_goto(unsigned char row, unsigned char col);

// Global variables - minimized to save DATA space
xdata unsigned char data_array[8];      // Moved to XDATA
xdata unsigned char processed_array[8]; // Moved to XDATA
unsigned char data_count = 0;
bit enc_mode = 0;  // 0=encrypt, 1=decrypt

// Delay functions - removed delay_short as it's not used
void delay_med() {
    unsigned char i, j;
    for(i = 0; i < 100; i++) {
        for(j = 0; j < 20; j++) _nop_();
    }
}

void delay_long() {
    unsigned char i, j;
    for(i = 0; i < 200; i++) {
        for(j = 0; j < 50; j++) _nop_();
    }
}

// System initialization
void system_init() {
    unsigned char i;
    
    // Initialize peripherals
    keypad_init();
    initLCD();
    
    // Generate encryption keys
    generateKeys(key);  // Uses the key from enc_dec.h
    
    // Clear arrays
    for(i = 0; i < 8; i++) {
        data_array[i] = 0;
        processed_array[i] = 0;
    }
    
    // Reset state variables
    data_count = 0;
    enc_mode = 0;  // Start with encrypt mode
    
    // Display initial message
    clrscr();
    lcd_print("Ready - Enter:");
    delay_med();
}

// Display current data array
void show_data() {
    unsigned char i;
    lcd_goto(1, 0);  // Second line, first position
    lcd_print("        ");  // Clear line
    lcd_goto(1, 0);  // Return to start of second line
    
    for(i = 0; i < data_count && i < 8; i++) {
        disp(data_array[i]);
    }
}

// Process data (encrypt/decrypt)
void process_data() {
    unsigned char i;
    
    if(data_count == 0) return;
    
    // Display processing message
    clrscr();
    if(enc_mode == 0) {
        lcd_print("Encrypting...");
    } else {
        lcd_print("Decrypting...");
    }
    delay_long();
    
    // Process each character in-place to save memory
    for(i = 0; i < data_count; i++) {
        if(enc_mode == 0) {
            // Encrypt mode
            data_array[i] = encrypt(data_array[i]);
        } else {
            // Decrypt mode
            data_array[i] = decrypt(data_array[i]);
        }
    }
    
    // Display results
    clrscr();
    if(enc_mode == 0) {
        lcd_print("Encrypted:");
    } else {
        lcd_print("Decrypted:");
    }
    
    lcd_goto(1, 0);  // Second line
    for(i = 0; i < data_count; i++) {
        if(enc_mode == 0) {
            // For encrypted data, show hex values or special chars
            if(data_array[i] >= 32 && data_array[i] <= 126) {
                disp(data_array[i]);
            } else {
                disp('#');  // Show # for non-printable encrypted chars
            }
        } else {
            // For decrypted data, should be readable
            if(data_array[i] >= 32 && data_array[i] <= 126) {
                disp(data_array[i]);
            } else {
                disp('?');  // Show ? for corrupted decrypted chars
            }
        }
    }
    
    // Toggle mode for next operation
    enc_mode = !enc_mode;
    
    delay_long();
    delay_long();
    delay_long();  // Show result for a while
    
    // Return to input mode
    clrscr();
    lcd_print("Ready - Enter:");
    show_data();
}

// LCD goto function implementation
void lcd_goto(unsigned char row, unsigned char col) {
    if(row == 0) {
        cmd(0x80 + col);
    } else {
        cmd(0xC0 + col);
    }
}

// Main function
void main() {
    unsigned char key_pressed;
    
    system_init();
    
    while(1) {
        key_pressed = keypad_scan();
        
        if(key_pressed == 0 || key_pressed == 0xFF) {
            continue;  // No key pressed
        }
        
        // Handle different key presses
        if(((key_pressed >= '0' && key_pressed <= '9') || 
            (key_pressed >= 'A' && key_pressed <= 'D')) && data_count < 8) {
            // Data entry
            data_array[data_count++] = key_pressed;
            lcd_goto(0, 0);
            lcd_print("Ready - Enter:");
            show_data();
        }
        else if(key_pressed == '=') {
            // Process data (encrypt or decrypt)
            if(data_count > 0) {
                process_data();
            } else {
                clrscr();
                lcd_print("No data!");
                delay_long();
                delay_long();
                clrscr();
                lcd_print("Ready - Enter:");
            }
        }
        else if(key_pressed == '*') {
            // Show current mode
            clrscr();
            lcd_print("Next Mode:");
            lcd_goto(1, 0);
            if(enc_mode == 0) {
                lcd_print("Encrypt");
            } else {
                lcd_print("Decrypt");
            }
            delay_long();
            delay_long();
            clrscr();
            lcd_print("Ready - Enter:");
            show_data();
        }
        else if(key_pressed == 'A') {
            // Clear all data and reset to encrypt mode
            data_count = 0;
            enc_mode = 0;  // Reset to encrypt mode
            clrscr();
            lcd_print("Cleared!");
            delay_long();
            clrscr();
            lcd_print("Ready - Enter:");
        }
        else if(key_pressed == 'B') {
            // Show current data
            if(data_count > 0) {
                clrscr();
                lcd_print("Current Data:");
                show_data();
                delay_long();
                delay_long();
                clrscr();
                lcd_print("Ready - Enter:");
                show_data();
            } else {
                clrscr();
                lcd_print("No data!");
                delay_long();
                clrscr();
                lcd_print("Ready - Enter:");
            }
        }
        else if(key_pressed == 'C') {
            // Delete last character
            if(data_count > 0) {
                data_count--;
                lcd_goto(0, 0);
                lcd_print("Ready - Enter:");
                lcd_goto(1, 0);
                lcd_print("        ");  // Clear second line
                show_data();
            }
        }
        else if(key_pressed == 'D') {
            // Show help
            clrscr();
            lcd_print("=:Crypt *:Mode");
            lcd_goto(1, 0);
            lcd_print("A:Clr C:Del");
            delay_long();
            delay_long();
            delay_long();
            clrscr();
            lcd_print("Ready - Enter:");
            show_data();
        }
        
        delay_med();  // Debounce delay
    }
}