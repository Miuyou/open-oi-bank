#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long inf = 1LL << 60;
struct edge
{
    int y, w, id;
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
int r[N], last[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w, i});
    }
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    last[1] = m;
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
            int y = e.y, k = r[x] + (e.id <= last[x]);
            long long z = d[x] + e.w;
            if (z < d[y])
            {
                d[y] = z;
                r[y] = k;
                last[y] = e.id;
                q.push({y, z});
            }
            else if (z == d[y] && (k < r[y] || (k == r[y] && e.id < last[y])))
            {
                r[y] = k;
                last[y] = e.id;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[i] == inf ? -1 : r[i]);
}
