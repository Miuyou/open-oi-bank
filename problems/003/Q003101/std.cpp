#include <bits/stdc++.h>
using namespace std;
const int N = 610, mod = 1000000007;
long long f[N][N];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    n *= 2;
    for (int i = 1; i <= n + 1; ++i)
        f[i][i - 1] = 1;
    for (int len = 2; len <= n; len += 2)
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            for (int j = l + 1; j <= r; j += 2)
                if (s[l - 1] != s[j - 1])
                    f[l][r] = (f[l][r] + f[l + 1][j - 1] * f[j + 1][r]) % mod;
        }
    cout << f[1][n];
}
