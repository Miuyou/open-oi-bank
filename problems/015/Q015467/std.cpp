#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int da[N], db[N], h[N], s[N], suf[N];
void bfs(int x, int d[])
{
    queue<int> q;
    q.push(x);
    d[x] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v : g[u])
            if (d[v] < 0)
            {
                d[v] = d[u] + 1;
                q.push(v);
            }
    }
}
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    fill(da + 1, da + n + 1, -1);
    fill(db + 1, db + n + 1, -1);
    bfs(a, da);
    bfs(b, db);
    int len = da[b];
    for (int x = 1; x <= n; ++x)
    {
        int i = (da[x] - db[x] + len) / 2;
        h[i] = max(h[i], da[x] - i);
    }
    suf[len + 1] = 2 * n;
    for (int i = len; i >= 0; --i)
    {
        s[i] = 2 * (i - h[i]);
        suf[i] = min(s[i], suf[i + 1]);
    }
    long long ans = 0;
    int pre = 0;
    for (int r = 1; r <= len; ++r)
    {
        pre = max(pre, r - s[r]);
        int l = max(pre, r - suf[r + 1]);
        ans += r - l;
    }
    cout << ans;
}
