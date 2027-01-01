#include <bits/stdc++.h>
using namespace std;
const int N = 50, mod = 1000000007;
int f[N + 1][N + 1][N * N + 1];
int main()
{
    int h, w;
    cin >> h >> w;
    for (int i = 0; i <= h; ++i)
        for (int j = 0; j <= w; ++j)
            f[i][j][0] = 1;
    for (int i = 1; i <= h; ++i)
    {
        for (int j = 1; j <= w; ++j)
        {
            for (int s = 1; s <= i * j; ++s)
            {
                f[i][j][s] = f[i][j - 1][s];
                if (s >= j)
                    f[i][j][s] = (f[i][j][s] + f[i - 1][j][s - j]) % mod;
            }
        }
    }
    int t = min(h, w);
    for (int s = 0; s <= h * w; ++s)
    {
        int a = f[h][w][s];
        cout << a << " " << (a - f[t][t][s] + mod) % mod << "\n";
    }
}
