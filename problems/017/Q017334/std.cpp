#include <bits/stdc++.h>
using namespace std;
long long f[2][20][11][20][2];
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    long long ans = 0;
    for (int k = 1; k <= n; ++k)
    {
        int a = 0;
        memset(f[0], 0, sizeof(f[0]));
        f[0][0][10][0][1] = 1;
        for (char ch : s)
        {
            int b = a ^ 1;
            memset(f[b], 0, sizeof(f[b]));
            for (int j = 0; j <= k; ++j)
            {
                for (int p = 0; p <= 10; ++p)
                {
                    for (int r = 0; r < k; ++r)
                    {
                        for (int t = 0; t < 2; ++t)
                        {
                            long long v = f[a][j][p][r][t];
                            if (!v)
                                continue;
                            int h = t ? ch - '0' : 9;
                            for (int d = 0; d <= h; ++d)
                            {
                                int q = (p == 10 && d == 0) ? 10 : d;
                                int u = j + (p != q);
                                if (u <= k)
                                    f[b][u][q][(r * 10 + d) % k][t && d == h] += v;
                            }
                        }
                    }
                }
            }
            a = b;
        }
        for (int p = 0; p < 10; ++p)
            ans += f[a][k][p][0][0] + f[a][k][p][0][1];
    }
    cout << ans;
}
