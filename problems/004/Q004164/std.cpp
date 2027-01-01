#include <bits/stdc++.h>
using namespace std;
const int N = 200 + 10;
const int M = 500 + 10;
const long long INF = 1LL << 60;
struct Edge
{
    int y, w;
    long long c;
};
vector<Edge> e;
vector<int> v[N];
long long d[N];
int pre[N];
int add(int x, int y, int w, long long c)
{
    int i = e.size();
    e.push_back({y, w, c});
    e.push_back({x, 0, -c});
    v[x].push_back(i);
    v[y].push_back(i + 1);
    return i;
}
long long h[N];
struct State
{
    int x;
    long long w;
    bool operator<(const State &b) const
    {
        return w > b.w;
    }
};
bool path(int n, int s, int t)
{
    priority_queue<State> q;
    fill(d, d + n + 1, INF);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        State p = q.top();
        q.pop();
        int x = p.x;
        if (d[x] != p.w)
            continue;
        for (int i : v[x])
        {
            int y = e[i].y;
            long long z = d[x] + e[i].c + h[x] - h[y];
            if (e[i].w && d[y] > z)
            {
                pre[y] = i;
                d[y] = z;
                q.push({y, z});
            }
        }
    }
    if (d[t] == INF)
        return false;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] != INF)
            h[i] += d[i];
    }
    return true;
}
int augment(int s, int t, int lim)
{
    for (int x = t; x != s; x = e[pre[x] ^ 1].y)
        lim = min(lim, e[pre[x]].w);
    for (int x = t; x != s; x = e[pre[x] ^ 1].y)
    {
        e[pre[x]].w -= lim;
        e[pre[x] ^ 1].w += lim;
    }
    return lim;
}
long long cost;
int send(int n, int s, int t, int lim)
{
    int sent = 0;
    while (sent < lim && path(n, s, t))
    {
        int z = augment(s, t, lim - sent);
        cost += z * (h[t] - h[s]);
        sent += z;
    }
    return sent;
}
int bal[N];
int bound(int x, int y, int l, int r, long long c)
{
    int f = c >= 0 ? l : r;
    bal[x] -= f;
    bal[y] += f;
    cost += f * c;
    if (c >= 0)
        return add(x, y, r - l, c);
    return add(y, x, r - l, -c);
}
bool solve(int n)
{
    int s = n + 1, t = n + 2, need = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (bal[i] > 0)
        {
            need += bal[i];
            add(s, i, bal[i], 0);
        }
        if (bal[i] < 0)
            add(i, t, -bal[i], 0);
    }
    return send(t, s, t, need) == need;
}
int pos[M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        bound(i, i + 1, l, r, 0);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        pos[i] = bound(y + 1, x, 0, 1, 1LL * w * (m + 1) + 1);
    }
    if (!solve(n + 1))
    {
        cout << "NO";
        return 0;
    }
    cout << cost / (m + 1) << " " << cost % (m + 1) << "\n";
    for (int i = 1; i <= m; ++i)
    {
        if (e[pos[i] ^ 1].w)
            cout << i << " ";
    }
}
