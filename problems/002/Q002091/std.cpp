#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long k, long long d)
{
    long long x = 1 % d;
    while (k)
    {
        if (k & 1)
            x = x * a % d;
        a = a * a % d;
        k >>= 1;
    }
    return x;
}
int main()
{
    long long p, d, b;
    int q;
    cin >> p >> d >> b >> q;
    while (q--)
    {
        long long k;
        scanf("%lld", &k);
        long long r = p * power(b, k - 1, d) % d;
        printf("%lld\n", r * b / d);
    }
}
