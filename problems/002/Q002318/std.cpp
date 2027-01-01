#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int mod = 1000000007;
int f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    f[1][1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
        {
            char c = s[j - 1];
            if (c == '#')
                f[i][j] = 0;
            if (j < m && (c == '.' || c == 'R'))
                f[i][j + 1] = (f[i][j + 1] + f[i][j]) % mod;
            if (i < n && (c == '.' || c == 'D'))
                f[i + 1][j] = (f[i + 1][j] + f[i][j]) % mod;
        }
    }
    cout << f[n][m];
}
