#include <bits/stdc++.h>
using namespace std;
const int N = 3600 + 10;
const int C = 200000000;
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
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int s = n + m + 5, t = n + m + 6;
    for (int i = 1; i <= n + m; ++i)
    {
        int x, y, c;
        cin >> x >> y >> c;
        if (i <= n)
            add(s, i, c, 0);
        else
            add(i, t, c, 0);
        for (int j = 0; j < 4; ++j)
        {
            int z = (j & 1 ? x : -x) + (j & 2 ? y : -y);
            if (i <= n)
                add(i, n + m + j + 1, k, C - z);
            else
                add(n + m + j + 1, i, k, C + z);
        }
    }
    if (send(t, s, t, k) < k)
        cout << "NO";
    else
        cout << 2LL * C * k - cost;
}
