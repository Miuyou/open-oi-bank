#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    int q;
    cin >> n >> m >> q;
    while (q--)
    {
        long long a, b;
        scanf("%lld%lld", &a, &b);
        a %= n;
        b %= m;
        long long x = n / gcd(n, a), y = m / gcd(m, b);
        long long t = x / gcd(x, y) * y;
        printf("%lld %lld\n", t, n * m / t);
    }
}
