#include <bits/stdc++.h>
using namespace std;
const int N = 30010, M = 15400010;
int n, q, a[N], rt[N], ls[M], rs[M], cnt[M], tot, u[40], v[40];
void add(int x, int y, int d)
{
    for (; x <= n; x += x & -x)
    {
        if (!rt[x])
            rt[x] = ++tot;
        int p = rt[x];
        cnt[p] += d;
        for (int i = 15; i >= 0; --i)
        {
            int &k = (y >> i & 1) ? rs[p] : ls[p];
            if (!k)
                k = ++tot;
            p = k;
            cnt[p] += d;
        }
    }
}
int query(int l, int r, int k)
{
    int m = 0, ans = 0;
    for (int i = r; i; i -= i & -i)
    {
        u[++m] = rt[i];
        v[m] = 1;
    }
    for (int i = l - 1; i; i -= i & -i)
    {
        u[++m] = rt[i];
        v[m] = -1;
    }
    for (int i = 15; i >= 0; --i)
    {
        int d = 0;
        for (int j = 1; j <= m; ++j)
            d += v[j] * cnt[ls[u[j]]];
        bool b = k > d;
        if (b)
        {
            k -= d;
            ans += 1 << i;
        }
        for (int j = 1; j <= m; ++j)
            u[j] = b ? rs[u[j]] : ls[u[j]];
    }
    int d = 0;
    for (int j = 1; j <= m; ++j)
        d += v[j] * cnt[u[j]];
    cout << ans << ' ' << d << '\n';
    return ans;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i, a[i], 1);
    }
    int ans = 0;
    while (q--)
    {
        int t, x, y, k;
        cin >> t >> x >> y;
        x ^= ans;
        y ^= ans;
        if (t == 1)
        {
            add(x, a[x], -1);
            a[x] = y;
            add(x, y, 1);
        }
        else
        {
            cin >> k;
            ans = query(x, y, k ^ ans);
        }
    }
}
