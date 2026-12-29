/*
 * File:   main.c
 * Author: Mujaheed Ahmed
 * Created on 25 November, 2026, 11:38 PM
 * Description : Car black box that shows time, gear event and speed, logs events to EEPROM,
 *               and lets the user view, clear and download logs over UART and set the time.
 */

#include "black_box.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "i2c_ds1307.h"
#include "adc.h"
#include "uart.h"

#include<xc.h>

State_t state;

void init_config()
{
    
    state = e_dashboard;
    init_clcd();
    init_matrix_keypad();
    init_adc();
    init_i2c();
	init_ds1307();
    init_uart();
}

void main(void) 
{
    init_config();
    
    while(1)
    {
        
        key = read_switches(STATE_CHANGE);
        if(MK_SW11 == key && backspace_flag)
        {
            backspace_flag = 0;
            state = e_main_menu;
            key = 0;
            CLEAR_DISP_SCREEN;
        }
        
        // Detect key press 
        switch (state)
        {
            case e_dashboard:
                // Display dashboard
                view_dashboard();
                break;
            
            case e_main_menu:
                // Display dashboard
                display_main_menu();
                break;
            
            case e_view_log:
                if(MK_SW12 == key)          //Backspace
                {
                    state = e_main_menu;
                }
                // Display dashboard
                view_log();
                break;
                 
            case e_download_log:
                if(MK_SW12 == key)              //Backspace
                {
                    state = e_main_menu;
                }
                download_log();
                break;
                
            case e_clear_log:
                if(MK_SW12 == key)              //Backspace
                {
                    state = e_main_menu;
                }
                clear_log();
                break;
                
            case e_set_time:
                if(MK_SW12 == key)              //Backspace
                {
                    state = e_main_menu;
                }
                set_time();
                break;
        }
    }
}
