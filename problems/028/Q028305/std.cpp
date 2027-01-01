#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using State = pair<ll, int>;
const int N = 155, K = 6;
const ll inf = 1LL << 60;

int n, m, k;
vector<pair<int, int>> e[N];
ll f[1 << (2 * K)][N], c[1 << K], h[1 << K];

void extend(ll d[])
{
    priority_queue<State, vector<State>, greater<State>> q;
    for (int i = 1; i <= n; ++i)
        if (d[i] < inf)
            q.push({d[i], i});
    while (!q.empty())
    {
        auto [w, u] = q.top();
        q.pop();
        if (w != d[u])
            continue;
        for (auto [v, t] : e[u])
            if (d[v] > w + t)
            {
                d[v] = w + t;
                q.push({d[v], v});
            }
    }
}

int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    int lim = 1 << (2 * k);
    for (int s = 1; s < lim; ++s)
        fill(f[s] + 1, f[s] + n + 1, inf);
    for (int i = 0; i < k; ++i)
    {
        int u, v;
        cin >> u >> v;
        f[1 << (2 * i)][u] = 0;
        f[2 << (2 * i)][v] = 0;
    }
    for (int s = 1; s < lim; ++s)
    {
        for (int t = (s - 1) & s; t; t = (t - 1) & s)
        {
            if (t > (s ^ t))
                continue;
            for (int v = 1; v <= n; ++v)
                f[s][v] = min(f[s][v], f[t][v] + f[s ^ t][v]);
        }
        extend(f[s]);
    }
    for (int a = 1; a < (1 << k); ++a)
    {
        int s = 0;
        for (int i = 0; i < k; ++i)
            if (a >> i & 1)
                s |= 3 << (2 * i);
        c[a] = *min_element(f[s] + 1, f[s] + n + 1);
        h[a] = inf;
        for (int b = a; b; b = (b - 1) & a)
            h[a] = min(h[a], c[b] + h[a ^ b]);
    }
    cout << (h[(1 << k) - 1] == inf ? -1 : h[(1 << k) - 1]) << "\n";
    return 0;
}
