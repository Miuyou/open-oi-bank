#include <bits/stdc++.h>
using namespace std;
long long f[20][1024][13];
int a[20], n, k, m;
long long dfs(int p, int s, int r, int lim)
{
    if (p == n)
        return s && __builtin_popcount((unsigned)s) == k && r == 0;
    if (!lim && f[p][s][r] != -1)
        return f[p][s][r];
    long long ans = 0;
    int up = lim ? a[p] : 9;
    for (int d = 0; d <= up; ++d)
    {
        int t = (!s && !d) ? 0 : s | (1 << d);
        ans += dfs(p + 1, t, (r + d) % m, lim && d == a[p]);
    }
    if (!lim)
        f[p][s][r] = ans;
    return ans;
}
long long work(long long x)
{
    if (x <= 0)
        return 0;
    string s = to_string(x);
    n = s.size();
    for (int i = 0; i < n; ++i)
        a[i] = s[i] - '0';
    memset(f, -1, sizeof(f));
    return dfs(0, 0, 0, 1);
}
int main()
{
    long long l, r;
    cin >> l >> r >> k >> m;
    cout << work(r) - work(l - 1) << '\n';
}
