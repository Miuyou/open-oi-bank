#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct offer
{
    int g, p, h;
} a[N];
struct query
{
    int x, y, id;
} b[N];
int t[N], best[N], tr[N], ans[N], m;
void add(int i, int v)
{
    for (; i <= m; i += i & -i)
        tr[i] += v;
}
int sum(int i)
{
    int s = 0;
    for (; i; i -= i & -i)
        s += tr[i];
    return s;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].g >> a[i].p >> a[i].h;
        t[i] = a[i].h;
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> b[i].x >> b[i].y;
        b[i].id = i;
    }
    sort(t + 1, t + n + 1);
    m = unique(t + 1, t + n + 1) - t - 1;
    sort(a + 1, a + n + 1, [](offer x, offer y)
         { return x.p < y.p; });
    sort(b + 1, b + q + 1, [](query x, query y)
         { return x.x < y.x; });
    int j = 1;
    for (int i = 1; i <= q; ++i)
    {
        while (j <= n && a[j].p <= b[i].x)
        {
            int g = a[j].g, h = lower_bound(t + 1, t + m + 1, a[j].h) - t;
            if (!best[g] || h < best[g])
            {
                if (best[g])
                    add(best[g], -1);
                add(h, 1);
                best[g] = h;
            }
            ++j;
        }
        int k = upper_bound(t + 1, t + m + 1, b[i].y) - t - 1;
        ans[b[i].id] = sum(k);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
