#include<iostream>
using namespace std;
int calculatePower(int base, int exponent)
{
   
    if (exponent == 0)
    {
        return 1;
    }
    else 
    
    return base * calculatePower(base, exponent - 1);
}

int main()
{
    int base, exponent, result;

    cout << "Enter base: ";
    cin >> base;

    cout << "Enter exponent: ";
    cin >> exponent;

    if (exponent < 0)
    {
        cout << "Please enter a non-negative exponent.";
    }
    else
    {
        result = calculatePower(base, exponent);

        cout << base << " raised to the power "
            << exponent << " = " << result;
    }

    return 0;
}