#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 62;
struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;

long long a[N];
vector<edge> v[N];
void work(vector<edge> g[], int s, long long d[])
{
    priority_queue<node> q;
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;
        for (auto [y, w] : g[x])
            if (t + w < d[y])
            {
                d[y] = t + w;
                q.push({y, d[y]});
            }
    }
}

int x[200010], y[200010], w[200010], c[200010], mn[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i] >> w[i] >> c[i];
        v[x[i]].push_back({y[i], w[i]});
        v[y[i]].push_back({x[i], w[i]});
    }
    work(v, 1, a);
    fill(mn + 1, mn + n + 1, INT_MAX);
    for (int i = 1; i <= m; ++i)
    {
        int p = x[i], q = y[i];
        if (a[p] > a[q])
            swap(p, q);
        if (a[p] + w[i] == a[q])
            mn[q] = min(mn[q], c[i]);
    }
    cout << accumulate(mn + 2, mn + n + 1, 0LL);
}
