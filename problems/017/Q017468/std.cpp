#include <bits/stdc++.h>
using namespace std;
const int N = 30010;
long long s[N], q[N], f[N], g[N];
long long cost(int j, int i)
{
    long long x = s[i] - s[j];
    return (i - j) * (q[i] - q[j]) - x * x;
}
void solve(int l, int r, int a, int b)
{
    if (l > r)
        return;
    int m = (l + r) / 2, p = a;
    g[m] = 1LL << 60;
    for (int j = a; j <= min(b, m - 1); ++j)
    {
        long long x = f[j] + cost(j, m);
        if (x < g[m])
            g[m] = x, p = j;
    }
    solve(l, m - 1, a, p);
    solve(m + 1, r, p, b);
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        s[i] = s[i - 1] + x;
        q[i] = q[i - 1] + x * x;
        f[i] = cost(0, i);
    }
    for (int t = 2; t <= k; ++t)
    {
        solve(t, n, t - 1, n - 1);
        for (int i = t; i <= n; ++i)
            f[i] = g[i];
    }
    cout << f[n];
}
