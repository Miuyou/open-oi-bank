#include <bits/stdc++.h>
using namespace std;
const int N = 17;
int f[1 << N][N], a[N], d[N][N];
int main()
{
    int n, c, e;
    cin >> n >> c >> e;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
            cin >> d[i][j];
    }
    int all = (1 << n) - 1;
    memset(f, -1, sizeof f);
    f[1][0] = e;
    for (int s = 1; s < all; ++s)
    {
        for (int i = 0; i < n; ++i)
        {
            if (f[s][i] < 0)
                continue;
            for (int j = 0; j < n; ++j)
            {
                if (s >> j & 1 || f[s][i] < d[i][j])
                    continue;
                int t = s | (1 << j);
                int x = min(c, f[s][i] - d[i][j] + a[j]);
                f[t][j] = max(f[t][j], x);
            }
        }
    }
    cout << *max_element(f[all], f[all] + n);
}
