#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, b, w;
};
struct node
{
    int x, c;
    long long t;
    bool operator<(const node &a) const
    {
        if (c != a.c)
            return c > a.c;
        return t > a.t;
    }
};
vector<edge> v[N];
priority_queue<node> q;
int cnt[N];
long long d[N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    while (m--)
    {
        int x, y, b, w;
        scanf("%d%d%d%d", &x, &y, &b, &w);
        v[x].push_back({y, b, w});
    }
    fill(cnt + 1, cnt + n + 1, n + 1);
    cnt[s] = 0;
    q.push({s, 0, 0});
    while (!q.empty())
    {
        node a = q.top();
        q.pop();
        int x = a.x;
        if (a.c != cnt[x] || a.t != d[x])
            continue;
        for (auto e : v[x])
        {
            int y = e.y, c = a.c + e.b;
            long long w = a.t + e.w;
            if (c < cnt[y] || (c == cnt[y] && w < d[y]))
            {
                cnt[y] = c;
                d[y] = w;
                q.push({y, c, w});
            }
        }
    }
    if (cnt[t] > n)
        puts("-1");
    else
        cout << cnt[t] << " " << d[t];
}
