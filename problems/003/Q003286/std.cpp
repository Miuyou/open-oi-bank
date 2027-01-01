#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
long long f[N][N][3];
char s[N], t[N];
long long best(int i, int j)
{
    return min({f[i][j][0], f[i][j][1], f[i][j][2]});
}
int main()
{
    long long a, b, c;
    cin >> (s + 1) >> (t + 1) >> a >> b >> c;
    int n = strlen(s + 1), m = strlen(t + 1);
    memset(f, 0x3f, sizeof f);
    f[0][0][0] = 0;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            if (i && j)
                f[i][j][0] = best(i - 1, j - 1) + (s[i] != t[j]) * c;
            if (j)
                f[i][j][1] = min(f[i][j - 1][1], best(i, j - 1) + a) + b;
            if (i)
                f[i][j][2] = min(f[i - 1][j][2], best(i - 1, j) + a) + b;
        }
    }
    cout << best(n, m);
}
