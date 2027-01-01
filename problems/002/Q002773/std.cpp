#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N];
priority_queue<node> q;
long long d[N];
long long work(int n, long long limit)
{
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (t.d != d[x])
            continue;
        for (auto e : v[x])
        {
            if (limit >= 0 && e.w > limit)
                continue;
            long long w = limit < 0 ? max(d[x], 1LL * e.w) : d[x] + e.w;
            if (w < d[e.y])
            {
                d[e.y] = w;
                q.push({e.y, w});
            }
        }
    }
    return d[n];
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    long long b = work(n, -1);
    if (b == inf)
        puts("-1");
    else
        cout << b << " " << work(n, b);
}
