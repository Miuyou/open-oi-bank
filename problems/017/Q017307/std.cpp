#include <bits/stdc++.h>
using namespace std;
int a[18], c[18][18], f[1 << 18];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        for (int i = 0; i < n; ++i)
        {
            cin >> a[i];
            --a[i];
            for (int j = 0; j < i; ++j)
                ++c[a[i]][a[j]];
        }
    }
    int all = (1 << n) - 1;
    for (int s = 1; s <= all; ++s)
    {
        f[s] = INT_MAX;
        for (int j = 0; j < n; ++j)
            if (s >> j & 1)
            {
                int t = s ^ (1 << j), v = f[t];
                for (int i = 0; i < n; ++i)
                    if (t >> i & 1)
                        v += c[i][j];
                f[s] = min(f[s], v);
            }
    }
    cout << f[all];
}
