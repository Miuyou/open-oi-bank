#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Key = pair<ll, int>;
const int N = 30010;
struct Point
{
    int x, y, w, id;
};
struct Box
{
    int l, d, r, u, w, id;
};
Point a[N];
Box box[N], target;
int ls[N], rs[N];
Key best;
void extend(Box &x, Box y)
{
    x.l = min(x.l, y.l);
    x.d = min(x.d, y.d);
    x.r = max(x.r, y.r);
    x.u = max(x.u, y.u);
    x.w = min(x.w, y.w);
    x.id = min(x.id, y.id);
}
bool byx(Point x, Point y)
{
    return x.x < y.x;
}
bool byy(Point x, Point y)
{
    return x.y < y.y;
}
int build(int l, int r, int t)
{
    if (l > r)
        return 0;
    int m = (l + r) / 2;
    nth_element(a + l, a + m, a + r + 1, t ? byy : byx);
    auto [x, y, w, id] = a[m];
    box[m] = {x, y, x, y, w, id};
    ls[m] = build(l, m - 1, t ^ 1);
    rs[m] = build(m + 1, r, t ^ 1);
    if (ls[m])
        extend(box[m], box[ls[m]]);
    if (rs[m])
        extend(box[m], box[rs[m]]);
    return m;
}
Key boundof(Box z)
{
    ll x = max({0, target.l - z.r, z.l - target.r});
    ll y = max({0, target.d - z.u, z.d - target.u});
    return {x * x + y * y + z.w, z.id};
}
void query(int p)
{
    auto [x, y, w, id] = a[p];
    best = min(best, boundof({x, y, x, y, w, id}));
    int u = ls[p], v = rs[p];
    if (!u || (v && boundof(box[v]) < boundof(box[u])))
        swap(u, v);
    if (u && boundof(box[u]) < best)
        query(u);
    if (v && boundof(box[v]) < best)
        query(v);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].y >> a[i].w;
        a[i].id = i;
    }
    int root = build(1, n, 0);
    while (q--)
    {
        cin >> target.l >> target.d >> target.r >> target.u;
        best = {LLONG_MAX, 0};
        query(root);
        cout << best.second << " " << best.first << "\n";
    }
}
