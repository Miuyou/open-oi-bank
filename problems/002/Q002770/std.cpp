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
int a[N];
long long d[N];
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w + a[y]});
    }
    fill(d + 1, d + n + 1, inf);
    d[s] = a[s];
    q.push({s, d[s]});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (t.d != d[x])
            continue;
        for (auto e : v[x])
        {
            if (d[e.y] > d[x] + e.w)
            {
                d[e.y] = d[x] + e.w;
                q.push({e.y, d[e.y]});
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", d[i] == inf ? -1 : d[i], i == n ? '\n' : ' ');
}
