#include <bits/stdc++.h>
using namespace std;
const int N = 410;
bool f[N][N];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        for (int j = x; j >= 0; --j)
        {
            for (int k = y; k >= 0; --k)
            {
                if (j >= w && f[j - w][k])
                    f[j][k] = 1;
                if (k >= w && f[j][k - w])
                    f[j][k] = 1;
            }
        }
    }
    int ans = 0, sum = 0;
    for (int i = 0; i <= x; ++i)
    {
        for (int j = 0; j <= y; ++j)
        {
            if (!f[i][j])
                continue;
            int t = min(i, j);
            if (t > ans || (t == ans && i + j > sum))
            {
                ans = t;
                sum = i + j;
            }
        }
    }
    cout << ans << " " << sum;
}
