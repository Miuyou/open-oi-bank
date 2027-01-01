#include <bits/stdc++.h>
using namespace std;
const int N = 310, inf = 1000000000;
int f[2][N][N], pre[N], suf[N];
int main()
{
    int n, k, a;
    cin >> n >> k >> a;
    f[0][0][1] = 0;
    for (int c = 1; c <= k; ++c)
        f[0][c][1] = inf;
    for (int i = 2; i <= n; ++i)
    {
        cin >> a;
        int t = i % 2;
        for (int c = 0; c <= k; ++c)
        {
            pre[0] = suf[i] = suf[i + 1] = inf;
            for (int j = 1; j < i; ++j)
                pre[j] = min(pre[j - 1], f[t][c][j]);
            pre[i] = pre[i - 1];
            for (int j = i - 1; j; --j)
                suf[j] = c ? min(suf[j + 1], f[t][c - 1][j]) : inf;
            for (int r = 1; r <= i; ++r)
                f[1 - t][c][r] = min(inf, abs(a - r) + min(pre[r], suf[r + 1]));
        }
    }
    int t = (n - 1) % 2;
    int ans = *min_element(f[t][k] + 1, f[t][k] + n + 1);
    cout << (ans == inf ? -1 : ans);
}
