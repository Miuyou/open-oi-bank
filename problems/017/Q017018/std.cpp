#include <bits/stdc++.h>
using namespace std;
const int N = 4010, mod = 998244353;
int f[N], g[N];
int main()
{
    int n, d;
    cin >> n >> d;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        fill(g, g + d + 1, 0);
        int l = i == n ? 0 : 1, r = i == n ? 0 : d;
        for (int x = l; x <= r; ++x)
        {
            if (x >= a)
                g[x] = f[x - a];
            if (x + b <= d)
                g[x] = (g[x] + f[x + b]) % mod;
        }
        copy(g, g + d + 1, f);
    }
    cout << f[0];
}
