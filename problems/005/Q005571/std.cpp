#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
int n, m, a[N], b[N];
long long f[N], g[N];
vector<int> v[N];
void bfs(int s, int d[], long long cnt[])
{
    fill(d + 1, d + n + 1, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    cnt[s] = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
        {
            if (d[y] < 0)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
            if (d[y] == d[x] + 1)
                cnt[y] = (cnt[y] + cnt[x]) % mod;
        }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    bfs(1, a, f);
    bfs(n, b, g);
    long long ans = 0;
    for (int x = 1; x <= n; ++x)
        if (a[x] >= 0)
            for (int y : v[x])
                if (a[x] == a[y] && a[x] + b[y] == a[n])
                    ans = (ans + f[x] * g[y]) % mod;
    cout << ans;
}
