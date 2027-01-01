#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], cnt[N * 2];
struct Side
{
    int lo[N], hi[N];
    void build(int start, int d, int n)
    {
        lo[0] = hi[0] = a[start];
        for (int i = 1; i <= n; ++i)
        {
            int x = a[start + (i - 1) * d];
            lo[i] = min(lo[i - 1], x);
            hi[i] = max(hi[i - 1], x);
        }
    }
} x, y;
long long calc(const Side &u, const Side &v, int n, int m)
{
    int p = 0, q = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int h = u.hi[i], l = u.lo[i], j = h - l + 1 - i;
        if (j >= 1 && j <= m && v.hi[j] < h && v.lo[j] > l)
            ++ans;
        while (p < m && v.hi[p + 1] < h)
        {
            ++p;
            ++cnt[v.lo[p] + p];
        }
        while (q < m && v.lo[q + 1] > l)
        {
            ++q;
            --cnt[v.lo[q] + q];
        }
        if (p > q)
            ans += cnt[h - i + 1];
    }
    for (int j = 1; j <= m; ++j)
        cnt[v.lo[j] + j] = 0;
    return ans;
}
long long solve(int l, int r)
{
    if (l == r)
        return 1;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    int p = m - l + 1, q = r - m;
    x.build(m, -1, p);
    y.build(m + 1, 1, q);
    ans += calc(x, y, p, q);
    ans += calc(y, x, q, p);
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n);
}
