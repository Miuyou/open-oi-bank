#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
struct node
{
    int x, r;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N][10];
long long d[N][10];
priority_queue<node> q;
int main()
{
    int n, m, p;
    cin >> n >> m >> p;
    while (m--)
    {
        int x, y, r, w;
        scanf("%d%d%d%d", &x, &y, &r, &w);
        v[x][r].push_back({y, w});
    }
    for (int i = 1; i <= n; ++i)
        fill(d[i], d[i] + p, inf);
    q.push({1, 0, 0});
    d[1][0] = 0;
    while (!q.empty())
    {
        node a = q.top();
        q.pop();
        if (d[a.x][a.r] != a.d)
            continue;
        for (auto e : v[a.x][a.r])
        {
            int t = (a.r + e.w) % p;
            long long w = a.d + e.w;
            if (d[e.y][t] <= w)
                continue;
            d[e.y][t] = w;
            q.push({e.y, t, w});
        }
    }
    long long ans = *min_element(d[n], d[n] + p);
    cout << (ans == inf ? -1 : ans);
}
