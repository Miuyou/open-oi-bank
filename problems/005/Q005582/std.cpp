#include <bits/stdc++.h>
using namespace std;
const int N = 160010;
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

int in[N], out[N], tot;
long long d[N];
priority_queue<node> q;
vector<edge> v[N];
void build(int p, int l, int r)
{
    if (l == r)
    {
        in[p] = out[p] = l;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    in[p] = ++tot;
    out[p] = ++tot;
    for (int i = p * 2; i <= p * 2 + 1; ++i)
    {
        v[out[p]].push_back({out[i], 0});
        v[in[i]].push_back({in[p], 0});
    }
}
int op, x, L, R, w;
void add(int p, int l, int r)
{
    if (L <= l && r <= R)
    {
        if (op == 1)
            v[x].push_back({out[p], w});
        else
            v[in[p]].push_back({x, w});
        return;
    }
    int mid = (l + r) / 2;
    if (L <= mid)
        add(p * 2, l, mid);
    if (R > mid)
        add(p * 2 + 1, mid + 1, r);
}
int main()
{
    int s;
    cin >> n >> m >> s;
    tot = n;
    build(1, 1, n);
    for (int i = 1; i <= m; ++i)
    {
        cin >> op >> x >> L >> R >> w;
        add(1, 1, n);
    }
    fill(d + 1, d + tot + 1, inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [u, t] = q.top();
        q.pop();
        if (d[u] != t)
            continue;
        for (auto [y, c] : v[u])
            if (d[y] > t + c)
            {
                d[y] = t + c;
                q.push({y, d[y]});
            }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", d[i] == inf ? -1 : d[i]);
}
