#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
const int mod = 1000000007;
int p[N], sz[N], c[N][N], f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = 0; i <= n; ++i)
    {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    fill(f + 1, f + n + 1, 1);
    for (int i = n; i >= 2; --i)
    {
        sz[i]++;
        int x = p[i];
        sz[x] += sz[i];
        f[x] = 1LL * f[x] * f[i] % mod * c[sz[x]][sz[i]] % mod;
    }
    cout << f[1];
}
