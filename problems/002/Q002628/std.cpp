#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[19][N], lg[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[0][i]);
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[n]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = min(f[k - 1][i], f[k - 1][i + d]);
    }
    int cnt = 0, ans = 0;
    for (int d = 2; d < n; ++d)
    {
        bool ok = 1;
        for (int i = 1, l = 2; l <= n; ++i, l += d)
        {
            int r = min(n, l + d - 1), k = lg[r - l + 1];
            if (f[0][i] > min(f[k][l], f[k][r - (1 << k) + 1]))
            {
                ok = 0;
                break;
            }
        }
        if (ok)
        {
            if (!cnt)
                ans = d;
            cnt++;
        }
    }
    cout << cnt << " " << ans;
}
