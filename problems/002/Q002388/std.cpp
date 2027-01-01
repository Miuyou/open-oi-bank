#include <bits/stdc++.h>
using namespace std;
const int N = 410;
char s[N];
int f[N][N], same[N][N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    for (int i = n; i >= 1; --i)
    {
        for (int j = n; j > i; --j)
        {
            if (s[i] == s[j])
                same[i][j] = same[i + 1][j + 1] + 1;
        }
    }
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = len;
            for (int p = 1; p < len; ++p)
            {
                int k = l + p - 1;
                f[l][r] = min(f[l][r], f[l][k] + f[k + 1][r]);
                if (len % p || same[l][l + p] < len - p)
                    continue;
                int cnt = len / p;
                int d = 1 + (cnt >= 10) + (cnt >= 100);
                f[l][r] = min(f[l][r], f[l][k] + d + 2);
            }
        }
    }
    cout << f[1][n];
}
