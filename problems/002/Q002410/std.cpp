#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const int mod = 1000000007;
int a[N], b[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    int t = 1, s = 0, f = 0;
    g[b[1]] = 1;
    for (int i = 1; i <= n; ++i)
    {
        s = ((s + a[i]) % m + m) % m;
        f = (t - g[s] + mod) % mod;
        if (i < n)
        {
            int k = (s + b[i + 1]) % m;
            g[k] = (g[k] + f) % mod;
            t = (t + f) % mod;
        }
    }
    cout << f;
}
