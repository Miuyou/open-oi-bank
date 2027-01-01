#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 30010;
int fa[N], sz[N], u[N], v[N];
ll w[N], ans[N], cur;
struct Query
{
    int l, r, id;
    bool operator<(const Query &b) const
    {
        return r < b.r;
    }
};
vector<Query> ask[N];
vector<pair<int, int>> history;
int findroot(int x)
{
    while (x != fa[x])
        x = fa[x];
    return x;
}
void add(int i)
{
    int x = findroot(u[i]), y = findroot(v[i]);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    history.push_back({x, y});
    cur += w[x] * w[y];
    fa[y] = x;
    sz[x] += sz[y];
    w[x] += w[y];
}
void undo(int t)
{
    while ((int)history.size() > t)
    {
        auto [x, y] = history.back();
        history.pop_back();
        sz[x] -= sz[y];
        w[x] -= w[y];
        cur -= w[x] * w[y];
        fa[y] = y;
    }
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    int B = sqrt(m);
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
        cin >> u[i] >> v[i];
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        ask[(l - 1) / B].push_back({l, r, i});
    }
    for (int i = 0; i * B < m; ++i)
    {
        auto &a = ask[i];
        sort(a.begin(), a.end());
        int R = min(m, (i + 1) * B), p = R;
        for (auto [l, r, id] : a)
        {
            while (p < r)
                add(++p);
            int t = history.size();
            for (int j = l; j <= min(r, R); ++j)
                add(j);
            ans[id] = cur;
            undo(t);
        }
        undo(0);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
