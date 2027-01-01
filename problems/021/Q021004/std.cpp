#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int t, x;
} a[N];
struct event
{
    int l, r, v;
};
vector<event> e[N];
vector<pair<int, int>> ask[N];
int d, tot, s[N], tr[N], ans[N], l[N], r[N];
void add(int x, int v)
{
    for (; x <= d; x += x & -x)
        tr[x] += v;
}
int sum(int x)
{
    int v = 0;
    for (; x; x -= x & -x)
        v += tr[x];
    return v;
}
void put(int x, int j, int y)
{
    e[x].push_back({j, y, 1});
    e[j + 1].push_back({j, y, -1});
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].t >> a[i].x;
    sort(a + 1, a + n + 1, [](node u, node v)
         { return u.t < v.t; });
    for (int i = 1; i <= n;)
    {
        int j = i;
        while (j <= n && a[j].t == a[i].t)
            ++j;
        ++d;
        while (i < j)
            a[i++].t = d;
    }
    sort(a + 1, a + n + 1, [](node u, node v)
         {
        if(u.x!=v.x)return u.x<v.x;
        return u.t<v.t; });
    for (int i = 1; i <= n;)
    {
        int x = a[i].x, k = 0;
        ++tot;
        while (i <= n && a[i].x == x)
        {
            int t = a[i].t;
            ++s[t];
            if (!k || t > r[k] + 1)
                l[++k] = t;
            r[k] = t;
            while (i <= n && a[i].x == x && a[i].t == t)
                ++i;
        }
        for (int h = 1; h <= k; ++h)
        {
            if (l[h] > 1)
            {
                int j = l[h] - 1;
                put(h > 1 && r[h - 1] == j - 1 ? l[h - 1] : j, j, r[h]);
            }
            if (r[h] < d && (h == k || l[h + 1] > r[h] + 2))
                put(l[h], r[h] + 1, r[h] + 1);
        }
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        cin >> x >> y;
        if (x == y)
            ans[i] = tot - s[x];
        else
            ask[x].push_back({y, i});
    }
    for (int x = 1; x <= d; ++x)
    {
        for (auto t : e[x])
        {
            add(t.l, t.v);
            add(t.r + 1, -t.v);
        }
        for (auto [y, i] : ask[x])
            ans[i] = sum(y);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
