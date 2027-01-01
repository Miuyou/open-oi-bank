#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int x[300010], y[300010], c[300010], f[300010], d[N];
long long a[N];
void bfs(int n, int s)
{
    fill(d, d + n + 1, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int w : v[u])
        {
            if (d[w] != -1)
                continue;
            d[w] = d[u] + 1;
            q.push(w);
        }
    }
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d%d", &x[i], &y[i], &c[i], &f[i]);
        v[x[i]].push_back(y[i]);
        a[x[i]] += f[i];
        a[y[i]] -= f[i];
    }
    bfs(n, s);
    int len = d[t];
    bool ok = a[s] >= 0 && a[s] + a[t] == 0;
    for (int i = 1; i <= n; ++i)
    {
        v[i].clear();
        if (i != s && i != t && a[i])
            ok = false;
    }
    for (int i = 1; i <= m; ++i)
    {
        if (f[i] > c[i])
            ok = false;
        if (f[i] && (d[x[i]] < 0 || d[y[i]] != d[x[i]] + 1))
            ok = false;
        if (f[i] < c[i])
            v[x[i]].push_back(y[i]);
        if (f[i])
            v[y[i]].push_back(x[i]);
    }
    if (!ok)
    {
        cout << "BAD";
        return 0;
    }
    bfs(n, s);
    cout << (d[t] == len ? "OPEN" : "BLOCK") << " " << d[t];
}
