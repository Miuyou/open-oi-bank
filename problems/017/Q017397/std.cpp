#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
using ll = long long;
const int N = 200005;
int c[N], pre[N], last[N];
ll a[N], b[N], w[N];
struct Node
{
    ll x, s, t, add;
} tr[N * 4];
void pull(int o)
{
    auto &l = tr[o * 2], &r = tr[o * 2 + 1];
    tr[o] = {(l.x + r.x) % mod, (l.s + r.s) % mod, (l.t + r.t) % mod, 0};
}
void build(int o, int l, int r)
{
    if (l == r)
    {
        tr[o].x = a[l] % mod;
        return;
    }
    int m = (l + r) / 2;
    build(o * 2, l, m);
    build(o * 2 + 1, m + 1, r);
    pull(o);
}
void apply(int o, ll d)
{
    auto &u = tr[o];
    u.t = (u.t + 2 * d * u.s + d * d % mod * u.x) % mod;
    u.s = (u.s + d * u.x) % mod;
    u.add = (u.add + d) % mod;
}
void change(int o, int l, int r, int L, int R, ll d)
{
    if (L <= l && r <= R)
        return apply(o, d);
    if (tr[o].add)
    {
        apply(o * 2, tr[o].add);
        apply(o * 2 + 1, tr[o].add);
    }
    int m = (l + r) / 2;
    if (L <= m)
        change(o * 2, l, m, L, R, d);
    if (m < R)
        change(o * 2 + 1, m + 1, r, L, R, d);
    pull(o);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> a[i] >> b[i];
    build(1, 1, n);
    ll A = 0, B = 0, z = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = c[i], p = last[x], q = pre[x];
        ll d = (w[x] % mod + mod) % mod;
        change(1, 1, n, p + 1, i, d);
        if (p)
            change(1, 1, n, q + 1, p, mod - d);
        pre[x] = p;
        last[x] = i;
        sum = (sum + a[i]) % mod;
        z = (z + sum * b[i]) % mod;
        A = (A + tr[1].s * b[i]) % mod;
        B = (B + tr[1].t * b[i]) % mod;
    }
    cout << ((z * B - A * A) % mod + mod) % mod;
}
