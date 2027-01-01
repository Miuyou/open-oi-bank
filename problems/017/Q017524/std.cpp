#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, p[N], l[N], r[N], d[N], tr[N], ans[N];
vector<int> e[N];
vector<pair<int, int>> ask[N];
void add(int i, int v)
{
    for (; i; i -= i & -i)
        tr[i] += v;
}
int sum(int i)
{
    int s = 0;
    for (; i <= n; i += i & -i)
        s += tr[i];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        l[x] = r[x] = i;
    }
    for (int i = n; i > 1; --i)
    {
        int u = p[i];
        l[u] = min(l[u], l[i]);
        r[u] = max(r[u], r[i]);
    }
    for (int i = 1; i <= n; ++i)
        e[r[i]].push_back(i);
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        cin >> x >> y;
        ask[y].push_back({x, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int u : e[i])
            add(l[u], 1 - d[u]);
        for (auto [x, id] : ask[i])
            ans[id] = sum(x);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
