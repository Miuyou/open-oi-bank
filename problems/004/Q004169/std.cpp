#include <bits/stdc++.h>
using namespace std;
const int N = 120 + 10;
const int M = 800 + 10;
const long long INF = 1LL << 60;
struct Edge
{
    int y;
    long long w;
};
vector<Edge> e;
vector<int> v[N];
int d[N], cur[N];
int add(int x, int y, long long w)
{
    int i = e.size();
    v[x].push_back(i);
    e.push_back({y, w});
    v[y].push_back(i + 1);
    e.push_back({x, 0});
    return i;
}
bool bfs(int n, int s, int t)
{
    fill(d, d + n + 1, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (!e[i].w || d[y] != -1)
                continue;
            d[y] = d[x] + 1;
            q.push(y);
        }
    }
    return d[t] != -1;
}
long long dfs(int x, int t, long long lim)
{
    if (x == t)
        return lim;
    long long ans = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        long long z = dfs(y, t, min(lim - ans, e[i].w));
        e[i].w -= z;
        e[i ^ 1].w += z;
        ans += z;
        if (ans == lim)
            break;
    }
    return ans;
}
long long flow(int n, int s, int t)
{
    long long ans = 0;
    while (bfs(n, s, t))
    {
        fill(cur, cur + n + 1, 0);
        ans += dfs(s, t, INF);
    }
    return ans;
}
long long bal[N];
int bound(int x, int y, long long l, long long r)
{
    bal[x] -= l;
    bal[y] += l;
    return add(x, y, r - l);
}
long long lack(int n)
{
    int s = n + 1, t = n + 2;
    long long need = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (bal[i] > 0)
        {
            add(s, i, bal[i]);
            need += bal[i];
        }
        if (bal[i] < 0)
            add(i, t, -bal[i]);
    }
    return need - flow(t, s, t);
}
struct Road
{
    int x, y;
    long long c, f, a;
};
int n, m;
Road r[M];
long long b[N];
bool check(long long k)
{
    e.clear();
    for (int i = 1; i <= n + 2; ++i)
    {
        v[i].clear();
        bal[i] = b[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        Road z = r[i];
        long long w = k * z.a;
        bound(z.x, z.y, max(0LL, z.f - w), min(z.c, z.f + w));
    }
    return !lack(n);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    long long l = 0, h = 0;
    for (int i = 1; i <= m; ++i)
    {
        Road &z = r[i];
        cin >> z.x >> z.y >> z.c >> z.f >> z.a;
        h = max(h, z.c);
    }
    if (!check(h))
    {
        cout << "NO";
        return 0;
    }
    while (l < h)
    {
        long long mid = (l + h) / 2;
        if (check(mid))
            h = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
