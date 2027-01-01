#include <bits/stdc++.h>
using namespace std;
const int N = 80 + 10;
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
int main()
{
    int n, m, s, t, k;
    cin >> n >> m >> s >> t >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, l, r, f, a, b;
        cin >> x >> y >> l >> r >> f >> a >> b;
        add(x, y, r - f, a);
        add(y, x, f - l, b);
    }
    if (k < 0)
    {
        swap(s, t);
        k = -k;
    }
    if (send(n, s, t, k) < k)
        cout << "NO";
    else
        cout << cost;
}
