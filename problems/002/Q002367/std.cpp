#include <bits/stdc++.h>
using namespace std;
const int N = 30010;
long long f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int p, v, k, b;
        cin >> p >> v >> k >> b;
        if (b > c)
            continue;
        k = min(k, (c - b) / p);
        for (int j = b; j <= c; ++j)
            g[j] = f[j - b];
        for (int t = 1; k; t *= 2)
        {
            int x = min(k, t);
            k -= x;
            for (int j = c; j >= b + x * p; --j)
                g[j] = max(g[j], g[j - x * p] + 1LL * x * v);
        }
        for (int j = b; j <= c; ++j)
            f[j] = max(f[j], g[j]);
    }
    cout << f[c];
}
