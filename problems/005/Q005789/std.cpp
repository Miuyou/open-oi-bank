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
int s, t, pre[N];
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
    return true;
}

int l[N], r[N], w[N], a[N];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i] >> w[i];
        a[++m] = l[i];
        a[++m] = r[i];
    }
    sort(a + 1, a + m + 1);
    m = unique(a + 1, a + m + 1) - a - 1;
    t = m;
    add(0, 1, k, 0);
    for (int i = 1; i < m; ++i)
        add(i, i + 1, k, 100000);
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(a + 1, a + m + 1, l[i]) - a;
        int y = lower_bound(a + 1, a + m + 1, r[i]) - a;
        add(x, y, 1, 100000 * (y - x) - w[i]);
    }
    while (work())
    {
    }
    cout << 100000LL * k * (m - 1) - ans;
}
