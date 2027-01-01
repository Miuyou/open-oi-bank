#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
const int mod = 1000000007;
int f[N][N];
char s[N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1), p = 0;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '1')
            p = i;
        for (int j = 1; j <= i; ++j)
        {
            f[i][j] = f[i][j - 1];
            if (p > i - j)
                f[i][j] = (f[i][j] + f[i - j][min(j, i - j)]) % mod;
        }
    }
    cout << f[n][n];
}
