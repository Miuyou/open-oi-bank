#include <bits/stdc++.h>
using namespace std;
const int N = 1210, inf = 1000000000;
int a[N], w[N][N], f[85][N];
int main()
{
    int n, k, cnt = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int r = 1; r <= n; ++r)
    {
        int s = 0;
        for (int l = r - 1; l; --l)
        {
            if (a[l] > a[r])
            {
                ++cnt;
                --s;
            }
            else if (a[l] < a[r])
                ++s;
            w[l][r] = w[l][r - 1] + s;
        }
    }
    for (int j = 0; j <= k; ++j)
        fill(f[j], f[j] + n + 1, inf);
    f[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = j; i <= n; ++i)
            for (int x = j - 1; x < i; ++x)
                if (f[j - 1][x] != inf)
                    f[j][i] = min(f[j][i], f[j - 1][x] + w[x + 1][i]);
    cout << cnt + f[k][n];
}
