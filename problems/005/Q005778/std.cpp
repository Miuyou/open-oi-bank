#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
const long long inf = 1LL << 60;
struct edge
{
    int y, w, c;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &a) const
    {
        return d > a.d;
    }
};
int s, t, pre[N], flow;
long long h[N], d[N], ans;
vector<edge> e;
vector<int> v[N];
void add(int x, int y, int w, int c)
{
    v[x].push_back(e.size());
    e.push_back({y, w, c});
    v[y].push_back(e.size());
    e.push_back({x, 0, -c});
}
bool work()
{
    priority_queue<node> q;
    fill(d, d + t + 1, inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        node a = q.top();
        q.pop();
        int x = a.x;
        if (a.d != d[x])
            continue;
        for (int i : v[x])
        {
            int y = e[i].y;
            if (!e[i].w)
                continue;
            long long z = d[x] + e[i].c + h[x] - h[y];
            if (z < d[y])
            {
                pre[y] = i;
                d[y] = z;
                q.push({y, z});
            }
        }
    }
    if (d[t] == inf)
        return false;
    for (int i = 0; i <= t; ++i)
        if (d[i] < inf)
            h[i] += d[i];
    for (int x = t; x != s;)
    {
        int i = pre[x];
        --e[i].w;
        ++e[i ^ 1].w;
        ans += e[i].c;
        x = e[i ^ 1].y;
    }
    ++flow;
    return true;
}

int id[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    t = n + m + 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        add(s, i, a, 0);
    }
    for (int i = 1; i <= m; ++i)
    {
        int b;
        cin >> b;
        add(n + i, t, b, 0);
    }
    for (int i = 1; i <= k; ++i)
    {
        int x, y, c;
        cin >> x >> y >> c;
        id[i] = e.size();
        add(x, y + n, 1, c);
    }
    while (work())
    {
    }
    cout << flow << ' ' << ans << '\n';
    if (!flow)
        cout << 0;
    else
        for (int i = 1; i <= k; ++i)
            if (!e[id[i]].w)
                cout << i << (--flow ? ' ' : '\n');
}
