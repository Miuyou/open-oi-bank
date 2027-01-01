#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int v[N], c[N], f[N], cnt[N], d[N], ans[N], ban[N];
vector<int> g[N], in[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u;
        cin >> u >> v[i] >> c[i];
        g[u].push_back(i);
    }
    memset(d, -1, sizeof(d));
    v[0] = f[0] = 1;
    vector<int> cur = {0};
    for (int step = 0; !cur.empty(); ++step)
    {
        vector<int> nodes, nxt;
        for (int i : cur)
        {
            int u = v[i];
            if (in[u].empty())
                nodes.push_back(u);
            in[u].push_back(i);
        }
        for (int u : nodes)
        {
            int sum = 0, same = c[in[u][0]];
            for (int i : in[u])
            {
                if (c[i] != same)
                    same = -1;
                sum = (sum + f[i]) % mod;
                cnt[c[i]] = (cnt[c[i]] + f[i]) % mod;
            }
            bool first = d[u] < 0;
            if (first)
            {
                d[u] = step;
                ans[u] = sum;
            }
            if (first || (ban[u] && ban[u] != same))
            {
                for (int i : g[u])
                {
                    if (first ? c[i] == same : c[i] != ban[u])
                        continue;
                    f[i] = (sum - cnt[c[i]] + mod) % mod;
                    nxt.push_back(i);
                }
                ban[u] = first ? max(0, same) : 0;
            }
            for (int i : in[u])
                cnt[c[i]] = 0;
            in[u].clear();
        }
        cur.swap(nxt);
    }
    for (int i = 1; i <= n; ++i)
        cout << d[i] << " " << ans[i] << "\n";
}
