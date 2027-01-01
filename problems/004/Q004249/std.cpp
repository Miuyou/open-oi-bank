#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int d;
using Poly = vector<long long>;
Poly mul(const Poly &a, const Poly &b)
{
    Poly c(d);
    for (int i = 0; i < d; ++i)
        for (int j = 0; j < d; ++j)
        {
            int h = (i + j) % d;
            c[h] = (c[h] + a[i] * b[j]) % mod;
        }
    return c;
}
int main()
{
    int m, t;
    long long k;
    cin >> d >> m >> k >> t;
    Poly a(d), b(d);
    b[0] = 1;
    while (m--)
    {
        int x;
        scanf("%d", &x);
        ++a[x % d];
    }
    while (k)
    {
        if (k & 1)
            b = mul(b, a);
        a = mul(a, a);
        k >>= 1;
    }
    cout << b[t];
}
