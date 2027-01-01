#include <bits/stdc++.h>
using namespace std;
const int N = 18;
const long long inf = 1LL << 60;
int c[N][N];
long long f[1 << N][N];
int main()
{
    int n, s, t;
    cin >> n >> s >> t;
    --s;
    --t;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> c[i][j];
    int all = (1 << n) - 1;
    for (int i = 0; i <= all; ++i)
        fill(f[i], f[i] + n, inf);
    f[1 << s][s] = 0;
    for (int mask = 1; mask < all; ++mask)
    {
        for (int x = 0; x < n; ++x)
        {
            if (f[mask][x] == inf)
                continue;
            for (int y = 0; y < n; ++y)
            {
                if ((mask >> y & 1) || c[x][y] < 0)
                    continue;
                int z = mask | (1 << y);
                f[z][y] = min(f[z][y], f[mask][x] + c[x][y]);
            }
        }
    }
    if (f[all][t] == inf)
        cout << -1;
    else
        cout << f[all][t];
}
