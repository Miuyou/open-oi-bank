#include <bits/stdc++.h>
using namespace std;
const int N = 125;
int g[N][N], vis[8192];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    s = " " + s;
    int tot = 0, ans = 0;
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            ++tot;
            for (int i = l; i < r; ++i)
            {
                for (int j = i + 1; j <= r; ++j)
                {
                    if (s[i] != s[j])
                        continue;
                    int x = g[l][i - 1] ^ g[i + 1][j - 1] ^ g[j + 1][r];
                    vis[x] = tot;
                    if (len == n && !x)
                        ++ans;
                }
            }
            while (vis[g[l][r]] == tot)
                ++g[l][r];
        }
    }
    cout << ans;
}
