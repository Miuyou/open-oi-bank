#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], cnt[4], c[4][4];
int main()
{
    int n, m = 0, d = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++cnt[a[i]];
    }
    int p = 0;
    for (int x = 1; x <= 3; ++x)
        for (int i = 1; i <= cnt[x]; ++i)
        {
            int y = a[++p];
            ++c[x][y];
            if (x != y)
                ++m;
        }
    for (int x = 1; x <= 3; ++x)
        for (int y = 1; y < x; ++y)
            d += min(c[x][y], c[y][x]);
    cout << d + 2 * (m - 2 * d) / 3;
}
