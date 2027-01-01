#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2][3];
int main()
{
    int n;
    string a, b, p;
    cin >> n >> a >> b >> p;
    int l = count(p.begin(), p.end(), 'L'), r = l - 1;
    f[1][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        bool left = p[i] == 'L';
        int j = left ? --l : ++r;
        int g[2][3] = {};
        for (int u = 0; u < 2; ++u)
        {
            for (int v = 0; v < 3; ++v)
            {
                char h = u ? a[i] : '9';
                for (char d = '0'; d <= h; ++d)
                {
                    int x = u && d == a[i], y = v;
                    if ((left || v == 1) && d != b[j])
                        y = d < b[j] ? 0 : 2;
                    g[x][y] = (g[x][y] + f[u][v]) % mod;
                }
            }
        }
        memcpy(f, g, sizeof(f));
    }
    int ans = 0;
    for (int u = 0; u < 2; ++u)
    {
        for (int v = 0; v <= 1; ++v)
            ans = (ans + f[u][v]) % mod;
    }
    cout << ans;
}
