#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int p[N], c[N], w[N];
bool vis[N];
long long sum[N];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    long long ans = 0, ways = 1;
    for (int x = 1; x <= n; ++x)
        if (!vis[x])
        {
            vector<int> a;
            for (int y = x; !vis[y]; y = p[y])
            {
                vis[y] = true;
                a.push_back(y);
            }
            int len = a.size(), g = gcd(1LL * len, k);
            for (int i = 0; i < g; ++i)
            {
                vector<int> colors;
                for (int j = i; j < len; j += g)
                {
                    int v = a[j];
                    if (!sum[c[v]])
                        colors.push_back(c[v]);
                    sum[c[v]] += w[v];
                    ans += w[v];
                }
                long long best = 0;
                int cnt = 0;
                for (int u : colors)
                {
                    if (sum[u] > best)
                    {
                        best = sum[u];
                        cnt = 1;
                    }
                    else if (sum[u] == best)
                        ++cnt;
                    sum[u] = 0;
                }
                ans -= best;
                ways = ways * cnt % mod;
            }
        }
    cout << ans << " " << ways;
}
