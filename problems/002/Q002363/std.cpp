#include <bits/stdc++.h>
using namespace std;
const int N = 5005;
const int mod = 1000000007;
int f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int b, w, k;
        cin >> b >> w >> k;
        copy(f, f + c + 1, g);
        for (int t = 1; t <= k && 1LL * t * w <= c; ++t)
        {
            for (int j = t * w; j <= c; ++j)
            {
                g[j] = (g[j] + 1LL * f[j - t * w] * (b - t + 1)) % mod;
            }
        }
        copy(g, g + c + 1, f);
    }
    cout << f[c];
}
