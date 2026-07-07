#include "Algoritmi.h"

namespace algoritmi
{
    int ciur(int n)
    {
        if (n < 2)
        {
            return 0;
        }

        bool prim[1000001];

        for (int i = 0; i <= n; i++)
        {
            prim[i] = true;
        }

        prim[0] = false;
        prim[1] = false;

        for (int i = 2; i * i <= n; i++)
        {
            if (prim[i])
            {
                for (int j = i * i; j <= n; j += i)
                {
                    prim[j] = false;
                }
            }
        }

        int cnt = 0;

        for (int i = 2; i <= n; i++)
        {
            if (prim[i])
            {
                cnt++;
            }
        }

        return cnt;
    }
}