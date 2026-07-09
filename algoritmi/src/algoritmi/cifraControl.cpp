#include "Algoritmi.h"

namespace algoritmi
{
    int cifraControl(long long n)
    {
        while (n >= 10)
        {
            int suma = 0;

            while (n > 0)
            {
                suma += n % 10;
                n /= 10;
            }

            n = suma;
        }

        return n;
    }
}
