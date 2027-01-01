#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a, g = 0;
    long long s, t;
    scanf("%d%lld%lld", &n, &s, &t);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a);
        g = gcd(g, a);
    }
    if (!g)
        printf("%lld\n", s);
    else
    {
        long long r = ((t - s) % g + g) % g;
        printf("%lld\n", r <= g - r ? t - r : t - r + g);
    }
}
