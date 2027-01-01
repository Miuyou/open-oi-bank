#include <bits/stdc++.h>
using namespace std;
const int N = 500 + 10;
const int M = 4000 + 10;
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
int pos[M];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    int s = n + m + 1, t = s + 1;
    for (int i = 1; i <= n; ++i)
    {
        int p, l, r;
        cin >> p >> l >> r;
        bound(p ? p : s, i, l, r);
    }
    for (int i = 1; i <= m; ++i)
    {
        int p, l, r;
        cin >> p >> l >> r;
        bound(n + i, p ? n + p : t, l, r);
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        cin >> x >> y;
        pos[i] = add(x, n + y, 1);
    }
    int id = add(t, s, q);
    if (lack(t))
    {
        cout << "NO";
        return 0;
    }
    long long f = e[id ^ 1].w;
    for (int i = id; i < (int)e.size(); ++i)
        e[i].w = 0;
    f -= flow(t + 2, t, s);
    cout << f << "\n";
    for (int i = 1; i <= q; ++i)
    {
        if (e[pos[i] ^ 1].w)
            cout << i << " ";
    }
}
