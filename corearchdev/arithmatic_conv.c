#include <stdio.h>
#include <stdint.h>

int main(void)
{

    uint8_t a = 10;
    unsigned long b = 20;

    //Stage1: integer promotion
    // uint8_t --> int, 32 bit, signed
    // unsigned long --> unsigned long(same), 32 bit, unsigned

    //Stage2: usual arithmatic conversion
    // int --> unsigned long 

    //Stage3: Addition

    unsigned long result = a + b;

    //Arithmatic conversion Rules
    //Rule1: Both operands have the same type
    //No additional conversion is necessary.
    int x = 10;
    int y = 20;

    int result = x + y;

    //Rule2:Both operands have the same signedness
    //The lower-ranked type is converted to the higher-ranked type.
    int m = 10;
    long n = 20:

    //m+n; long

    unsigned int s = 10;
    unsigned int t = 20;

    //s+t; unsigned long

    //Rule3: Signed and unsigned operands, unsigned rank is greater than or equal to signed rank
    //Convert the signed operand to the unsigned type.

    int c = -10;
    unsigned int d = 20;

    //c+d; unsigned int 

    //Rule4: Signed type has higher rank and can represent the entire unsigned range
    //Convert the unsigned operand to the signed type

    long long e = -10;
    unsigned int f = 20;

    //e+f; //long long

    //Rule5: Signed type has higher rank but cannot represent the entire unsigned range
    //Convert both operands to the unsigned version of the higher-ranked signed type.

    long g = -10;
    unsigned int h = 20;

    //On Windows 64-bit, the common type is .unsigned long
    //On Ubuntu 64-bit, the common type is , because Rule 4 applies instead.long







    return 0;
}
