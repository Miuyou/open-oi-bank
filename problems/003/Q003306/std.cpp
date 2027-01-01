#include <bits/stdc++.h>
using namespace std;
const int N = 305;
const int mod = 1000000007;
int f[N][N][3], h[N][N][3];
char s[N], col[] = "RGB";
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = 1; i < n; ++i)
    {
        for (int c = 0; c < 3; ++c)
            h[i][i + 1][c] = 1;
    }
    for (int len = 3; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            for (int k = l + 1; k < r; ++k)
            {
                for (int c = 0; c < 3; ++c)
                {
                    if (s[l] == col[c] || s[k] == col[c] || s[r] == col[c])
                        continue;
                    f[l][r][c] = (f[l][r][c] + 1LL * h[l][k][c] * h[k][r][c]) % mod;
                }
            }
            for (int c = 0; c < 3; ++c)
                h[l][r][c] = (f[l][r][(c + 1) % 3] + f[l][r][(c + 2) % 3]) % mod;
        }
    }
    int ans = 0;
    for (int c = 0; c < 3; ++c)
        ans = (ans + f[1][n][c]) % mod;
    cout << ans;
}
