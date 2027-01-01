#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const int M = 10000 + 10;
const long long inf = 1LL << 60;
struct node
{
    int x;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<int> v[N], ans;
int n, m, k, x[M], y[M], w[M], pre[N];
long long d[N], best = inf;
void solve(int ban)
{
    priority_queue<node> q;
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int u = t.x;
        if (t.d != d[u])
            continue;
        for (int i : v[u])
        {
            if (i == ban || d[y[i]] <= d[u] + w[i])
                continue;
            d[y[i]] = d[u] + w[i];
            pre[y[i]] = i;
            q.push({y[i], d[y[i]]});
        }
    }
    if (d[n] >= best)
        return;
    best = d[n];
    ans.clear();
    for (int u = n; u != 1; u = x[pre[u]])
        ans.push_back(pre[u]);
    reverse(ans.begin(), ans.end());
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i] >> w[i];
        v[x[i]].push_back(i);
    }
    while (k--)
    {
        int b;
        cin >> b;
        solve(b);
    }
    if (best == inf)
    {
        cout << -1;
        return 0;
    }
    cout << best << " " << ans.size() << "\n";
    for (int i : ans)
        cout << i << " ";
}
