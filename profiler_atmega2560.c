#include "my_types.c"
#include "avr_utils.c"
#include <avr/interrupt.h>
#include <avr/io.h>

volatile uint16 profiler_extended_timer = 0;
uint8 current_profiler_section = 0;

// Timer3 overflow
ISR(TIMER3_OVF_vect)
{
    profiler_extended_timer++;
}

// set up the timer for the profiler
void profiler_init(uint8 first_section_name)
{
    // Normal mode: WGM33:0 = 0000
    TCCR3A &= ~((1 << WGM31) | (1 << WGM30));
    TCCR3B &= ~((1 << WGM33) | (1 << WGM32));

    // No prescaler: CS32:0 = 001
    TCCR3B = (TCCR3B & ~((1 << CS32) | (1 << CS31) | (1 << CS30))) | (1 << CS30);

    // Disable output compare pins, we just want it to count CPU cycles
    TCCR3A &= ~((1 << COM3A1) | (1 << COM3A0) |
                (1 << COM3B1) | (1 << COM3B0) |
                (1 << COM3C1) | (1 << COM3C0));

    TCNT3  = 0;
    TIMSK3 |= (1 << TOIE3);

    // start the first section
    current_profiler_section = first_section_name;
    uint8 sreg = SREG;
    sei();
    profiler_extended_timer = 0;
    TCNT3 = 0;
    SREG = sreg;
}

// measures how previous code section took, if the provided argument was non-zero
__attribute__((always_inline))
inline void profiler_start_section(uint8 section_name)
{
    // save current time (read as atomically as reasonable so the overflow ISR can't tear it)
    uint8 sreg;
    uint32 total_time;
    uint16 extended_time;
    __asm__ volatile (
            "in %[sreg],__SREG__                              \n\t"
            "cli                                              \n\t"
            "lds %A[total_time],148                           \n\t"
            "lds %B[total_time],149                           \n\t"
            "lds %A[extended_time],profiler_extended_timer    \n\t"
            "lds %B[extended_time],profiler_extended_timer+1  \n\t"
            "sts 149,__zero_reg__                             \n\t"
            "sts 148,__zero_reg__                             \n\t"
            : [sreg]          "=r" (sreg),
              [total_time]    "=&r" (total_time),
              [extended_time] "=&r" (extended_time)
            : 
            : "memory"
            );
    total_time &= 0x0000FFFF;
    total_time |= (uint32) extended_time << 16;


    if (current_profiler_section != 0) // skip timing if it's section 0
    {
#ifdef PROFILER_UNIT_ms
        total_time /= F_CPU / 1000;
#endif
        // first print out the section number
        uint8 digit_str[7] = "S___ T";

        // 100's digit
        digit_str[1] = current_profiler_section;
        digit_str[1] /= 100;

        // 10's digit
        digit_str[2] = current_profiler_section - digit_str[1] * 100;
        digit_str[2] /= 10;

        // 1's digit
        digit_str[3] = current_profiler_section - digit_str[1] * 100 - digit_str[2] * 10;

        digit_str[1] += '0';
        digit_str[2] += '0';
        digit_str[3] += '0';
        debug_print((char*) digit_str);

        // print the time it took
#ifdef PROFILER_UNIT_ms
        char time_digits[14] = { 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 'm', 's', '\n', 0 };
#else
        char time_digits[12] = { 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, '\n', 0 };
#endif
        uint32 power = 1000000000;
        time_digits[0] = (total_time / power);
        uint32 base_10_mask = 0; // this value will be "shifted down" in base 10, and the highest digit will be saved
        power /= 10;
        for (int8 i = 1; i < 10; i++)
        {
            base_10_mask += time_digits[i-1] * power * 10;
            time_digits[i] = (total_time - base_10_mask) / power;
            power /= 10;
        }
        for (int8 i = 0; i < 10; i++)
        {
            time_digits[i] = time_digits[i] + '0';
        }
        debug_print(time_digits);

    }
    // start timing the new section
    current_profiler_section = section_name;
    // asm because it needs to work the same way no matter the optimization levels
    //SREG |= sreg & (1 << 7); // enable interrupts if they where enabled in the beginning
    __asm__ volatile (
            "sts profiler_extended_timer+1,__zero_reg__      \n\t"
            "sts profiler_extended_timer,__zero_reg__        \n\t"
            "sts 149,__zero_reg__                            \n\t"
            "sts 148,__zero_reg__                            \n\t"
            "out __SREG__,%[sreg]                            \n\t"
            "sei                                             \n\t"
            :                      /* outputs */
            : [sreg] "r" (sreg)    /* inputs */
            : "memory"             /* list of things that were used */
            );
}

