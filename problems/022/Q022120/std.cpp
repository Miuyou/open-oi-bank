#include <bits/stdc++.h>
using namespace std;
const int M = 45, mod = 998244353;
int f[2][M][M][M];
void add(int &x, int y)
{
    x += y;
    if (x >= mod)
        x -= mod;
}
int main()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    int u = k + 1;
    f[0][0][0][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        int t = i % 2;
        for (int a = 0; a <= u; ++a)
            for (int b = 0; b <= u; ++b)
                fill(f[t ^ 1][a][b], f[t ^ 1][a][b] + k + 1, 0);
        for (int a = 0; a <= u; ++a)
        {
            for (int b = 0; b <= u; ++b)
            {
                for (int d = 0; d <= k; ++d)
                {
                    int v = f[t][a][b][d];
                    if (!v)
                        continue;
                    if (s[i] == 'A' || s[i] == '?')
                        add(f[t ^ 1][min(u, a + 1)][b][d], v);
                    if (s[i] == 'B' || s[i] == '?')
                        add(f[t ^ 1][a][min(u, b + a)][d], v);
                    if ((s[i] == 'C' || s[i] == '?') && b + d <= k)
                        add(f[t ^ 1][a][b][b + d], v);
                }
            }
        }
    }
    int ans = 0;
    for (int a = 0; a <= u; ++a)
        for (int b = 0; b <= u; ++b)
            add(ans, f[n % 2][a][b][k]);
    cout << ans;
}
