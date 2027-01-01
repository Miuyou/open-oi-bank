#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[110][510];
int main()
{
    int n, k, m, r;
    cin >> n >> k >> m >> r;
    for (int j = 0; j <= k; ++j)
        fill(f[j], f[j] + m, -inf);
    f[0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, w;
        cin >> a >> w;
        a %= m;
        for (int j = min(i, k); j >= 1; --j)
        {
            int d = j % 2 ? a : (m - a) % m;
            for (int x = 0; x < m; ++x)
            {
                if (f[j - 1][x] == -inf)
                    continue;
                int y = (x + d) % m;
                f[j][y] = max(f[j][y], f[j - 1][x] + w);
            }
        }
    }
    if (f[k][r] == -inf)
        cout << "NONE";
    else
        cout << f[k][r];
}
