#include <bits/stdc++.h>
using namespace std;
const int N = 250;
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
bool path(int n, int s, int t)
{
    fill(d, d + n + 1, INF);
    d[s] = 0;
    for (int k = 1; k < n; ++k)
    {
        bool change = false;
        for (int x = 1; x <= n; ++x)
        {
            if (d[x] == INF)
                continue;
            for (int i : v[x])
            {
                int y = e[i].y;
                if (e[i].w && d[y] > d[x] + e[i].c)
                {
                    d[y] = d[x] + e[i].c;
                    pre[y] = i;
                    change = true;
                }
            }
        }
        if (!change)
            break;
    }
    return d[t] != INF;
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
        cost += z * d[t];
        sent += z;
    }
    return sent;
}
int a[N], id[N], ans[N], nxt[N];
int main()
{
    int n, k;
    cin >> n >> k;
    int s = 2 * n + 1, t = s + 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> a[i] >> w;
        id[i] = add(s, i, 1, 0);
        add(i, i + n, 1, -w);
        add(i + n, t, 1, 0);
        for (int j = 1; j < i; ++j)
        {
            if (a[j] < a[i])
                add(j + n, i, 1, 0);
        }
    }
    add(s, t, k, 0);
    send(t, s, t, k);
    for (int j = 0; j < (int)e.size(); j += 2)
    {
        int x = e[j ^ 1].y, y = e[j].y;
        if (x > n && x <= 2 * n && y <= n && e[j ^ 1].w)
            nxt[x - n] = y;
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (e[id[i] ^ 1].w)
        {
            ++cnt;
            for (int j = i; j; j = nxt[j])
                ans[j] = cnt;
        }
    }
    cout << -cost << "\n";
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
