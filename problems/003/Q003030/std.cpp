#include <bits/stdc++.h>
using namespace std;
int main()
{
    int p, m, q;
    scanf("%d%d%d", &p, &m, &q);
    long long v = 1LL * p * (p + 1) / 2 % m;
    while (q--)
    {
        long long n;
        scanf("%lld", &n);
        long long f = 1 % m, g = 1 % m;
        while (n)
        {
            long long d = n % p;
            n /= p;
            long long t = d * (d + 1) / 2 % m;
            f = (g * t + f * (d + 1)) % m;
            g = g * v % m;
        }
        printf("%lld\n", f);
    }
}
