#include <bits/stdc++.h>
using namespace std;
const int N = 240 + 10;
const int MOD = 1000000007;
long long f[N][N][2];

int main()
{
    int n;
    string s, op;
    cin >> n >> s;
    if (n > 1)
        cin >> op;
    for (int i = 1; i <= n; ++i)
        f[i][i][s[i - 1] - '0'] = 1;
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            for (int k = l; k < r; ++k)
            {
                for (int x = 0; x < 2; ++x)
                {
                    for (int y = 0; y < 2; ++y)
                    {
                        int z = x ^ y;
                        if (op[k - 1] == 'A')
                            z = x & y;
                        if (op[k - 1] == 'O')
                            z = x | y;
                        f[l][r][z] = (f[l][r][z] + f[l][k][x] * f[k + 1][r][y]) % MOD;
                    }
                }
            }
        }
    }
    cout << f[1][n][1] << '\n';
}
