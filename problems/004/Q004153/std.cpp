#include <bits/stdc++.h>
using namespace std;
const int N = 100 + 10;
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
vector<int> ans;
int main()
{
    int n, m;
    string a, b;
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w, c;
        cin >> x >> y >> w >> c;
        add(x, y, w, c);
    }
    int s = n + 1, t = n + 2, k = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i - 1] > b[i - 1])
        {
            ++k;
            add(s, i, 1, 0);
        }
        if (a[i - 1] < b[i - 1])
            add(i, t, 1, 0);
    }
    if (send(t, s, t, k) != k)
    {
        cout << "NO";
        return 0;
    }
    while (a != b)
    {
        for (int i = 0; i < 2 * m; i += 2)
        {
            int x = e[i ^ 1].y, y = e[i].y;
            if (e[i ^ 1].w && a[x - 1] == '1' && a[y - 1] == '0')
            {
                swap(a[x - 1], a[y - 1]);
                --e[i ^ 1].w;
                ans.push_back(i / 2 + 1);
                break;
            }
        }
    }
    cout << cost << " " << ans.size() << "\n";
    for (int i : ans)
        cout << i << " ";
}
