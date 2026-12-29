#include"adc.h"
#include<xc.h>
void init_adc()
{
    ADON = 1;   //enable ADC
    
    CHS3 = 0;
    CHS2 = 1;
    CHS1 = 0;
    CHS0 = 0;
    
    VCFG1 = 0;
    VCFG0 = 0;
    
    PCFG3 = 1;
    PCFG2 = 0;
    PCFG1 = 1;
    PCFG0 = 0;
    
    ADFM = 1;
    
    ADCS2 = 0;
    ADCS1 = 1;
    ADCS0 = 0;
    
    ACQT2 = 1;
    ACQT1 = 0;
    ACQT0 = 0;
    
}
unsigned short read_adc()
{
    //Initiate AD conversion
    GO = 1;
    
    //Wait till conversion complete
    while(GO);
    
    //fetch value from ADC reg
    return ((ADRESH & 0X03) << 8) | ADRESH;
}
