#include "black_box.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "i2c_ds1307.h"
#include "adc.h"
#include "uart.h"
#include<xc.h>
#define _XTAL_FREQ 20000000
unsigned int key = 0, backspace_flag = 1, display_clear = 1;
unsigned char title[17] = "Time     EV SP";
unsigned char event[8][3] = {"ON", "GR", "GN", "G1", "G2", "G3", "G4", " C"};
unsigned char speed = 0, delay = 0, data,star = 0,index = 0;
int gear = 0, event_count = 0;
char menu[4][17] = {" View log      ", " Clear log     ", " Download log  ", " Set time      "};
#define MAX_EVENT 10
#define EVENT_LOG_START_ADD 0x10
#define EVENT_ENTRY_SIZE 12
void view_dashboard(void)
{
    clcd_putch(' ',LINE2(8));
    get_time();
    clcd_print(title, LINE1(0));
    clcd_print(time, LINE2(0));
    if (delay++ == 20) {
        unsigned short res = read_adc();
        speed = (float) res / 10.34;
        delay = 0;
    }
    clcd_putch((speed / 10) + 48, LINE2(12));
    clcd_putch((speed % 10) + 48, LINE2(13));
    clcd_print(event[gear], LINE2(9));
    if (MK_SW3 == key)
    {
        clcd_print("  ", LINE2(9));
        gear = 7;
        event_store();
    } else if (MK_SW1 == key)
    {
        if (gear == 7) {
            gear = 2;
        } else if (gear < 6)
            gear++;
        event_store();
    } else if (MK_SW2 == key)
    {
        if (gear == 7) {
            gear = 2;
        }
        else if (gear > 1)
        {
            gear--;
        }
        event_store();
    }
}
void event_store(void) {
    unsigned char i, data;
    if (event_count < MAX_EVENT) {
        unsigned char addr = EVENT_LOG_START_ADD + (event_count * EVENT_ENTRY_SIZE);
        for (i = 0; i < 8; i++) {
            write_external_eeprom(addr++, time[i]);
        }
        write_external_eeprom(addr++, event[gear][0]);
        write_external_eeprom(addr++, event[gear][1]);
        write_external_eeprom(addr++,(speed / 10) + 48);
        write_external_eeprom(addr++,(speed % 10) + 48);
        event_count++;
    } else {
        for (i = 1; i < event_count; i++) {
            unsigned char read_addr = EVENT_LOG_START_ADD + (i * EVENT_ENTRY_SIZE);
            unsigned char write_addr = EVENT_LOG_START_ADD + ((i - 1) * EVENT_ENTRY_SIZE);
            for (unsigned char j = 0; j < EVENT_ENTRY_SIZE; j++) {
                data = read_external_eeprom(read_addr + j);
                write_external_eeprom(write_addr + j, data);
            }
        }
        unsigned char addr = EVENT_LOG_START_ADD + ((event_count - 1) * EVENT_ENTRY_SIZE);
        for (i = 0; i < 8; i++) {
            write_external_eeprom(addr++, time[i]);
        }
        write_external_eeprom(addr++, event[gear][0]);
        write_external_eeprom(addr++, event[gear][1]);
        write_external_eeprom(addr++,(speed / 10) + 48);
        write_external_eeprom(addr++,(speed % 10) + 48);
    }
}
void display_main_menu(void) {
    if (MK_SW11 == key)
    {
        if(index == 0 && star == 0)
            state = e_view_log;
        else if((index == 1 && star == 0) || (index == 0 && star))
            state = e_clear_log;
        else if((index == 1 && star) || (index == 2 && star == 0))
            state = e_download_log;
        else if(index == 2 && star)
            state = e_set_time;
            CLEAR_DISP_SCREEN;
    }
    else if(MK_SW12 == key)
    {
        state = e_dashboard;
        backspace_flag = 1;
        CLEAR_DISP_SCREEN;
    }
    if (MK_SW1 == key)
    {
        if (star)
            star = 0;
        else if (index > 0)
            index--;
    } else if (MK_SW2 == key)
    {
        if (star == 0)
            star = 1;
        else if(index < 2)
                index++;
    }
    clcd_print(menu[index], LINE1(1));
    clcd_print(menu[index + 1], LINE2(1));
    if (star) {
        clcd_putch(' ', LINE1(0));
        clcd_putch(0x7E, LINE2(0));
    } else {
        clcd_putch(' ', LINE2(0));
        clcd_putch(0x7E, LINE1(0));
    }
}
void view_log(void)
{
    static int clear_flag = 1;
    static unsigned char log_index = 0;
    unsigned char addr, i;
    char log_data[17];
    if (event_count == 0)
    {
        clcd_print("                ",LINE2(1));
        clcd_print("No Logs Found", LINE1(0));
        return;
    }
    if (log_index >= event_count) log_index = 0;
    if (clear_flag == 1){
        CLEAR_DISP_SCREEN;
        clear_flag = 0;
    }
    if (key == MK_SW1)
    {
        if(log_index > 0){
            log_index--;
            CLEAR_DISP_SCREEN;
        }
    }
    else if (key == MK_SW2){
        if(log_index < (event_count - 1)){
            log_index++;
            CLEAR_DISP_SCREEN;
        }
    }
    else if (key == MK_SW12){
        state = e_main_menu;
        CLEAR_DISP_SCREEN;
        return;
    }
    clcd_print("I TIME     EV SP",LINE1(0));
    addr = EVENT_LOG_START_ADD + (log_index * EVENT_ENTRY_SIZE);
    for (i = 0; i < 8; i++){
        log_data[i] = read_external_eeprom(addr++);
    }
    log_data[8] = ' ';
    log_data[9] = read_external_eeprom(addr++);
    log_data[10] = read_external_eeprom(addr++);
    log_data[11] = ' ';
    log_data[12] = read_external_eeprom(addr++);
    log_data[13] = read_external_eeprom(addr++);
    log_data[14] = '\0';
    if(log_index + 1 < 10)
    clcd_putch((log_index + 1) + '0', LINE2(0));
    else
    {
      clcd_putch(1 + '0', LINE2(0));
      clcd_putch(0 + '0', LINE2(1));
    }
    clcd_print(log_data, LINE2(2));
    clcd_putch(log_data[9], LINE2(11));
    clcd_putch(log_data[10], LINE2(12));
    clcd_putch(log_data[12], LINE2(14));
    clcd_putch(log_data[13], LINE2(15));
}
void set_time(void)
{
    clcd_print("SET TIME", LINE1(0));
    static int hour,minute,second,set = 1;
    static int field = 0;
    static int delay = 0;
    if(set)
    {
        hour = (time[0] - '0');
        hour = (hour * 10 ) + (time[1] - '0');
        minute = (time[3] - '0');
        minute = (minute * 10 ) + (time[4] - '0');
        second = (time[6] - '0');
        second = (second * 10 ) + (time[7] - '0');
        set = 0;
        CLEAR_DISP_SCREEN;
    }
    clcd_putch((hour/10) + 48, LINE2(0));
    clcd_putch((hour%10) + 48, LINE2(1));
    clcd_putch(':', LINE2(2));
    clcd_putch((minute/10) + 48, LINE2(3));
    clcd_putch((minute%10) + 48, LINE2(4));
    clcd_putch(':', LINE2(5));
    clcd_putch((second/10) + 48, LINE2(6));
    clcd_putch((second%10) + 48, LINE2(7));
    if(key == MK_SW2)
    {
        field = (field + 1) % 3;
    }
    if(key == MK_SW1)
    {
        if(field == 0)
        {
            if(hour < 23)
            hour++;
            else
                hour = 0;
        }
        else if(field == 1)
        {
            if(minute < 59)
            minute++;
            else
                minute = 0;
        }
        else if(field == 2)
        {
            if(second < 59)
            second++;
            else
            second = 0;
        }
    }
    if (field == 0)
    {
        time[0] = hour/10 + '0';
        time[1] = hour%10 + '0';
        if (delay > 500 && delay < 1000)
        {
            clcd_print(time, LINE2(0));
            if (delay == 999)
                delay = 0;
            delay++;
        } else {
            unsigned char backup1 = time[0];
            unsigned char backup2 = time[1];
            time[0] = ' ';
            time[1] = ' ';
            clcd_print(time, LINE2(0));
            time[0] = backup1;
            time[1] = backup2;
            delay++;
        }
    } else if (field == 1)
    {
        time[3] = minute/10 + '0';
        time[4] = minute%10 + '0';
        if (delay > 500 && delay < 1000)
        {
            clcd_print(time, LINE2(0));
            if (delay == 999)
                delay = 0;
            delay++;
        } else {
            unsigned char backup1 = time[3];
            unsigned char backup2 = time[4];
            time[3] = ' ';
            time[4] = ' ';
            clcd_print(time, LINE2(0));
            time[3] = backup1;
            time[4] = backup2;
            delay++;
        }
    } else if (field == 2)
    {
        time[6] = second/10 + '0';
        time[7] = second%10 + '0';
        if (delay > 500 && delay < 1000)
        {
            clcd_print(time, LINE2(0));
            if (delay == 999)
                delay = 0;
            delay++;
        } else {
            unsigned char backup1 = time[6];
            unsigned char backup2 = time[7];
            time[6] = ' ';
            time[7] = ' ';
            clcd_print(time, LINE2(0));
            time[6] = backup1;
            time[7] = backup2;
            delay++;
        }
    }
    if(key == MK_SW11){
        write_ds1307(HOUR_ADDR, ((hour/10) << 4) | (hour%10));
        write_ds1307(MIN_ADDR, ((minute/10) << 4) | (minute%10));
        write_ds1307(SEC_ADDR, ((second/10) << 4) | (second%10));
        CLEAR_DISP_SCREEN;
        state = e_dashboard;
        set = 1;
    }
    if(key == MK_SW12){
        CLEAR_DISP_SCREEN;
        state = e_dashboard;
        set = 1;
    }
}
void download_log(void)
{
    unsigned char addr, i;
    char log_data[17];
    CLEAR_DISP_SCREEN;
    clcd_print("Downloading...", LINE1(1));
     if (event_count == 0)
    {
        uart_puts("\n\rNO Logs Found\n\r");
    }
    else
    {
        uart_puts("\n\rIndex    Time       Event   Speed");
        unsigned int log_index = 0;
        for (int i = 0; i < event_count; i++)
        {
            unsigned char addr;
            char log_data[17];
            addr = EVENT_LOG_START_ADD + (log_index * EVENT_ENTRY_SIZE);
            for (int j = 0; j < 8; j++) {
                log_data[j] = read_external_eeprom(addr++);
            }
            log_data[9] = read_external_eeprom(addr++);
            log_data[10] = read_external_eeprom(addr++);
            log_data[12] = read_external_eeprom(addr++);
            log_data[13] = read_external_eeprom(addr++);
            uart_putch('\n');
            uart_putch('\r');
            if ((log_index + 1) < 10)
            {
                uart_putch((log_index + 1) + '0');
                uart_puts("        ");
            } else
            {
                uart_putch(((log_index + 1) / 10) + '0');
                uart_putch(((log_index + 1) % 10) + '0');
                uart_puts("       ");
            }
            for (int j = 0; j < 8; j++)
            {
                uart_putch(log_data[j]);
            }
            uart_puts("   ");
            uart_putch(log_data[9]);
            uart_putch(log_data[10]);
            uart_puts("      ");
            uart_putch(log_data[12]);
            uart_putch(log_data[13]);
            log_index++;
        }
    }
    __delay_ms(2500);
    CLEAR_DISP_SCREEN;
    state = e_main_menu;
}
void clear_log(void)
{
    event_count = 0;
    CLEAR_DISP_SCREEN;
    clcd_print("Clearing....", LINE1(2));
    for(unsigned int i = 0; i < 65000; i++);
    __delay_ms(2500);
    CLEAR_DISP_SCREEN;
    state = e_main_menu;
}