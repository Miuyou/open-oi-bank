#include <bits/stdc++.h>
using namespace std;
const int N = 20;
int w[N][N];
long long f[1 << N];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    while (m--)
    {
        int u, v, x;
        cin >> u >> v >> x;
        w[u - 1][v - 1] = x;
    }
    int all = (1 << n) - 1;
    fill(f + 1, f + all + 1, LLONG_MIN);
    for (int s = 0; s < all; ++s)
        if (f[s] != LLONG_MIN)
        {
            int i = __builtin_ctz(all ^ s), t = s | (1 << i);
            f[t] = max(f[t], f[s]);
            int k = 0;
            for (int j = i + 1; j < n; ++j)
            {
                if (s >> j & 1)
                    ++k;
                else if (w[i][j])
                {
                    int u = t | (1 << j);
                    f[u] = max(f[u], f[s] + w[i][j] - 1LL * k * c);
                }
            }
        }
    cout << f[all];
}
