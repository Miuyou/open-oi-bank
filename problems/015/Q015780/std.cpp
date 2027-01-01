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
const int N = 50;
int a[N], c[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            cin >> c[i][j];
    }
    int s = 0, t = 2 * n + 1;
    MinCost f(t + 1);
    for (int i = 1; i <= n; ++i)
    {
        f.add(s, i, 1, 0);
        f.add(n + i, t, 1, 0);
    }
    int pos = n;
    for (int j = 1; j <= m; ++j)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int b;
            cin >> b;
            ++pos;
            for (int i = 1; i <= n; ++i)
                f.add(i, pos, 1, c[i][j] + abs(a[i] - b));
        }
    }
    cout << f.solve(s, t, n).back();
}
