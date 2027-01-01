#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int d[N][N];
char s[N];
int main()
{
    int n, m, h, w, ans = 0;
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%s", s + 1);
        for (int j = 1; j <= m; ++j)
        {
            d[i][j] ^= d[i - 1][j] ^ d[i][j - 1] ^ d[i - 1][j - 1];
            if (d[i][j] == s[j] - '0')
                continue;
            if (i + h - 1 > n || j + w - 1 > m)
            {
                cout << -1;
                return 0;
            }
            ans++;
            d[i][j] ^= 1;
            d[i + h][j] ^= 1;
            d[i][j + w] ^= 1;
            d[i + h][j + w] ^= 1;
        }
    }
    cout << ans;
}
