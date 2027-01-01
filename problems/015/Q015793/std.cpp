#include <bits/stdc++.h>
using namespace std;
struct MinCost
{
    struct Edge
    {
        int u, v, c;
        long long w;
    };
    int n;
    vector<Edge> e;
    MinCost(int n) : n(n) {}
    void add(int u, int v, int c, long long w)
    {
        e.push_back({u, v, c, w});
        e.push_back({v, u, 0, -w});
    }
    vector<long long> solve(int s, int t, int k)
    {
        const long long inf = 1LL << 60;
        vector<long long> ans = {0}, d(n);
        vector<int> pre(n);
        for (int step = 1; step <= k; ++step)
        {
            fill(d.begin(), d.end(), inf);
            d[s] = 0;
            for (int j = 1; j < n; ++j)
            {
                bool ok = false;
                for (int i = 0; i < int(e.size()); ++i)
                {
                    auto [u, v, c, w] = e[i];
                    if (c && d[u] != inf && d[u] + w < d[v])
                    {
                        d[v] = d[u] + w;
                        pre[v] = i;
                        ok = true;
                    }
                }
                if (!ok)
                    break;
            }
            if (d[t] == inf)
                break;
            for (int v = t; v != s;)
            {
                int i = pre[v];
                --e[i].c;
                ++e[i ^ 1].c;
                v = e[i].u;
            }
            ans.push_back(ans.back() + d[t]);
        }
        return ans;
    }
};
int main()
{
    int n, m;
    cin >> n >> m;
    MinCost f(n + 1);
    long long base = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long c;
        cin >> c;
        base += c * m * (m - 1) / 2;
        for (int j = 1; j <= m; ++j)
            f.add(i - 1, i, 1, -c * (m - j));
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r, w;
        cin >> l >> r >> w;
        f.add(l - 1, r, 1, -w);
    }
    cout << -f.solve(0, n, m).back() - base;
}
