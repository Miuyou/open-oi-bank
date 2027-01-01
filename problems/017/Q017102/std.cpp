#include <bits/stdc++.h>
using namespace std;
const int N = 110, mod = 1000000007;
int f[N], g[N], h[10][N];
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    f[0] = 1;
    while (n--)
    {
        char ch;
        cin >> ch;
        int x = ch - '0';
        copy(f, f + m, g);
        for (int j = 0; j < m; ++j)
        {
            int t = (j + x) % m;
            int v = (f[j] - h[x][j] + mod) % mod;
            g[t] = (g[t] + v) % mod;
            h[x][j] = f[j];
        }
        copy(g, g + m, f);
    }
    cout << (f[r] + mod - (r == 0)) % mod;
}
