#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 8;
const int mod = 1000000007;
int f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    f[0] = 1;
    int all = 1 << m;
    while (n--)
    {
        int k;
        cin >> k;
        fill(g, g + all, 0);
        for (int t = 0; t < all; ++t)
        {
            if (__builtin_popcount(t) != k)
                continue;
            for (int s = 0; s < all; ++s)
                g[s ^ t] = (g[s ^ t] + f[s]) % mod;
        }
        copy(g, g + all, f);
    }
    string a;
    cin >> a;
    int ans = 0;
    for (int j = 0; j < m; ++j)
        if (a[j] == '1')
            ans |= 1 << j;
    cout << f[ans];
}
