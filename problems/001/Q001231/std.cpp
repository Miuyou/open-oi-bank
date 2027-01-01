#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int a[N][N], x = 1, y = 1;
void check(int i, int j)
{
    if (a[i][j] > a[x][y])
    {
        x = i;
        y = j;
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    }
    for (int j = 1; j <= m; ++j)
        check(1, j);
    for (int i = 2; i <= n; ++i)
        check(i, m);
    if (n > 1)
    {
        for (int j = m - 1; j >= 1; --j)
            check(n, j);
    }
    if (m > 1)
    {
        for (int i = n - 1; i >= 2; --i)
            check(i, 1);
    }
    cout << x << " " << y;
}
