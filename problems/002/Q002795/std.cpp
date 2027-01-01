#include <bits/stdc++.h>
using namespace std;
const int N = 500 + 10;
int a[N][N];
bool f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= n; ++j)
        {
            scanf("%d", &a[i][j]);
            if (ok)
                f[i][a[i][j]] = true;
            if (a[i][j] == i)
                ok = false;
        }
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (!f[i][k])
                continue;
            for (int j = 1; j <= n; ++j)
                f[i][j] |= f[k][j];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            if (f[a[i][j]][i])
            {
                cout << a[i][j] << " ";
                break;
            }
        }
    }
}
