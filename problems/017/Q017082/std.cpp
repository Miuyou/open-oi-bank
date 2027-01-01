#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
int s[N], f[2][N], cnt[10010];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = (s[i - 1] + x + 1) % m;
    }
    f[0][0] = 1;
    for (int t = 1; t <= k; ++t)
    {
        int u = t % 2, sum = 0;
        f[u][0] = 0;
        fill(cnt, cnt + m, 0);
        for (int i = 1; i <= n; ++i)
        {
            int j = s[i - 1], v = f[1 - u][i - 1];
            sum = (sum + v) % mod;
            cnt[j] = (cnt[j] + v) % mod;
            f[u][i] = (sum - cnt[(s[i] + m - 1) % m] + mod) % mod;
        }
    }
    cout << f[k % 2][n];
}
