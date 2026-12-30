// A safe: four keys of the keypad, and the green light comes on if they are
// 1 2 3 4, the red one if not. The star starts over. What is typed goes to
// the serial port too.
//
// The keypad has no chip: a key held joins the wire of its row to the wire
// of its column. So the program pulls one row low at a time and looks at
// the four columns, which the pins' own pull-ups hold up: a column that is
// low is a key of that row. The rows that are not being looked at are let
// go, not pushed up: two keys of one column would join a row that is up to
// the one that is down.
//
//   9 8 7 6   rows of the keypad, from the top
//   5 4 3 2   its columns, from the left
//   12        green LED: it opened
//   11        red LED: wrong
//   1         what is typed, to the USB cable, at 9600 baud
//
// avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -o safe.elf safe.c
// avr-objcopy -O ihex safe.elf safe.hex

#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>
#include <util/delay.h>

#define GREEN (1 << PB4)
#define RED (1 << PB3)

static const char names[16] = "123A456B789C*0#D";
// The rows, from the top: pins 9 and 8 are on port B, 7 and 6 on port D.
static volatile unsigned char *const row_way[4] = {&DDRB, &DDRB, &DDRD, &DDRD};
static const unsigned char row_bit[4] = {1 << PB1, 1 << PB0, 1 << PD7, 1 << PD6};
// The columns, from the left: pins 5 to 2.
static const unsigned char column_bit[4] = {1 << PD5, 1 << PD4, 1 << PD3, 1 << PD2};

static volatile unsigned char ticked;

// Timer 0 went around: 1.024 ms have passed.
ISR(TIMER0_OVF_vect) { ticked = 1; }

static void say(char byte) {
    while (!(UCSR0A & 1 << UDRE0));
    UDR0 = byte;
}

// The key that is held, from 0, or 16 for none. Of two, the first.
static unsigned char scan(void) {
    unsigned char held = 16;
    for (unsigned char row = 0; row < 4; row++) {
        // Its port bit is 0: as an output, the pin is low.
        *row_way[row] |= row_bit[row];
        // A moment for the wire to come down.
        _delay_us(5);
        for (unsigned char column = 0; column < 4; column++) {
            if (!(PIND & column_bit[column]) && held == 16) held = row * 4 + column;
        }
        *row_way[row] &= ~row_bit[row];
    }
    return held;
}

int main(void) {
    DDRB = GREEN | RED;
    // The columns are held up by the pins themselves.
    PORTD = 1 << PD5 | 1 << PD4 | 1 << PD3 | 1 << PD2;
    // 9600 baud: 16 MHz / (16 × 104).
    UBRR0 = 103;
    UCSR0B = 1 << TXEN0;
    // Timer 0 counts to 256 every 1.024 ms and says so.
    TCCR0B = 1 << CS01 | 1 << CS00;
    TIMSK0 = 1 << TOIE0;
    sei();

    const char secret[4] = "1234";
    char typed[4];
    unsigned char count = 0, last = 16, same = 0;
    for (;;) {
        cli();
        while (!ticked) {
            sleep_enable();
            // Nothing interrupts between these two: it cannot miss the tick.
            sei();
            sleep_cpu();
            sleep_disable();
            cli();
        }
        ticked = 0;
        sei();

        // A key counts once it has read the same 20 times in a row: a
        // membrane bounces as it closes.
        unsigned char held = scan();
        if (held != last) {
            last = held;
            same = 0;
            continue;
        }
        if (same == 20 || ++same < 20 || held == 16) continue;

        char name = names[held];
        say(name);
        if (name == '*' || count == 4) {
            // Over again, with the lights off.
            count = 0;
            PORTB &= ~(GREEN | RED);
            if (name == '*') {
                say('\r');
                say('\n');
                continue;
            }
        }
        typed[count++] = name;
        if (count < 4) continue;
        unsigned char right = 1;
        for (unsigned char n = 0; n < 4; n++) {
            if (typed[n] != secret[n]) right = 0;
        }
        PORTB |= right ? GREEN : RED;
        say('\r');
        say('\n');
    }
}
