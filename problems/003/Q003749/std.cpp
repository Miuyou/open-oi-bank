#include <bits/stdc++.h>
using namespace std;
const int N = 930;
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
int x[N], y[N], g[N], pos[N];
long long a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int s = n + m + 1, t = s + 1;
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i] >> g[i];
        if (x[i] == 1 || y[i] == 1)
        {
            a[1] += 2 * g[i];
            continue;
        }
        sum += 2 * g[i];
        add(s, n + i, 2 * g[i]);
        pos[i] = add(n + i, x[i], 2 * g[i]);
        add(n + i, y[i], 2 * g[i]);
    }
    for (int i = 2; i <= n; ++i)
    {
        if (a[i] >= a[1])
        {
            cout << "NO";
            return 0;
        }
        add(i, t, a[1] - a[i] - 1);
    }
    if (flow(t, s, t) != sum)
    {
        cout << "NO";
        return 0;
    }
    cout << "YES\n";
    for (int i = 1; i <= m; ++i)
    {
        int p = 0;
        if (x[i] == 1)
            p = 2 * g[i];
        else if (y[i] != 1)
            p = e[pos[i] ^ 1].w;
        cout << p / 2 << " " << p % 2 << " " << g[i] - p / 2 - p % 2 << "\n";
    }
}
