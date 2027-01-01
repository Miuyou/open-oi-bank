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
const int N = 15;
int c[N][N];
int main()
{
    int n, t, k;
    cin >> n >> t >> k;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            cin >> c[i][j];
    }
    int s = 0, h = 2 * n * t + 1;
    MinCost f(h + 1);
    for (int d = 1; d <= t; ++d)
    {
        for (int i = 1; i <= n; ++i)
        {
            int a;
            cin >> a;
            int p = (d - 1) * n + i, q = p + n * t;
            f.add(p, q, 1, -a);
            f.add(p, q, k, 0);
            if (d == 1)
                f.add(s, p, k, c[1][i]);
            if (d == t)
                f.add(q, h, k, c[i][1]);
            else
            {
                for (int j = 1; j <= n; ++j)
                    f.add(q, d * n + j, k, c[i][j]);
            }
        }
    }
    cout << -f.solve(s, h, k).back();
}
