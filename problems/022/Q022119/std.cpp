#include <bits/stdc++.h>
using namespace std;
const int N = 610, M = 110, mod = 998244353;
int f[2][N][M];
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
    f[0][0][0] = 1;
    for (int i = 0; i < n; ++i)
    {
        int t = i % 2;
        for (int a = 0; a <= i + 1; ++a)
            fill(f[t ^ 1][a], f[t ^ 1][a] + k + 1, 0);
        for (int a = 0; a <= i; ++a)
        {
            for (int b = 0; b <= k; ++b)
            {
                int v = f[t][a][b];
                if (!v)
                    continue;
                if (s[i] == 'A' || s[i] == '?')
                    add(f[t ^ 1][a + 1][b], v);
                if ((s[i] == 'B' || s[i] == '?') && a + b <= k)
                    add(f[t ^ 1][a][a + b], v);
                if (s[i] == 'C' || s[i] == '?')
                    add(f[t ^ 1][a][b], v);
            }
        }
    }
    int ans = 0;
    for (int i = 0; i <= n; ++i)
        add(ans, f[n % 2][i][k]);
    cout << ans;
}
