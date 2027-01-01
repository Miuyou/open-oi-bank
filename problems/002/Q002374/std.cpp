#include <bits/stdc++.h>
using namespace std;
const int N = 410;
int f[N][N];
int main()
{
    int n, ans = -1, cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> f[i][i];
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            if (len > 1)
                f[l][r] = -1;
            for (int k = l; k < r; ++k)
            {
                if (f[l][k] >= 0 && f[l][k] == f[k + 1][r])
                {
                    f[l][r] = f[l][k] + 1;
                    break;
                }
            }
            if (f[l][r] > ans)
            {
                ans = f[l][r];
                cnt = 1;
            }
            else if (f[l][r] == ans)
                cnt++;
        }
    }
    cout << ans << " " << cnt;
}
