#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int d[N], s[N], tr[N * 4];
long long fac[N], inv[N];
long long power(long long a, int b)
{
    long long v = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            v = v * a % mod;
    return v;
}
long long C(int n, int k)
{
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
int pick(int x, int y)
{
    return d[x] <= d[y] ? x : y;
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        tr[u] = l;
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    tr[u] = pick(tr[u * 2], tr[u * 2 + 1]);
}
int get(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[u];
    int m = (l + r) / 2;
    if (y <= m)
        return get(u * 2, l, m, x, y);
    if (x > m)
        return get(u * 2 + 1, m + 1, r, x, y);
    return pick(get(u * 2, l, m, x, y), get(u * 2 + 1, m + 1, r, x, y));
}
int m;
long long solve(int l, int r, int h)
{
    if (l > r)
        return 1;
    int p = get(1, 1, m, l, r);
    if (d[p] != h)
        return 0;
    int a = s[p - 1] - s[l - 1], b = s[r] - s[p], n = s[r] - s[l - 1];
    long long x = solve(l, p - 1, h + 1), y = solve(p + 1, r, h + 1);
    return x * y % mod * C(n - 1, a) % mod * C(n - 1 - a, b) % mod;
}
int main()
{
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= m; ++i)
        cin >> d[i];
    int n = s[m];
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
    build(1, 1, m);
    cout << solve(1, m, 1);
}
