#include <bits/stdc++.h>
using namespace std;
const int N = 305;
const int mod = 1000000007;
int n, a[N], f[N][N], g[N][N];
void work(int s, int b[][N])
{
    for (int i = s > 0 ? 1 : n; i >= 1 && i <= n; i += s)
    {
        b[i][1] = 1;
        for (int j = i - s; j >= 1 && j <= n; j -= s)
        {
            if (a[j] >= a[i])
                continue;
            for (int k = 2; k <= n; ++k)
                b[i][k] = (b[i][k] + b[j][k - 1]) % mod;
        }
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    work(1, f);
    work(-1, g);
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int k = 2; k <= n; ++k)
            ans = (ans + 1LL * f[i][k] * g[i][k]) % mod;
    }
    cout << ans;
}
