#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
int a[N], cnt[N], L = 1, R, u;
long long s[N], f[2][N], now;
void add(int x)
{
    int t = a[x];
    now += abs(1LL * cnt[t] * x - s[t]);
    ++cnt[t];
    s[t] += x;
}
void del(int x)
{
    int t = a[x];
    --cnt[t];
    s[t] -= x;
    now -= abs(1LL * cnt[t] * x - s[t]);
}
void solve(int l, int r, int a1, int b1)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = a1;
    long long best = 1LL << 60;
    for (int j = a1; j <= b1 && j < m; ++j)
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
        if (v < best)
            best = v, p = j;
    }
    f[u ^ 1][m] = best;
    solve(l, m - 1, a1, p);
    solve(m + 1, r, p, b1);
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= k; ++i)
    {
        solve(i, n, i - 1, i == 1 ? 0 : n - 1);
        u ^= 1;
    }
    cout << f[u][n];
}
