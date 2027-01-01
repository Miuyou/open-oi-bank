#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int n, q, a[N], w[N], p[N], pr[N], tot, cnt[N], d[128];
bool vis[N];
void init(int m)
{
    for (int i = 2; i <= m; ++i)
    {
        if (!p[i])
        {
            p[i] = i;
            pr[++tot] = i;
        }
        for (int j = 1; j <= tot && pr[j] <= p[i] && pr[j] <= m / i; ++j)
            p[i * pr[j]] = pr[j];
    }
}
int main()
{
    cin >> n >> q;
    int m = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    init(m);
    long long ans = 0;
    while (q--)
    {
        int i;
        cin >> i;
        int x = a[i], k = 1;
        d[0] = 1;
        while (x > 1)
        {
            int t = p[x];
            for (int j = 0; j < k; ++j)
                d[j + k] = -t * d[j];
            k *= 2;
            while (x % t == 0)
                x /= t;
        }
        long long sum = 0;
        for (int j = 0; j < k; ++j)
        {
            int y = abs(d[j]);
            if (vis[i])
                cnt[y] -= w[i];
            sum += d[j] > 0 ? cnt[y] : -cnt[y];
            if (!vis[i])
                cnt[y] += w[i];
        }
        ans += (vis[i] ? -w[i] : w[i]) * sum;
        vis[i] ^= 1;
        cout << ans << '\n';
    }
}
