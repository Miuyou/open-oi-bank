#include <bits/stdc++.h>
using namespace std;
const int N = 190, M = 3010;
long long f[3][N][M];
int main()
{
    int n, k, s = 0;
    long long b;
    cin >> n >> k >> b;
    memset(f, -1, sizeof f);
    f[0][0][0] = f[2][0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, a;
        cin >> w >> a;
        s += w;
        int t = i % 3, u = (i + 2) % 3, v = (i + 1) % 3;
        for (int j = 0; j <= k; ++j)
            for (int x = 0; x <= s; ++x)
            {
                f[t][j][x] = f[u][j][x];
                if (j && x >= w && f[v][j - 1][x - w] >= 0)
                    f[t][j][x] = max(f[t][j][x], f[v][j - 1][x - w] + a);
            }
    }
    for (int x = 0; x <= s; ++x)
        if (f[n % 3][k][x] >= b)
        {
            cout << x;
            return 0;
        }
    cout << -1;
}
