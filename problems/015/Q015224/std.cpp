#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
const ll inf = 1LL << 60;
struct Node
{
    ll mx = 0, best = -inf, add = 0, high = -inf;
};
Node a[N * 4];
ll w[N], ans[N];
int c[N], p[N][3];
vector<pair<int, int>> ask[N];
void applytag(int i, ll d, ll h)
{
    Node &t = a[i];
    t.best = max(t.best, t.mx + h);
    t.mx += d;
    t.high = max(t.high, t.add + h);
    t.add += d;
}
void push(int i)
{
    if (a[i].high == -inf)
        return;
    applytag(i * 2, a[i].add, a[i].high);
    applytag(i * 2 + 1, a[i].add, a[i].high);
    a[i].add = 0;
    a[i].high = -inf;
}
void change(int i, int l, int r, int x, int y, ll v)
{
    if (x <= l && r <= y)
    {
        applytag(i, v, v);
        return;
    }
    push(i);
    int m = (l + r) / 2;
    if (x <= m)
        change(i * 2, l, m, x, y, v);
    if (y > m)
        change(i * 2 + 1, m + 1, r, x, y, v);
    a[i].mx = max(a[i * 2].mx, a[i * 2 + 1].mx);
    a[i].best = max(a[i * 2].best, a[i * 2 + 1].best);
}
ll query(int i, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return a[i].best;
    push(i);
    int m = (l + r) / 2;
    ll s = -inf;
    if (x <= m)
        s = max(s, query(i * 2, l, m, x, y));
    if (y > m)
        s = max(s, query(i * 2 + 1, m + 1, r, x, y));
    return s;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        ask[r].push_back({l, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = c[i], u = p[x][0], v = p[x][1], t = p[x][2];
        change(1, 1, n, u + 1, i, w[x]);
        if (u)
            change(1, 1, n, v + 1, u, -2 * w[x]);
        if (v)
            change(1, 1, n, t + 1, v, w[x]);
        p[x][2] = v;
        p[x][1] = u;
        p[x][0] = i;
        for (auto [l, id] : ask[i])
            ans[id] = query(1, 1, n, l, i);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
