#include <bits/stdc++.h>
using namespace std;
const int N = 360, mod = 1000000007;
long long s[N], f[N][N], c[N][N];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    c[0][0] = f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
        for (int j = 1; j <= i && j <= k; ++j)
            for (int x = i - 1; x >= j - 1; --x)
            {
                if (s[i] - s[x] > m)
                    break;
                f[i][j] = (f[i][j] + f[x][j - 1] * c[i - j][i - x - 1]) % mod;
            }
    }
    cout << f[n][k];
}
