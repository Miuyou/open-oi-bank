#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
struct Race
{
    long long a[3005], b[3005], s[3005];
    void calc(int d)
    {
        vector<long long> f(d), g(d);
        f[0] = s[0] = 1;
        for (int i = 1; i <= d; ++i)
        {
            fill(g.begin(), g.end(), 0);
            for (int j = 0; j < d; ++j)
            {
                long long x = f[j] * ((mod + 1) / 2) % mod;
                for (int k = j + 1; k <= j + 2; ++k)
                {
                    if (k < d)
                        g[k] = (g[k] + x) % mod;
                    else if (k == d)
                        a[i] = (a[i] + x) % mod;
                    else
                        b[i] = (b[i] + x) % mod;
                }
            }
            s[i] = (s[i - 1] - a[i] - b[i] + 2LL * mod) % mod;
            f.swap(g);
        }
    }
} x, y;
int main()
{
    int n, m;
    cin >> n >> m;
    x.calc(n);
    y.calc(m);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + (x.a[i] + x.b[i]) * y.s[i] + x.a[i] * y.b[i]) % mod;
    cout << ans;
}
