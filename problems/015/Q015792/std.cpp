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
const int N = 45;
int b[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int s = 0, t = n + m + 1;
    MinCost f(t + 1);
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    long long base = 0;
    for (int j = 1; j <= m; ++j)
    {
        long long w;
        cin >> w;
        base += w * b[j] * b[j];
        for (int p = 1; p <= n; ++p)
            f.add(n + j, t, 1, w * (2 * p - 2 * b[j] - 1));
    }
    for (int i = 1; i <= n; ++i)
    {
        f.add(s, i, 1, 0);
        for (int j = 1; j <= m; ++j)
        {
            int a;
            cin >> a;
            if (a != -1)
                f.add(i, n + j, 1, a);
        }
    }
    vector<long long> ans = f.solve(s, t, n);
    if (int(ans.size()) <= n)
        cout << -1;
    else
        cout << base + ans.back();
}
