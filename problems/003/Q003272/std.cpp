#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
char a[N], b[N];
int f[N][N];
int main()
{
    cin >> (a + 1) >> (b + 1);
    int n = strlen(a + 1), m = strlen(b + 1);
    for (int i = 0; i <= n; ++i)
        f[i][0] = i;
    for (int j = 0; j <= m; ++j)
        f[0][j] = j;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int &x = f[i][j];
            x = min(f[i - 1][j], f[i][j - 1]) + 1;
            x = min(x, f[i - 1][j - 1] + (a[i] != b[j]));
            if (i >= 2 && j >= 2 && a[i - 1] == b[j] && a[i] == b[j - 1])
                x = min(x, f[i - 2][j - 2] + 1);
        }
    }
    cout << f[n][m];
}
