#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[200010][3][3];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0][0][1] = f[0][1][0] = 1;
    f[1][1][2] = f[1][2][1] = 1;
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y)
            f[2][x][y] = x != y;
    for (int i = 3; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        for (int x = 0; x < 3; ++x)
            for (int y = 0; y < 3; ++y)
                for (int z = 0; z < 3; ++z)
                    f[i][x][y] = (f[i][x][y] + 1LL * f[l][x][z] * f[r][z][y]) % mod;
    }
    cout << f[n][0][k];
}
