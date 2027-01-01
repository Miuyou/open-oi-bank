#include <bits/stdc++.h>
using namespace std;
const int N = 1505;
int a[N][N], f[N][N];
char s[N][N];
int main()
{
    int n, m, l = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (s[i] + 1);
        for (int j = 1; j <= m; ++j)
        {
            int x = (s[i][j] - '0') ^ ((i + j) & 1);
            a[i][j] = x;
            f[i][j] = 1;
            if (i > 1 && j > 1 && x == a[i - 1][j] && x == a[i][j - 1] && x == a[i - 1][j - 1])
            {
                f[i][j] = 1 + min({f[i - 1][j], f[i][j - 1], f[i - 1][j - 1]});
            }
            l = max(l, f[i][j]);
        }
    }
    int c[2] = {};
    for (int i = l; i <= n; ++i)
    {
        for (int j = l; j <= m; ++j)
        {
            if (f[i][j] == l)
                ++c[s[i - l + 1][j - l + 1] - '0'];
        }
    }
    cout << l << " " << c[1] << " " << c[0];
}
