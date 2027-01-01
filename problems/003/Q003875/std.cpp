#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
int a[N], w[N], h[N], cnt[N], u, L = 1, R;
long long now, f[2][N];
void add(int x)
{
    int t = a[x];
    if (++cnt[t] <= h[t])
        now += w[t];
}
void del(int x)
{
    int t = a[x];
    if (cnt[t]-- <= h[t])
        now -= w[t];
}
void solve(int l, int r, int x, int y)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = x;
    long long best = -1;
    for (int j = x; j <= y && j < m; ++j)
    {
        while (L > j + 1)
            add(--L);
        while (R < m)
            add(++R);
        while (L < j + 1)
            del(L++);
        while (R > m)
            del(R--);
        long long v = f[u][j] + now;
        if (v > best)
            best = v, p = j;
    }
    f[u ^ 1][m] = best;
    solve(l, m - 1, x, p);
    solve(m + 1, r, p, y);
}
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    for (int i = 1; i <= m; ++i)
        cin >> w[i] >> h[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= k; ++i)
    {
        solve(i, n, i - 1, i == 1 ? 0 : n - 1);
        u ^= 1;
    }
    cout << f[u][n];
}
