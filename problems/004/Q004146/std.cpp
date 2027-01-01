#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int y;
    long long w;
};
struct State
{
    int x;
    long long w;
    bool operator<(const State &b) const
    {
        return w > b.w;
    }
};
vector<Edge> v[N];
long long h[N], d[N];
int main()
{
    int n, m, s;
    long long k;
    cin >> n >> m >> s >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &h[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c, w, f;
        scanf("%d%d%d%d%d", &x, &y, &c, &w, &f);
        long long z = w + h[x] - h[y];
        if (f < c)
            v[x].push_back({y, z});
        if (f > 0)
            v[y].push_back({x, -z});
    }
    priority_queue<State> q;
    fill(d + 1, d + n + 1, k);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        State a = q.top();
        q.pop();
        if (a.w != d[a.x])
            continue;
        for (Edge b : v[a.x])
        {
            if (d[b.y] > a.w + b.w)
            {
                d[b.y] = a.w + b.w;
                q.push({b.y, d[b.y]});
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", h[i] + d[i], i == n ? '\n' : ' ');
}
