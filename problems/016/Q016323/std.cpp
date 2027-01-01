#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 50010;
struct query
{
    int l, r, id, b;
    bool operator<(const query &x) const
    {
        if (b != x.b)
            return b < x.b;
        return b % 2 ? r > x.r : r < x.r;
    }
} q[2 * N];
int a[N], t[N], c[N], pos[N], f[2 * N], inv[2 * N], ans[2 * N];
long long res = 1;
void change(int x, int d)
{
    res = res * inv[pos[x] + c[x]] % mod;
    c[x] += d;
    res = res * f[pos[x] + c[x]] % mod;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++t[a[i]];
    }
    int tot = 0;
    for (int i = 1; i <= n; ++i)
    {
        pos[i] = tot;
        for (int j = 0; j <= t[i]; ++j)
        {
            f[tot] = 1 + j * (t[i] - j);
            inv[tot] = power(f[tot], mod - 2);
            ++tot;
        }
    }
    int len = sqrt(n);
    for (int i = 1; i <= m; ++i)
    {
        cin >> q[i].l >> q[i].r;
        q[i].id = i;
        q[i].b = (q[i].l - 1) / len;
    }
    sort(q + 1, q + m + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (l > q[i].l)
            change(a[--l], 1);
        while (r < q[i].r)
            change(a[++r], 1);
        while (l < q[i].l)
            change(a[l++], -1);
        while (r > q[i].r)
            change(a[r--], -1);
        ans[q[i].id] = (res + mod - 1) % mod;
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i] << "\n";
}
