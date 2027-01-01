#include <bits/stdc++.h>
using namespace std;
long long cost(long long x)
{
    int d = 63 - __builtin_clzll(x);
    return 2 * x - 1 + (d + 1) * x + 2 * (x - (1LL << d));
}
int main()
{
    long long n;
    int q;
    scanf("%lld%d", &n, &q);
    while (q--)
    {
        long long t, x = n, done = 0, paper = 0;
        scanf("%lld", &t);
        while (t > 0)
        {
            if (t >= cost(x))
            {
                done += 2 * x - 1;
                break;
            }
            paper += x;
            --t;
            if (x == 1)
                break;
            long long y = x / 2, w = cost(y);
            if (t < w)
                x = y;
            else
            {
                t -= w;
                done += 2 * y - 1;
                x -= y;
            }
        }
        printf("%lld %lld\n", done, paper);
    }
}
