#include <bits/stdc++.h>
using namespace std;
long long f[255][255];
int main()
{
    int n, h, m;
    cin >> n >> h >> m;
    for (int i = 0; i <= h; ++i)
        f[i][0] = 1 % m;
    for (int i = 1; i <= h; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            for (int k = 0; k < j; ++k)
                f[i][j] = (f[i][j] + f[i - 1][k] * f[i - 1][j - 1 - k]) % m;
        }
    }
    cout << (f[h][n] - f[h - 1][n] + m) % m;
}
