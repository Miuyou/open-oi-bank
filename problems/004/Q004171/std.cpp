#include <bits/stdc++.h>
using namespace std;
const int N = 6000 + 10;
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
struct Trip
{
    int x, y, l, r, c, w;
};
Trip a[N];
int fee[N], off[N];
vector<int> tim[N];
int id(int x, int t)
{
    return off[x] + (lower_bound(tim[x].begin(), tim[x].end(), t) - tim[x].begin());
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> fee[i];
    tim[1].push_back(0);
    for (int i = 1; i <= m; ++i)
    {
        Trip &b = a[i];
        cin >> b.x >> b.y >> b.l >> b.r >> b.c >> b.w;
        tim[b.x].push_back(b.l);
        tim[b.y].push_back(b.r);
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        vector<int> &t = tim[i];
        sort(t.begin(), t.end());
        t.erase(unique(t.begin(), t.end()), t.end());
        off[i] = cnt + 1;
        cnt += t.size();
        for (int j = 1; j < (int)t.size(); ++j)
        {
            add(off[i] + j - 1, off[i] + j, k, 1LL * (t[j] - t[j - 1]) * fee[i]);
        }
    }
    int dst = cnt + 1;
    for (int x = off[n]; x <= cnt; ++x)
        add(x, dst, k, 0);
    for (int i = 1; i <= m; ++i)
    {
        Trip b = a[i];
        add(id(b.x, b.l), id(b.y, b.r), b.c, b.w);
    }
    if (send(dst, 1, dst, k) < k)
        cout << "NO";
    else
        cout << cost;
}
