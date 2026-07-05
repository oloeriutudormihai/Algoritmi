#include "Algoritmi.h"

namespace algoritmi
{
    int nrCif(long long n)
    {
        if (n == 0)
        {
            return 1;
        }

        int cnt = 0;

        while (n > 0)
        {
            cnt++;
            n /= 10;
        }

        return cnt;
    }
}