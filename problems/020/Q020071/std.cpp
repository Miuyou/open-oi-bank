#include <bits/stdc++.h>
using namespace std;
const int N = 50010, mod = 998244353;
int n, a[N], b[N];
int count_ways(int h)
{
    if (h < 0)
        return 0;
    vector<int> f(h + 1), g(h + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fill(g.begin(), g.end(), 0);
        for (int u = 0; u <= h; ++u)
        {
            for (int x : {a[i], b[i]})
            {
                int v = max(0, u + x);
                if (v <= h)
                    g[v] = (g[v] + f[u]) % mod;
            }
        }
        f.swap(g);
    }
    int ans = 0;
    for (int v : f)
        ans = (ans + v) % mod;
    return ans;
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    cout << (count_ways(k) - count_ways(k - 1) + mod) % mod << "\n";
}
