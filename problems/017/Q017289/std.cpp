#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int f[N][N], g[N][N], h[N][N];
char s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (s[j] != '#')
                f[i][j] = min({f[i - 1][j], f[i][j - 1], f[i - 1][j - 1]}) + 1;
            if (s[j] != 'A')
                g[i][j] = min({g[i - 1][j], g[i][j - 1], g[i - 1][j - 1]}) + 1;
            if (s[j] != 'B')
                h[i][j] = min({h[i - 1][j], h[i][j - 1], h[i - 1][j - 1]}) + 1;
            ans += max(0, f[i][j] - max(g[i][j], h[i][j]));
        }
    }
    cout << ans;
}
