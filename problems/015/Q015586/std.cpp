#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
struct Bus
{
    int v, p, a, w;
};
using State = pair<long long, int>;
vector<Bus> g[N], h[N];
long long e[N], l[N];
int main()
{
    int n, m;
    long long d;
    cin >> n >> m >> d;
    while (m--)
    {
        int u, v, p, a, w;
        cin >> u >> v >> p >> a >> w;
        g[u].push_back({v, p, a, w});
        h[v].push_back({u, p, a, w});
    }
    priority_queue<State, vector<State>, greater<State>> q;
    fill(e + 2, e + n + 1, inf);
    q.push({0, 1});
    while (!q.empty())
    {
        auto [t, u] = q.top();
        q.pop();
        if (t != e[u])
            continue;
        for (auto [v, p, a, w] : g[u])
        {
            long long k = t <= a ? 0 : (t - a + p - 1) / p;
            long long s = a + k * p + w;
            if (s < e[v])
            {
                e[v] = s;
                q.push({s, v});
            }
        }
    }
    priority_queue<State> r;
    fill(l + 1, l + n, -1);
    l[n] = d;
    r.push({d, n});
    while (!r.empty())
    {
        auto [t, v] = r.top();
        r.pop();
        if (t != l[v])
            continue;
        for (auto [u, p, a, w] : h[v])
        {
            if (t - w < a)
                continue;
            long long s = a + (t - w - a) / p * p;
            if (s > l[u])
            {
                l[u] = s;
                r.push({s, u});
            }
        }
    }
    long long best = -1;
    int cnt = 0;
    for (int i = 2; i < n; ++i)
    {
        if (l[i] < e[i])
            continue;
        long long t = l[i] - e[i];
        if (t > best)
        {
            best = t;
            cnt = 1;
        }
        else if (t == best)
            ++cnt;
    }
    cout << best << " " << cnt;
}
