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
    int x;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N];
priority_queue<node> q;
const int mod = 1000000007;
long long d[N][2];
int cnt[N][2];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
    }
    for (int i = 1; i <= n; ++i)
        d[i][0] = d[i][1] = inf;
    d[1][0] = 0;
    cnt[1][0] = 1;
    q.push({1, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x, k = (t.d != d[x][0]);
        if (t.d != d[x][k])
            continue;
        int c = cnt[x][k];
        for (auto e : v[x])
        {
            int y = e.y;
            long long z = t.d + e.w;
            if (z < d[y][0])
            {
                d[y][1] = d[y][0];
                cnt[y][1] = cnt[y][0];
                d[y][0] = z;
                cnt[y][0] = c;
                q.push({y, z});
            }
            else if (z == d[y][0])
            {
                cnt[y][0] = (cnt[y][0] + c) % mod;
            }
            else if (z < d[y][1])
            {
                d[y][1] = z;
                cnt[y][1] = c;
                q.push({y, z});
            }
            else if (z == d[y][1])
            {
                cnt[y][1] = (cnt[y][1] + c) % mod;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i][1] == inf)
            puts("-1 0");
        else
            printf("%lld %d\n", d[i][1], cnt[i][1]);
    }
}
