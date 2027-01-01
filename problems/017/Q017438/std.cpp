#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 1210, mod = 998244353;
int a[N], b[N];
long long s[M][M];
int main()
{
    int h, m = 1;
    cin >> h;
    a[0] = 1;
    for (int i = 1; i <= h; ++i)
    {
        cin >> a[i] >> b[i];
        m = max(m, a[i]);
    }
    s[0][0] = 1;
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= i; ++j)
            s[i][j] = (s[i - 1][j - 1] + j * s[i - 1][j]) % mod;
    long long ans = 1;
    for (int i = 1; i <= h; ++i)
    {
        ans = ans * s[a[i]][b[i]] % mod;
        for (int j = 0; j < b[i]; ++j)
            ans = ans * (a[i - 1] - j) % mod;
    }
    cout << ans;
}
