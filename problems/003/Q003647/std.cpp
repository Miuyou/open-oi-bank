#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, a, b;
};
vector<edge> v[N];
int deg[N], mark[N];
long long cost[4];
queue<int> q;
int main()
{
    int n, s, t;
    cin >> n >> s >> t;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, a, b;
        scanf("%d%d%d%d", &x, &y, &a, &b);
        v[x].push_back({y, a, b});
        v[y].push_back({x, b, a});
        deg[x]++;
        deg[y]++;
    }
    mark[s]++;
    mark[t]--;
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i] == 1)
            q.push(i);
    }
    long long ans = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        deg[x] = 0;
        for (auto e : v[x])
        {
            int y = e.y;
            if (!deg[y])
                continue;
            if (mark[x] >= 0)
                ans += e.a;
            if (mark[x] <= 0)
                ans += e.b;
            mark[y] += mark[x];
            if (--deg[y] == 1)
                q.push(y);
        }
    }
    int r = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i] && (!r || mark[i] > 0))
            r = i;
    }
    int x = r, pre = 0, sum = 0;
    do
    {
        sum += mark[x];
        for (auto e : v[x])
        {
            if (!deg[e.y] || e.y == pre)
                continue;
            for (int k = -2; k <= 1; ++k)
            {
                int z = k + sum;
                if (z > 0)
                    cost[k + 2] += 1LL * z * e.a;
                else if (z < 0)
                    cost[k + 2] -= 1LL * z * e.b;
                else
                    cost[k + 2] += e.a + e.b;
            }
            pre = x;
            x = e.y;
            break;
        }
    } while (x != r);
    cout << ans + *min_element(cost, cost + 4);
}
