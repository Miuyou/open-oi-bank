#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int v, w;
};
vector<edge> g[N], big[N];
int n, m, q, b[N], lim;
bool rev[N];
bool heavy(int x)
{
    return (int)g[x].size() > lim;
}
int val(int x, edge e)
{
    return rev[x] == rev[e.v] ? e.w : -e.w;
}
int main()
{
    cin >> n >> m >> q;
    lim = sqrt(2 * m);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        g[x].push_back({y, -1});
        g[y].push_back({x, 1});
        --b[x];
        ++b[y];
    }
    for (int i = 1; i <= n; ++i)
        for (auto e : g[i])
            if (heavy(e.v))
                big[i].push_back(e);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        if (heavy(x))
            b[x] = -b[x];
        for (auto e : big[x])
            b[e.v] += 2 * val(x, e);
        rev[x] = !rev[x];
        int ans = 0;
        if (heavy(y))
            ans = b[y];
        else
        {
            for (auto e : g[y])
                ans += val(y, e);
        }
        cout << ans << "\n";
    }
}
