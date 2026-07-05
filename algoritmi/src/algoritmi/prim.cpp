#include "Algoritmi.h"

namespace algoritmi
{
    bool estePrim(int n)
    {
        if (n < 2)
        {
            return false;
        }

        if (n == 2)
        {
            return true;
        }

        if (n % 2 == 0)
        {
            return false;
        }

        for (int d = 3; d * d <= n; d += 2)
        {
            if (n % d == 0)
            {
                return false;
            }
        }

        return true;
    }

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
