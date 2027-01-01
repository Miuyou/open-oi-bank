#include <bits/stdc++.h>
using namespace std;
using Poly = vector<int>;
const int P = 998244353;

int power(int a, int k)
{
    int b = 1;
    while (k)
    {
        if (k & 1)
            b = 1LL * b * a % P;
        a = 1LL * a * a % P;
        k >>= 1;
    }
    return b;
}

void ntt(Poly &a, bool inv)
{
    int n = a.size();
    for (int i = 1, j = 0; i < n; ++i)
    {
        int b = n / 2;
        while (j & b)
        {
            j ^= b;
            b >>= 1;
        }
        j ^= b;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int k = 1; k < n; k *= 2)
    {
        int w = power(3, (P - 1) / (2 * k));
        if (inv)
            w = power(w, P - 2);
        for (int l = 0; l < n; l += 2 * k)
        {
            int t = 1;
            for (int i = l; i < l + k; ++i)
            {
                int u = a[i], v = 1LL * t * a[i + k] % P;
                a[i] = (u + v) % P;
                a[i + k] = (u - v + P) % P;
                t = 1LL * t * w % P;
            }
        }
    }
    if (inv)
    {
        int t = power(n, P - 2);
        for (int &x : a)
            x = 1LL * x * t % P;
    }
}

Poly mul(Poly a, Poly b)
{
    int m = a.size() + b.size() - 1;
    if (min(a.size(), b.size()) <= 24)
    {
        Poly c(m);
        for (int i = 0; i < (int)a.size(); ++i)
            for (int j = 0; j < (int)b.size(); ++j)
                c[i + j] = (c[i + j] + 1LL * a[i] * b[j]) % P;
        return c;
    }
    int n = 1;
    while (n < m)
        n *= 2;
    a.resize(n);
    b.resize(n);
    ntt(a, 0);
    ntt(b, 0);
    for (int i = 0; i < n; ++i)
        a[i] = 1LL * a[i] * b[i] % P;
    ntt(a, 1);
    a.resize(m);
    return a;
}

Poly compose(const Poly &a, const Poly &h, int m)
{
    int b = 1;
    while (b * b < m)
        ++b;
    vector<Poly> p(b + 1);
    p[0] = Poly(m);
    p[0][0] = 1;
    for (int i = 1; i <= b; ++i)
    {
        p[i] = mul(p[i - 1], h);
        p[i].resize(m);
    }
    Poly res(m);
    for (int l = (m - 1) / b * b; l >= 0; l -= b)
    {
        if (l + b < m)
        {
            res = mul(res, p[b]);
            res.resize(m);
        }
        for (int i = 0; i < b && l + i < m; ++i)
        {
            long long c = a[l + i];
            if (!c)
                continue;
            for (int j = i; j < m; ++j)
                res[j] = (res[j] + c * p[i][j]) % P;
        }
    }
    return res;
}

int main()
{
    int n;
    cin >> n;
    Poly f(n), g(n);
    for (int &x : f)
        cin >> x;
    for (int &x : g)
        cin >> x;
    if (f[0] || !f[1])
    {
        puts("NONE");
        return 0;
    }
    Poly h{0, power(f[1], P - 2)};
    for (int t = 2; t < n;)
    {
        int s = min(2 * t - 1, n);
        Poly e = compose(f, h, s), d(t - 1);
        --e[1];
        for (int i = 1; i < t; ++i)
            d[i - 1] = 1LL * i * h[i] % P;
        e = mul(d, e);
        h.resize(s);
        for (int i = t; i < s; ++i)
            h[i] = (P - e[i]) % P;
        t = s;
    }
    Poly ans = compose(g, h, n);
    for (int i = 0; i < n; ++i)
        cout << h[i] << (i == n - 1 ? '\n' : ' ');
    for (int i = 0; i < n; ++i)
        cout << ans[i] << (i == n - 1 ? '\n' : ' ');
}
