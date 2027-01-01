#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[3005][3005];
char s[3005];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = 1; i <= n; ++i)
        f[i][i] = 1;
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long x = f[l + 1][r] + f[l][r - 1] - f[l + 1][r - 1];
            if (s[l] == s[r])
                x += 1 + f[l + 1][r - 1];
            f[l][r] = (x + mod) % mod;
        }
    }
    cout << f[1][n];
}
