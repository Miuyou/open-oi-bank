#include <bits/stdc++.h>
using namespace std;
const int N = 610;
const int M = 5010;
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
int nxt[N], pos[M];
void link(int x, int y, char c)
{
    bound(x, y, c == '0', c != '1');
}
int main()
{
    int n, m, k;
    string a, b;
    cin >> n >> m >> k >> a >> b;
    int s = 2 * n + 1, t = s + 1;
    for (int i = 1; i <= n; ++i)
    {
        link(s, i, b[i - 1]);
        link(i + n, t, a[i - 1]);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        pos[i] = bound(x, y + n, 0, 1);
    }
    bound(t, s, n - k, n - k);
    if (lack(t))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= m; ++i)
    {
        int j = pos[i];
        if (e[j ^ 1].w)
            nxt[e[j ^ 1].y] = e[j].y - n;
    }
    cout << "YES\n";
    for (int i = 1; i <= n; ++i)
        cout << nxt[i] << (i == n ? '\n' : ' ');
}
