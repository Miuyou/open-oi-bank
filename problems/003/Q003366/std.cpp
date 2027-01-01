#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[1 << 20], p[20], l[20], r[20];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> l[i] >> r[i];
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        p[y - 1] |= 1 << (x - 1);
    }
    int all = (1 << n) - 1;
    f[0] = 1;
    for (int s = 0; s < all; ++s)
    {
        if (!f[s])
            continue;
        int j = __builtin_popcount(s) + 1;
        for (int i = 0; i < n; ++i)
        {
            if ((s >> i & 1) || j < l[i] || j > r[i])
                continue;
            if ((s & p[i]) != p[i])
                continue;
            int t = s | (1 << i);
            f[t] = (f[t] + f[s]) % mod;
        }
    }
    cout << f[all];
}
