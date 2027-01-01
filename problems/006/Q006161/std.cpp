#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int p[N], cnt, m, mu[N], vis[N];
void init()
{
    mu[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!vis[i])
        {
            p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            vis[t] = 1;
            if (i % p[j] == 0)
                break;
            mu[t] = -mu[i];
        }
    }
}
int c[N];
void read()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        m = max(m, x);
    }
    init();
    for (int i = 1; i <= m; ++i)
        for (int j = i + i; j <= m; j += i)
            c[i] += c[j];
}
int main()
{
    read();
    for (int k = 1; k <= 7; ++k)
    {
        __int128 ans = 0;
        for (int i = 1; i <= m; ++i)
            if (mu[i] && c[i] >= k)
            {
                __int128 t = 1;
                for (int j = 1; j <= k; ++j)
                    t = t * (c[i] - j + 1) / j;
                ans += mu[i] * t;
            }
        if (ans)
        {
            cout << k;
            return 0;
        }
    }
    cout << -1;
}
