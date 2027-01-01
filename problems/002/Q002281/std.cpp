#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
const int mod = 1000000007;
long long f[N];
int g[N];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    g[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        f[i] = f[i - 1] + a;
        g[i] = g[i - 1];
        if (i % 2)
            continue;
        long long t = f[i / 2] + b;
        if (t < f[i])
        {
            f[i] = t;
            g[i] = g[i / 2];
        }
        else if (t == f[i])
            g[i] = (g[i] + g[i / 2]) % mod;
    }
    cout << f[n] << " " << g[n];
}
