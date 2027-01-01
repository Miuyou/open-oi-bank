#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        int c = p - 1 - a;
        long long x = 1;
        for (int i = min(b, c) + 1; i <= max(b, c); ++i)
            x = x * i % p;
        if (b < c)
            x = power(x, p - 2, p);
        if (a % 2 == 0)
            x = p - x;
        printf("%lld\n", x);
    }
}
