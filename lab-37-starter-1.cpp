//COMSC-210 | Lab 37 | Eric-Giulio Hedes
#include <iostream>
using namespace std;

//Function prototypes
int sum_ascii(string val);

//Start of main()
int main()
{
    char a = 'A';
    cout << a << endl;
    cout << (int) a << endl;
    int b = 66;
    cout << b << endl;
    cout << (char) b << endl;
    
    sum_ascii("536B9DFC93AF");
    return 0;
}

int sum_ascii(string val)
{
    int sum = 0;
    for (char i : val)
        sum += i;
    cout << sum << endl;
    return sum;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
