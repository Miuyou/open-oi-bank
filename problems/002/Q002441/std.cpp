#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int ways[2][205];
bool ok[2][205];

int main()
{
    int n;
    string p;
    cin >> n >> p;
    int m = p.size(), cnt = 0, ans = 0;
    while (n--)
    {
        string s;
        cin >> s;
        if (s[0] == '.' && p[0] != '.')
            continue;
        ways[0][0] = ok[0][0] = 1;
        for (int j = 1; j <= m; ++j)
        {
            ok[0][j] = p[j - 1] == '*' && ok[0][j - 1];
            ways[0][j] = ok[0][j];
        }
        int u = 0;
        for (char c : s)
        {
            int v = u;
            u ^= 1;
            ways[u][0] = ok[u][0] = 0;
            for (int j = 1; j <= m; ++j)
            {
                char t = p[j - 1];
                if (t == '*')
                {
                    ways[u][j] = (ways[u][j - 1] + ways[v][j]) % mod;
                    ok[u][j] = ok[u][j - 1] || ok[v][j];
                }
                else if (t == '?' || t == c)
                {
                    ways[u][j] = ways[v][j - 1];
                    ok[u][j] = ok[v][j - 1];
                }
                else
                    ways[u][j] = ok[u][j] = 0;
            }
        }
        cnt += ok[u][m];
        ans = (ans + ways[u][m]) % mod;
    }
    cout << cnt << ' ' << ans;
}
