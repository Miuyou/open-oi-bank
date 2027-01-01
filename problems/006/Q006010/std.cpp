#include <bits/stdc++.h>
using namespace std;
int a[3010][3];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        int r = x % m;
        for (int j = 0; j < 3; ++j)
            if (x > a[r][j])
                swap(x, a[r][j]);
    }
    long long z = -1;
    for (int i = 0; i < m; ++i)
        for (int j = i; j < m; ++j)
        {
            int k = (2 * m - i - j) % m;
            if (k < j)
                continue;
            int x = a[i][0], y = a[j][i == j], w = a[k][(i == k) + (j == k)];
            if (x && y && w)
                z = max(z, 1LL * x + y + w);
        }
    cout << z;
}
