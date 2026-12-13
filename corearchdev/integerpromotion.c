
//Rank:5           4       3    2        1            0
//Type:long long > long > int > short > signed char > bool 
// unsigned counterpart have same rank

/*
Data type	Illustrative rank	Windows 32-bit	Windows 64-bit	Ubuntu 32-bit	Ubuntu 64-bit	ARM 32-bit
char	                   1	         8	          8	            8	             8	           8
short	                   2	         16	          16	        16	             16	           16
int	                       3	         32	          32	        32	             32	           32
long	                   4	         32	          32	        32	             64	           32
long long	               5	         64	          64	        64	             64	           64
*/

/*
Data type	Windows 32-bit	Windows 64-bit	Ubuntu 32-bit	Ubuntu 64-bit	ARM 32-bit
char	          8	           8	              8	              8	            8
short	          16	       16	              16	          16	        16
int	              32	       32	              32	          32	        32
long	          32	       32	              32	          64	        32
long long	      64	       64	              64	          64	        64
void *	          32	       64	              32	          64	        32
size_t	          32	       64	              32	          64	        32
intptr_t	      32	       64	              32	          64	        32
Data model	     ILP32	      LLP64	             ILP32	         LP64	       ILP32
*/

int main(void)
{
    //example: Same size but different rank on Windows
    int a = 10;  // rk3 
    long b = 20; // rk4
    // In Windows 64 bit
    // if the operands rk are lower that int rk3, if no
    // convert lower rk operand to higher rk
    // int --> long , 32 bit in windows 64 bit data model
    // long --> long, 32 bit in windows 64 bit data model
    // compiler evaluate as : (long)a + b

    // In Ubuntu 64 bit
    // int a = 10;  // rk3 
    // long b = 20; // rk4
    // convert lower rk operand to higher rk
    // int --> long, 64 bit in Ubuntu 64 bit data model
    // long --> long,64 bit in Ubuntu 64 bit data model
    // compiler evaluate as : (long)a + b
    
    // conversion rule is same in both windows and ubuntu but resulting arithmetic width is different

    long result = a + b;


    // example: integer promotion
    uint8_t aa = 200; // rk1, size 8 bit
    uint8_t bb = 100; // rk1, size 8 bit
    // if the operands rk are lower that int rk3, if yes
    // can int hold entire original range, if yes
    // integer promotion
    // uint8_t --> int , 32 bit in windows 32 bit data model
    // uint8_t --> int,  32 bit in windows 32 bit data model

    int resuklt = aa + bb; // rk3, size 32 bit


    // example:Adding short and unsigned short
    short aaa = -100; // rk2
    unsigned short bbb = 200; //rk2
    // if the operands rk are lower that int rk3, if yes
    // can int hold entire original range, if yes
    // integer promotion
    // short --> int , 32 bit in windows 32 bit data model
    // unsigned short --> int,  32 bit in windows 32 bit data model

    int rresuklt = aaa + bbb;

    // example: both operand have same type
    int aaaa = 10;
    int bbbb = 20;

    // no conversion required

    int restktt = aaaa + bbbb;

    // example: same signed , different rk

    int x = 10; // rk3
    long long y = 20; // rk5
    // lower rk converted into higher rk type
    // int --> long long, 64 bit in windows 64
    //  resukt is (long long)x + y
    long long rslt = x + y;

    // same for 2 unsgned
    unsigned int xx = 10; // rk 3
    unsigned long yy = 20; // rk 4
    // lower rk converted into higher rk type
    // unsigned int --> long, 32 bit in windows 64
    //  resukt is (unsigned long)xx + yy


    //example: different signedness, equal rk (same for windows, linux, ARM)
    int m = -5; // rk3 signed
    unsigned int l = 3; // rk3 unsigned
    if(m < l)
    {
        printf("TRUE");
    }else
    {
        printf("FALSE");
    }
    // When the unsigned type has equal or higher rank than the signed type, the signed operand is converted to the unsigned type
    // compiler treats as ((unsigned int)m < l)

    //example: Signed operand has higher rank and sufficient range

    long long s = -5; // rk5, 64 bit, signed
    unsigned int t = 3; // rk3, 32 bit, unsigned

    //The signed type has a higher rank and can represent every possible value of the unsigned type.
    //Therefore, the unsigned operand is converted to signed .long long
    // compiler treats as s < (long long)t

    printf("%d", s < t);

    //example: Signed operand has higher rank but insufficient range
    // windows 64
    long p = -5; // rk4, 32 bit (windows 64), signed
    unsigned int q = 3; // rk3, 32 bit, unsigned

    //signed long cannot represent the entire unsigned int range
    //The compiler selects the unsigned counterpart of the higher-ranked signed type, here its long.
    //signed long get promoted into unsigned long
    // (unsigned long)p < q 

    printf("%d", p < q);

    // ubuntu 64
    long pp = -5; // rk4, 64 bit (ubuntu 64), signed
    unsigned int qq = 3; // rk3, 32 bit, unsigned
    //THE DIFFERENCE:signed long can represent the entire unsigned int range
    // compiler promotes lower rk unsigned int into signed long
    // pp < (long)qq
    // IMPORTANT: The rank is identical on all these architectures. The difference is the representable range of .long

    printf("%d", pp < qq);

    // example: Same fixed-width type, different underlying rank
    // ubuntu 64
    uint64_t e = 100; // rk4
    unsigned long long f = 200; //rk5

    //common type will be unsigned long long

    // arm 32
    uint64_t e = 100; // rk5
    unsigned long long f = 200; //rk5
    // Both operands already have the same type.


    // practical use case
    uint16_t sensor_a = 50000;
    uint16_t sensor_b = 50000;

    uint32_t result_value = sensor_a * sensor_b;
    // You might expect that because all three variables are unsigned, the multiplication uses unsigned arithmetic.
    // actually, both are promoted to signed int, 32 bit
    // signed 32-bit multiplication, leads to signed overflow, undefined behaviour
    // uint32_t result_value cannot prevent overflow that is already occured during multiplication

    //correct implementation:
    uint32_t result_value = (uint32_t)sensor_a * (uint32_t)sensor_b;

    //Now both operands are unsigned 32-bit integers, so the multiplication uses unsigned 32-bit arithmetic.
    //The purpose of the cast is to establish the required arithmetic type before the operation.

    return 0;
}

/*
Fixed width	  Windows 64-bit	            Ubuntu 64-bit	          ARM 32-bit GCC
int8_t	       signed char	                    signed char	           signed char
int16_t	        short	                        short	               short
int32_t	        int	                            int	                   long or int
int64_t	        64-bit integer type	            long	               long long
uint32_t	    unsigned int	                unsigned int	       unsigned long or unsigned int
uint64_t	    64-bit unsigned integer type	unsigned long	       unsigned long long
*/
