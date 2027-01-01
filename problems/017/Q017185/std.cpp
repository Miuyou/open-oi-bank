#include <bits/stdc++.h>
using namespace std;
const int N = 230;
const long long inf = 1LL << 60;
int w[3], t[3][3];
bool p[N][N][3];
long long f[N][3];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c;
        p[i][i][c] = true;
    }
    for (int &x : w)
        cin >> x;
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y)
            cin >> t[x][y];
    for (int d = 1; d < n; ++d)
        for (int l = 1, r = 1 + d; r <= n; ++l, ++r)
            for (int k = l; k < r; ++k)
                for (int x = 0; x < 3; ++x)
                    for (int y = 0; y < 3; ++y)
                        if (p[l][k][x] && p[k + 1][r][y] && t[x][y] >= 0)
                            p[l][r][t[x][y]] = true;
    for (int r = 1; r <= n; ++r)
    {
        fill(f[r], f[r] + 3, -inf);
        for (int l = 1; l <= r; ++l)
            for (int c = 0; c < 3; ++c)
            {
                if (!p[l][r][c])
                    continue;
                if (l == 1)
                    f[r][c] = max(f[r][c], 1LL * w[c]);
                for (int x = 0; x < 3; ++x)
                    if (l > 1 && x != c && f[l - 1][x] != -inf)
                        f[r][c] = max(f[r][c], f[l - 1][x] + w[c]);
            }
    }
    long long ans = *max_element(f[n], f[n] + 3);
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
