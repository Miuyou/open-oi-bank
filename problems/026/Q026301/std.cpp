#include <bits/stdc++.h>
using namespace std;
const int N = 6000 + 10;
const long long inf = 1LL << 60;
int a[N], b[N], c[N];
long long f[N], g[N];

void solve(int u, int v, int l, int r)
{
    if (u == v)
        return;
    if (l == r)
    {
        for (int i = u; i < v; ++i)
            c[i] = l;
        return;
    }
    int h = (u + v) / 2;
    for (int j = l - 1; j <= r; ++j)
        f[j] = inf;
    f[l] = 0;
    for (int i = u; i <= h; ++i)
    {
        for (int j = l; j <= r; ++j)
            f[j] = min(f[j], f[j - 1]) + abs(a[i] - b[j]);
    }
    for (int j = l; j <= r + 1; ++j)
        g[j] = inf;
    g[r] = 0;
    for (int i = v; i > h; --i)
    {
        for (int j = r; j >= l; --j)
            g[j] = min(g[j], g[j + 1]) + abs(a[i] - b[j]);
    }
    int p = l;
    for (int j = l + 1; j <= r; ++j)
        if (f[j] + g[j] < f[p] + g[p])
            p = j;
    c[h] = p;
    solve(u, h, l, p);
    solve(h + 1, v, p, r);
}

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        cin >> b[j];
    solve(1, n, 1, m);
    for (int i = 1; i < n; ++i)
        cout << c[i] << (i == n - 1 ? '\n' : ' ');
}
