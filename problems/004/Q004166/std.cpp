#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
const int M = 3000 + 10;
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
int odd[M];
void put(int x, int y, long long c, int p)
{
    bal[x] -= p;
    bal[y] += p;
    add(x, y, (c - p) / 2);
}
int main()
{
    int n, m;
    cin >> n >> m;
    long long lim = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c;
        cin >> x >> y >> c >> odd[i];
        lim += c;
        put(x, y, c, odd[i]);
    }
    int p = (-bal[1]) % 2;
    put(n, 1, lim, p);
    for (int i = 1; i <= n; ++i)
    {
        if (bal[i] % 2)
        {
            cout << "NO";
            return 0;
        }
        bal[i] /= 2;
    }
    if (lack(n))
    {
        cout << "NO";
        return 0;
    }
    long long sent = e[2 * m + 1].w;
    for (int i = 2 * m; i < (int)e.size(); ++i)
        e[i].w = 0;
    sent += flow(n + 2, 1, n);
    cout << p + 2 * sent << "\n";
    for (int i = 1; i <= m; ++i)
        cout << odd[i] + 2 * e[2 * i - 1].w << (i == m ? '\n' : ' ');
}
