#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, w;
};
int n, m, c[N], p[30], rk;
bool vis[N];
vector<edge> v[N];
vector<int> a;
void add(int x)
{
    for (int i = 29; i >= 0; --i)
        if (x >> i & 1)
        {
            if (!p[i])
            {
                p[i] = x;
                ++rk;
                return;
            }
            x ^= p[i];
        }
}
void dfs(int x)
{
    vis[x] = 1;
    a.push_back(x);
    for (auto [y, w] : v[x])
    {
        if (!vis[y])
        {
            c[y] = c[x] ^ w;
            dfs(y);
        }
        else
            add(c[x] ^ c[y] ^ w);
    }
}
void read()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
}

const int mod = 998244353;
int main()
{
    read();
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        a.clear();
        memset(p, 0, sizeof(p));
        rk = 0;
        dfs(i);
        int mask = 0;
        for (int t : p)
            mask |= t;
        long long k = a.size();
        for (int j = 0; j < 30; ++j)
        {
            long long cnt;
            if (mask >> j & 1)
                cnt = k * (k - 1) / 2 % mod * (1LL << (rk - 1)) % mod;
            else
            {
                int t = 0;
                for (int x : a)
                    t += c[x] >> j & 1;
                cnt = t * (k - t) % mod * (1LL << rk) % mod;
            }
            ans = (ans + cnt * (1LL << j)) % mod;
        }
    }
    cout << ans;
}
