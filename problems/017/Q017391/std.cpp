#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;

long long inv(long long x)
{
    long long r = 1;
    for (int i = mod - 2; i; i >>= 1)
    {
        if (i & 1)
            r = r * x % mod;
        x = x * x % mod;
    }
    return r;
}

const int N = 100005;
using ll = long long;
ll u[N], v[N], x[N];
struct Info
{
    ll s, t;
};
Info operator+(Info x, Info y)
{
    return {(x.s + y.s) % mod, (x.t + y.t) % mod};
}
struct Node
{
    Info z;
    ll a, b;
    bool tag;
} tr[4 * N];
void setval(int o, int l, int r, ll a, ll b)
{
    ll h = (u[r] - u[l - 1] + mod) % mod, k = (v[r] - v[l - 1] + mod) % mod;
    tr[o] = {{(a * h + b * (r - l + 1)) % mod, (a * k + b * h) % mod}, a, b, true};
}
void push(int o, int l, int r)
{
    if (!tr[o].tag)
        return;
    int m = (l + r) / 2;
    setval(o * 2, l, m, tr[o].a, tr[o].b);
    setval(o * 2 + 1, m + 1, r, tr[o].a, tr[o].b);
    tr[o].tag = false;
}
void build(int o, int l, int r)
{
    if (l == r)
    {
        tr[o].z = {x[l], x[l] * l % mod};
        return;
    }
    int m = (l + r) / 2;
    build(o * 2, l, m);
    build(o * 2 + 1, m + 1, r);
    tr[o].z = tr[o * 2].z + tr[o * 2 + 1].z;
}
void change(int o, int l, int r, int L, int R, ll a, ll b)
{
    if (L <= l && r <= R)
        return setval(o, l, r, a, b);
    push(o, l, r);
    int m = (l + r) / 2;
    if (L <= m)
        change(o * 2, l, m, L, R, a, b);
    if (m < R)
        change(o * 2 + 1, m + 1, r, L, R, a, b);
    tr[o].z = tr[o * 2].z + tr[o * 2 + 1].z;
}
Info ask(int o, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
        return tr[o].z;
    push(o, l, r);
    int m = (l + r) / 2;
    if (R <= m)
        return ask(o * 2, l, m, L, R);
    if (L > m)
        return ask(o * 2 + 1, m + 1, r, L, R);
    return ask(o * 2, l, m, L, R) + ask(o * 2 + 1, m + 1, r, L, R);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i];
        x[i] = (x[i] % mod + mod) % mod;
        u[i] = (u[i - 1] + i) % mod;
        v[i] = (v[i - 1] + 1LL * i * i) % mod;
    }
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        auto z = ask(1, 1, n, l, r);
        if (op == 1)
        {
            ll d;
            cin >> d;
            d = (d % mod + mod) % mod;
            ll h = z.s * inv(r - l + 1) % mod;
            change(1, 1, n, l, r, d, (h - d * l % mod + mod) % mod);
        }
        else
            cout << (z.t - z.s * (l - 1) % mod + mod) % mod << '\n';
    }
}
