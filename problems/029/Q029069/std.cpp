#include <bits/stdc++.h>
using namespace std;
const int N = 510;
char s[N], t[N];
int f[N][N];
int main()
{
    cin >> (s + 1) >> (t + 1);
    int n = strlen(s + 1), m = strlen(t + 1);
    for (int i = 0; i <= n; ++i)
        f[i][0] = i;
    for (int j = 0; j <= m; ++j)
        f[0][j] = j;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] = min(f[i - 1][j] + 1, f[i][j - 1] + 1);
            f[i][j] = min(f[i][j], f[i - 1][j - 1] + (s[i] != t[j]));
        }
    }
    int q;
    cin >> q;
    while (q--)
    {
        int i, j;
        cin >> i >> j;
        cout << f[i][j] << '\n';
    }
}
