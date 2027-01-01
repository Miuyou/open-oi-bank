#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int mod = 1000000007;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int dis[N], f[N];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    sieve(n);
    int lim = 1;
    while (lim <= x / 10)
        lim *= 10;
    if (bad[x] || bad[y] || y < lim || y >= lim * 10)
    {
        cout << "-1 0";
        return 0;
    }
    memset(dis, -1, sizeof dis);
    queue<int> q;
    dis[x] = 0;
    f[x] = 1;
    q.push(x);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int w = 1; w <= lim; w *= 10)
        {
            int a = u / w % 10;
            for (int b = 0; b <= 9; ++b)
            {
                int v = u + (b - a) * w;
                if (v == u || v < lim || v > n || bad[v])
                    continue;
                if (dis[v] == -1)
                {
                    dis[v] = dis[u] + 1;
                    q.push(v);
                }
                if (dis[v] == dis[u] + 1)
                {
                    f[v] += f[u];
                    if (f[v] >= mod)
                        f[v] -= mod;
                }
            }
        }
    }
    cout << dis[y] << ' ' << f[y];
}
