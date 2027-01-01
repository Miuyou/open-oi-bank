#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const int mod = 1000000007;
const int inf = 1000000000;
int f[N], g[N];
int main()
{
    int n, l;
    cin >> n >> l;
    for (int j = 1; j <= l; ++j)
        f[j] = inf;
    g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        for (int j = w; j <= l; ++j)
        {
            if (f[j - w] + 1 < f[j])
            {
                f[j] = f[j - w] + 1;
                g[j] = g[j - w];
            }
            else if (f[j - w] + 1 == f[j])
                g[j] = (g[j] + g[j - w]) % mod;
        }
    }
    if (f[l] == inf)
        cout << "-1 0";
    else
        cout << f[l] << " " << g[l];
}
