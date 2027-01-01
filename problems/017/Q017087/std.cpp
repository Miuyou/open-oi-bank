#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[3010][1510];
char s[3010];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    if (k % 2)
    {
        cout << 0;
        return 0;
    }
    k /= 2;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j <= k; ++j)
        {
            f[i][j] = f[i - 1][j];
            for (int d = 2; d <= 3; ++d)
                if (i >= d && j && s[i - d + 1] != s[i])
                    f[i][j] = (f[i][j] + f[i - d][j - 1]) % mod;
        }
    cout << f[n][k];
}
