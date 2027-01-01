#include <bits/stdc++.h>
using namespace std;
char s[25];
long long f[20][170][2];
int main()
{
    int k;
    cin >> s >> k;
    int n = strlen(s);
    f[0][0][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        int a = s[i] - '0';
        for (int j = 0; j <= k; ++j)
        {
            for (int t = 0; t < 2; ++t)
            {
                int hi = t ? a : 9;
                for (int d = 0; d <= hi && j + d <= k; ++d)
                    f[i + 1][j + d][t && d == a] += f[i][j][t];
            }
        }
    }
    cout << f[n][k][0] + f[n][k][1];
}
