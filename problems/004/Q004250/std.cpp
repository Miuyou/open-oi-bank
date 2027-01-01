#include <bits/stdc++.h>
using namespace std;
using Poly = vector<long long>;
long long mod;
Poly mul(const Poly &a, const Poly &b)
{
    Poly c(a.size() + b.size() - 1);
    for (int i = 0; i < (int)a.size(); ++i)
        for (int j = 0; j < (int)b.size(); ++j)
            c[i + j] = (c[i + j] + a[i] * b[j]) % mod;
    return c;
}
Poly half(const Poly &a, int t)
{
    Poly b;
    for (int i = t; i < (int)a.size(); i += 2)
        b.push_back(a[i]);
    return b;
}
int main()
{
    int d;
    long long k;
    cin >> d >> k >> mod;
    Poly p(d), q(d + 1);
    p[0] = q[0] = 1;
    for (int i = 1; i <= d; ++i)
    {
        long long a;
        cin >> a;
        q[i] = (mod - a % mod) % mod;
    }
    while (k)
    {
        Poly t = q;
        for (int i = 1; i <= d; i += 2)
            t[i] = (mod - t[i]) % mod;
        p = half(mul(p, t), k & 1);
        q = half(mul(q, t), 0);
        k >>= 1;
    }
    cout << p[0];
}
