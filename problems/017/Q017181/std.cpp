#include <bits/stdc++.h>
using namespace std;
const int N = 360, mod = 1000000007;
bool e[N][N];
int a[N], f[N][4];
bool diff(int x, int y, int z)
{
    return x != y && y != z && x != z;
}
int main()
{
    int n;
    string s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        a[i] = string("RGB").find(s[i - 1]);
    for (int i = 1; i <= n + 1; ++i)
        e[i][i - 1] = true;
    for (int d = 3; d <= n; d += 3)
        for (int l = 1, r = d; r <= n; ++l, ++r)
        {
            for (int k = l; k < r; ++k)
                if (e[l][k] && e[k + 1][r])
                    e[l][r] = true;
            for (int k = l + 1; k < r; ++k)
                if (diff(a[l], a[k], a[r]) && e[l + 1][k - 1] && e[k + 1][r - 1])
                    e[l][r] = true;
        }
    int ans = e[1][n];
    for (int i = 1; i <= n; ++i)
    {
        f[i][3] = e[1][i - 1];
        for (int j = 1; j < i; ++j)
        {
            if (!e[j + 1][i - 1])
                continue;
            for (int c = 0; c < 4; ++c)
                if (c == 3 || !diff(c, a[j], a[i]))
                    f[i][a[j]] = (f[i][a[j]] + f[j][c]) % mod;
        }
        if (e[i + 1][n])
            for (int c = 0; c < 4; ++c)
                ans = (ans + f[i][c]) % mod;
    }
    cout << ans;
}
