#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 11;
const int mod = 1000000007;
char a[105][15];
int f[2][N];
int main()
{
    int n, m, u = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    f[0][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            int v = u ^ 1;
            fill(f[v], f[v] + (2 << m), 0);
            for (int s = 0; s < (2 << m); ++s)
            {
                if (!f[u][s])
                    continue;
                int x = s >> j & 1, y = s >> m;
                int t = s ^ (x << j) ^ (y << m);
                int need = (a[i][j] == '.' ? 2 : 0) - x - y;
                for (int r = 0; r <= 1 && j + r < m; ++r)
                {
                    int d = need - r;
                    if (d < 0 || d > 1 || i + d >= n)
                        continue;
                    int z = t | (d << j) | (r << m);
                    f[v][z] = (f[v][z] + f[u][s]) % mod;
                }
            }
            u = v;
        }
    }
    cout << f[u][0];
}
