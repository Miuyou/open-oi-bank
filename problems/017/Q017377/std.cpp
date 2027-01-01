#include <bits/stdc++.h>
using namespace std;
int a[16], b[16][16];
long long f[1 << 16];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
            cin >> b[i][j];
    }
    int all = (1 << n) - 1;
    for (int s = 1; s <= all; ++s)
    {
        long long p = 1LL << __builtin_popcount(s);
        f[s] = LLONG_MAX;
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
            {
                int x = s ^ (1 << i);
                f[s] = min(f[s], p * a[i] + 2 * f[x]);
                for (int j = i + 1; j < n; ++j)
                    if (s >> j & 1)
                    {
                        int y = s ^ (1 << j);
                        f[s] = min(f[s], 2 * p * b[i][j] + f[x] + f[y]);
                    }
            }
    }
    cout << f[all];
}
