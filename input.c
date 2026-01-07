#include <stdio.h> 
#include <string.h>
/* dont print this blah
 */
//hi 
#if 0
int main()
{
    int numarr[]={1,2,3,4,5,6,7,8,9,0};
    int x=0xABF;
    int num=0.8;
    char a='z' ;
    int y=07;
    int z=0b010;
    float a=12.34l;
    for (int i=0;i<sizeof(arr)/sizeof(arr[0]);i++)
    {
	    printf("%d\n"  ,arr[i]);
    }
    return 0;
}
#endif
#if 0
int main() {
    int a = 012;       // octal (should be 10 in decimal)
    int b = 05;        // invalid octal
    float c = 12.34;   // valid float
    double d = 1.2e10; // scientific notation
    int e = 0x1A3F;    // hex constant
    float f = .5;      // float without leading digit
    float g = 5.;      // float without fractional part
}
#endif
#if 0
int main() {
    int a = 5, b = 10;
    int c = a+++b;   // tricky: a++ + b
    int d = a--->b;  // tricky: a-- > b
    if (a && b || !c) { }
    a <<= 2;
    b >>= 3;
    c ^= d;
    a %= b;
}
#endif
#if 0
int main() {
    char c = 'a';
    char d = '\n';         // escape sequence
    char e = 'ab';         // invalid char literal
    char *s = "hello";
    char *t = "multi
    line";                 // invalid string literal
}
#endif
#if 0
int main()
{
char a = 'x';     // ✅ valid
char b = '\n';    // ✅ valid escape sequence
char c = '\';    // ✅ valid escaped single quote
char d = '\\';    // ✅ valid escaped backslash
char e = 'c';    
char f = 'a';    
char i = '\z';    // ❌ invalid escape
}
#endif
#if 1
int num=%;
int bin=0b01010;
char *s1 = "hello";            // ✅ valid
char *s2 = "line1\nline2";     // ✅ valid escape inside
char *s3 = "unterminated";      // ❌ missing closing quote
char *s4 = "multi
line";                         // ❌ cannot split string across lines
char *s5 = "";    
#endif
