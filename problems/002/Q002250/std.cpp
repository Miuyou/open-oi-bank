#include <bits/stdc++.h>
using namespace std;
const int H = 2050;
int f[H], s[H][H];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    f[0] = 1 % m;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = i; j >= 1; --j)
            f[j] = (f[j] + f[j - 1]) % m;
        for (int j = 0; j <= n; ++j)
        {
            s[i + 1][j + 1] = s[i + 1][j] + s[i][j + 1] - s[i][j];
            if (j <= i && !f[j])
                ++s[i + 1][j + 1];
        }
    }
    while (q--)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        printf("%d\n", s[b + 1][d + 1] - s[a][d + 1] - s[b + 1][c] + s[a][c]);
    }
}
