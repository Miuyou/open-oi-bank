#include <bits/stdc++.h>
using namespace std;
int a[510][510];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            int x = a[n - j + 1][i];
            if (i == 1 || i == m || j == 1 || j == n)
                ++x;
            cout << x << (j == n ? '\n' : ' ');
        }
    }
}
