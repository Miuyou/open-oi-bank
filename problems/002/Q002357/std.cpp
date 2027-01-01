#include <bits/stdc++.h>
using namespace std;
const int N = 10010;
const int mod = 1000000007;
int f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w, k;
        cin >> w >> k;
        for (int j = 0; j <= c; ++j)
        {
            g[j] = 0;
            for (int t = 0; t <= k && t * w <= j; ++t)
                g[j] = (g[j] + f[j - t * w]) % mod;
        }
        copy(g, g + c + 1, f);
    }
    cout << f[c];
}
