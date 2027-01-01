#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], cnt[N], k;
int residue(long long x)
{
    int t = x % k;
    return t < 0 ? t + k : t;
}
long long calc(int u, int du, int n, int v, int dv, int m, bool eq, int d)
{
    for (int j = 1; j <= m; ++j)
        b[j] = residue(b[j - 1] + a[v + dv * (j - 1)]);
    int p = 0, t = 0, h = a[u], s = 0;
    long long ans = 0;
    for (int i = 1; i <= n && i < d; ++i)
    {
        int x = a[u + du * (i - 1)];
        s = residue(s + x);
        h = max(h, x);
        while (p < m)
        {
            int y = a[v + dv * p];
            if (y > h || (!eq && y == h))
                break;
            ++p;
        }
        int lim = min(p, d - i);
        while (t < lim)
            ++cnt[b[++t]];
        while (t > lim)
            --cnt[b[t--]];
        ans += cnt[residue(h - s)];
    }
    while (t)
        --cnt[b[t--]];
    return ans;
}
long long solve(int l, int r, int d)
{
    if (!d)
        return 0;
    if (l == r)
        return 1;
    int m = (l + r) / 2;
    long long ans = solve(l, m, d) + solve(m + 1, r, d);
    ans += calc(m, -1, m - l + 1, m + 1, 1, r - m, true, d);
    ans += calc(m + 1, 1, r - m, m, -1, m - l + 1, false, d);
    return ans;
}
int main()
{
    int n, l, r;
    cin >> n >> l >> r >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n, r) - solve(1, n, l - 1);
}
