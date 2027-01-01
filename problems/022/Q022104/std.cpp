#include <bits/stdc++.h>
using namespace std;
const int N = (1 << 18) + 10;
struct station
{
    int x, id;
};
int h, n, c[20], val[N], cnt[N], ways[N];
long long best[N];
station a[N], b[N];
bool cmp(station u, station v)
{
    return u.x < v.x;
}
void update(int i, int j, int fee)
{
    int x = a[i].id;
    long long w = 1LL * fee + abs(a[i].x - val[j]);
    if (w < best[x])
    {
        best[x] = w;
        ways[x] = cnt[j];
    }
    else if (w == best[x])
        ways[x] += cnt[j];
}
void scan(int l, int r, int u, int v, int fee)
{
    int k = 0;
    for (int i = u; i <= v; ++i)
    {
        if (!k || val[k] != a[i].x)
        {
            val[++k] = a[i].x;
            cnt[k] = 0;
        }
        ++cnt[k];
    }
    int p = 1;
    for (int i = l; i <= r; ++i)
    {
        while (p <= k && val[p] < a[i].x)
            ++p;
        if (p <= k)
            update(i, p, fee);
        if (p > 1)
            update(i, p - 1, fee);
    }
}
void solve(int l, int r, int t)
{
    if (!t)
        return;
    int m = (l + r) / 2;
    solve(l, m, t - 1);
    solve(m + 1, r, t - 1);
    scan(l, m, m + 1, r, c[t]);
    scan(m + 1, r, l, m, c[t]);
    merge(a + l, a + m + 1, a + m + 1, a + r + 1, b + l, cmp);
    copy(b + l, b + r + 1, a + l);
}
int main()
{
    cin >> h;
    n = 1 << h;
    for (int i = 1; i <= h; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x;
        a[i].id = i;
        best[i] = 1LL << 60;
    }
    solve(1, n, h);
    for (int i = 1; i <= n; ++i)
        cout << best[i] << " " << ways[i] << "\n";
}
