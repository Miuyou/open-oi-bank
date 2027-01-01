#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, f[18][N];
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        f[0][x] = max(f[0][x], y);
    }
    for (int i = 1; i <= 200000; ++i)
        f[0][i] = max({i, f[0][i], f[0][i - 1]});
    for (int k = 1; k < 18; ++k)
        for (int i = 0; i <= 200000; ++i)
            f[k][i] = f[k - 1][f[k - 1][i]];
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int t = 0;
        for (int k = 17; k >= 0; --k)
            if (f[k][x] < y)
            {
                x = f[k][x];
                t += 1 << k;
            }
        cout << (f[0][x] >= y ? t + 1 : -1) << "\n";
    }
}
