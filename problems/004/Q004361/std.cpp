#include <bits/stdc++.h>
using namespace std;
const int N = 125;
int f[N][4500];
int main()
{
    int n, k, s = 0;
    cin >> n >> k;
    memset(f, -1, sizeof f);
    f[0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        cin >> a;
        int u = 0, v = 0;
        while (a % 2 == 0)
            a /= 2, ++u;
        while (a % 3 == 0)
            a /= 3, ++v;
        s += v;
        for (int j = min(i, k); j; --j)
        {
            for (int y = v; y <= s; ++y)
            {
                int x = f[j - 1][y - v];
                if (x >= 0)
                    f[j][y] = max(f[j][y], x + u);
            }
        }
    }
    int ans = 0;
    for (int y = 0; y <= s; ++y)
    {
        if (f[k][y] >= 0)
            ans = max(ans, min(y, f[k][y] / 2));
    }
    cout << ans;
}
