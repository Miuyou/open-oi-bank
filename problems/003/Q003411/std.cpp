#include <bits/stdc++.h>
using namespace std;
int a[20], k;
long long f[20][11][2][10];
long long dfs(int i, int p, bool up, int t, bool lim)
{
    if (t < 0)
        return 0;
    if (!i)
        return t == 0;
    if (!lim && f[i][p][up][t] != -1)
        return f[i][p][up][t];
    int hi = lim ? a[i] : 9;
    long long ans = 0;
    for (int d = 0; d <= hi; ++d)
    {
        int q = p == 10 && !d ? 10 : d;
        ans += dfs(i - 1, q, d > p, t - (up && p > d), lim && d == hi);
    }
    if (!lim)
        f[i][p][up][t] = ans;
    return ans;
}
long long calc(long long x)
{
    int n = 0;
    while (x)
    {
        a[++n] = x % 10;
        x /= 10;
    }
    return dfs(n, 10, 0, k, 1) - (k == 0);
}
int main()
{
    long long l, r;
    cin >> l >> r >> k;
    memset(f, -1, sizeof f);
    cout << calc(r) - calc(l - 1);
}
