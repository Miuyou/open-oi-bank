#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 5;
const int mod = 1000000007;
int f[2][N][N];
int main()
{
    int n, m, p = 0;
    cin >> n >> m;
    f[0][0][0] = 1;
    int all = 1 << m;
    while (n--)
    {
        string s;
        cin >> s;
        int q = p ^ 1, ban = 0;
        memset(f[q], 0, sizeof f[q]);
        for (int j = 0; j < m; ++j)
            if (s[j] == '#')
                ban |= 1 << j;
        for (int a = 0; a < all; ++a)
        {
            for (int b = 0; b < all; ++b)
            {
                int bad = ban | (a << 1) | (a >> 1) | (b << 2) | (b >> 2);
                for (int c = 0; c < all; ++c)
                {
                    if (bad & c)
                        continue;
                    f[q][b][c] = (f[q][b][c] + f[p][a][b]) % mod;
                }
            }
        }
        p = q;
    }
    int ans = 0;
    for (int a = 0; a < all; ++a)
    {
        for (int b = 0; b < all; ++b)
            ans = (ans + f[p][a][b]) % mod;
    }
    cout << ans;
}
