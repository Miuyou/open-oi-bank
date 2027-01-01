#include <bits/stdc++.h>
using namespace std;
char s[25];
long long f[20][165][2];
int main()
{
    int k;
    cin >> s >> k;
    int n = strlen(s);
    f[0][81][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        int x = s[i] - '0', w = (n - i) % 2 ? 1 : -1;
        int lim = 9 * ((i + 1) / 2);
        for (int j = 81 - lim; j <= 81 + lim; ++j)
        {
            for (int t = 0; t < 2; ++t)
            {
                if (!f[i][j][t])
                    continue;
                int hi = t ? x : 9;
                for (int d = 0; d <= hi; ++d)
                    f[i + 1][j + w * d][t && d == x] += f[i][j][t];
            }
        }
    }
    cout << f[n][k + 81][0] + f[n][k + 81][1];
}
