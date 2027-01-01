#include <bits/stdc++.h>
using namespace std;
long long f[20][105][105][2];
char s[25];
int main()
{
    int p, a, q, b;
    cin >> s >> p >> a >> q >> b;
    int n = strlen(s);
    f[0][0][0][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        int x = s[i] - '0';
        for (int u = 0; u < p; ++u)
        {
            for (int v = 0; v < q; ++v)
            {
                for (int t = 0; t < 2; ++t)
                {
                    int hi = t ? x : 9;
                    for (int d = 0; d <= hi; ++d)
                        f[i + 1][(10 * u + d) % p][(v + d) % q][t && d == x] += f[i][u][v][t];
                }
            }
        }
    }
    cout << f[n][a][b][0] + f[n][a][b][1];
}
