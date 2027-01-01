#include <bits/stdc++.h>
using namespace std;
const int N = 510;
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
int a[N], x[2010], y[2010], b[2010];
void print(vector<int> &p)
{
    cout << p.size();
    for (int i : p)
        cout << " " << i;
    cout << "\n";
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    long long big = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] >= 0)
            big += a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i] >> b[i];
        if (b[i] >= 0)
            big += b[i];
    }
    for (int i = 1; i <= n; ++i)
        add(i, i + n, a[i] < 0 ? big : a[i]);
    for (int i = 1; i <= m; ++i)
        add(x[i] + n, y[i], b[i] < 0 ? big : b[i]);
    long long ans = flow(2 * n, s + n, t);
    if (ans >= big)
    {
        cout << -1;
        return 0;
    }
    vector<int> p, q;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] >= 0 && d[i + n] < 0)
            p.push_back(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        if (d[x[i] + n] >= 0 && d[y[i]] < 0)
            q.push_back(i);
    }
    cout << ans << "\n";
    print(p);
    print(q);
}
