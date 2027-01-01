#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Room
{
    int l, r;
    int len() const
    {
        return r - l + 1;
    }
} a[N];
struct Query
{
    int x, d, id;
} b[N];
int pos[N], mx[N], ans[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].l >> a[i].r;
    for (int i = 1; i <= q; ++i)
    {
        cin >> b[i].x >> b[i].d;
        b[i].id = i;
    }
    sort(a + 1, a + n + 1, [](Room u, Room v)
         { return u.l < v.l; });
    for (int i = 1; i <= n; ++i)
    {
        pos[i] = a[i].l;
        mx[i] = max(mx[i - 1], a[i].r);
    }
    sort(a + 1, a + n + 1, [](Room u, Room v)
         { return u.len() > v.len(); });
    sort(b + 1, b + q + 1, [](Query u, Query v)
         { return u.d > v.d; });
    set<int> s;
    int j = 1;
    for (int i = 1; i <= q; ++i)
    {
        auto [x, d, id] = b[i];
        while (j <= n && a[j].len() >= d)
        {
            s.insert(a[j].l);
            ++j;
        }
        int p = upper_bound(pos + 1, pos + n + 1, x) - pos - 1;
        if (mx[p] >= x + d - 1)
            ans[id] = x;
        else
        {
            auto it = s.upper_bound(x);
            ans[id] = it == s.end() ? -1 : *it;
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
