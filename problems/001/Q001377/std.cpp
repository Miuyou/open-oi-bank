#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int l[N], r[N], id[N], pos[N], group[N], idx[N], ans[N];
vector<int> cycle[N];
vector<pair<int, int>> ask[N];

void init(int n)
{
    for (int i = 1; i <= n; ++i)
        pos[i] = id[i] = i;
}
void step(int t)
{
    int x = l[t], y = r[t];
    swap(pos[id[x]], pos[id[y]]);
    swap(id[x], id[y]);
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        cin >> l[i] >> r[i];
        step(i);
    }
    for (int i = 1; i <= n; ++i)
        if (!group[i])
        {
            for (int j = i; !group[j]; j = pos[j])
            {
                group[j] = i;
                idx[j] = cycle[i].size();
                cycle[i].push_back(j);
            }
        }
    for (int i = 1; i <= q; ++i)
    {
        int x, t;
        long long k;
        cin >> x >> k >> t;
        int g = group[x];
        int p = cycle[g][(idx[x] + k) % cycle[g].size()];
        ask[t].push_back({i, p});
    }
    init(n);
    for (int t = 0; t < m; ++t)
    {
        if (t)
            step(t);
        for (auto [i, p] : ask[t])
            ans[i] = pos[p];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
