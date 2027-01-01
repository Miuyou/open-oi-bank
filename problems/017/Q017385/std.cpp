#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
const int N = 200010;
int p[N], dis[N];
vector<int> g[N];
long long f[N];
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        if (p[i])
        {
            g[i].push_back(p[i]);
            g[p[i]].push_back(i);
        }
        dis[i] = -1;
    }
    queue<int> q;
    while (m--)
    {
        int x;
        cin >> x;
        dis[x] = 0;
        q.push(x);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : g[x])
            if (dis[y] < 0)
            {
                dis[y] = dis[x] + 1;
                q.push(y);
            }
    }
    for (int x = n; x >= 1; --x)
    {
        if (dis[x] <= d)
            continue;
        int cnt = 0;
        for (int y : g[x])
            if (y != p[x])
            {
                ++cnt;
                f[x] += f[y];
            }
        if (!cnt)
            f[x] = 1;
        else
            f[x] = f[x] % mod * power(cnt, mod - 2) % mod;
    }
    cout << f[1];
}
