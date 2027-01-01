#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, y, r;
    int n;
    cin >> x >> y >> r >> n;
    while (n--)
    {
        long long a, b, c, d;
        scanf("%lld%lld%lld%lld", &a, &b, &c, &d);
        long long u = c - a, v = d - b;
        long long w = u * (y - b) - v * (x - a);
        __int128 t = (__int128)r * r * (u * u + v * v) - (__int128)w * w;
        printf("%d\n", t > 0 ? 2 : t == 0 ? 1
                                          : 0);
    }
}
