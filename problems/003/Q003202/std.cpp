#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long a, b, c, d, l;
    cin >> a >> b >> c >> d >> l >> n;
    while (n--)
    {
        long long x, y;
        scanf("%lld%lld", &x, &y);
        long long u = (x - a) * (x - a) + (y - b) * (y - b);
        long long v = (x - c) * (x - c) + (y - d) * (y - d);
        long long t = l * l - u - v;
        __int128 w = (__int128)t * t - (__int128)4 * u * v;
        if (t < 0 || w < 0)
            puts("OUT");
        else if (w == 0)
            puts("ON");
        else
            puts("IN");
    }
}
