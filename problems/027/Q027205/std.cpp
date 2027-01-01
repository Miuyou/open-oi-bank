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

const int N = 65536 + 10;
int x[N], c[N], y[N];
Poly tree[N * 4];

Poly inverse(Poly b, int k)
{
    Poly u{1};
    for (int t = 1; t < k; t *= 2)
    {
        int s = min(k, 2 * t);
        Poly v = b;
        v.resize(s);
        v = mul(u, v);
        v.resize(s);
        for (int &z : v)
            z = (P - z) % P;
        v[0] = (v[0] + 2) % P;
        u = mul(u, v);
        u.resize(s);
    }
    return u;
}

Poly rem(Poly a, const Poly &b)
{
    int d = b.size() - 1, k = a.size() - d;
    Poly f(a.rbegin(), a.rbegin() + k), g(b.rbegin(), b.rend());
    g.resize(k);
    Poly q = mul(f, inverse(g, k));
    q.resize(k);
    reverse(q.begin(), q.end());
    q = mul(b, q);
    a.resize(d);
    for (int i = 0; i < d; ++i)
        a[i] = (a[i] - q[i] + P) % P;
    return a;
}

void build(int u, int l, int r)
{
    if (l == r)
    {
        tree[u] = {(P - x[l]) % P, 1};
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    tree[u] = mul(tree[u * 2], tree[u * 2 + 1]);
}

Poly solve(int u, int l, int r, const Poly &f, const Poly &g)
{
    if (l == r)
    {
        y[l] = f[0];
        int z = (1LL * y[l] * y[l] + c[l]) % P;
        return {(int)(1LL * z * power(g[0], P - 2) % P)};
    }
    int m = (l + r) / 2, v = u * 2;
    Poly a = solve(v, l, m, rem(f, tree[v]), rem(g, tree[v]));
    Poly b = solve(v + 1, m + 1, r, rem(f, tree[v + 1]), rem(g, tree[v + 1]));
    a = mul(a, tree[v + 1]);
    b = mul(b, tree[v]);
    for (int i = 0; i <= r - l; ++i)
        a[i] = (a[i] + b[i]) % P;
    return a;
}

int main()
{
    int n;
    cin >> n;
    Poly f(n), g(n);
    for (int &v : f)
        cin >> v;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    build(1, 1, n);
    for (int i = 1; i <= n; ++i)
        g[i - 1] = 1LL * i * tree[1][i] % P;
    Poly b = solve(1, 1, n, f, g);
    for (int i = 1; i <= n; ++i)
        cout << y[i] << (i == n ? '\n' : ' ');
    for (int i = 0; i < n; ++i)
        cout << b[i] << (i == n - 1 ? '\n' : ' ');
}
