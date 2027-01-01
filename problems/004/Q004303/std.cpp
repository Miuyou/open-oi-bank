#include <bits/stdc++.h>
using namespace std;
int s[200010][30];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        for (int j = 0; j < 30; ++j)
            s[i][j] = s[i - 1][j] + (x >> j & 1);
    }
    while (q--)
    {
        int l, r, ans = 0;
        scanf("%d%d", &l, &r);
        for (int j = 29; j >= 0; --j)
        {
            int c = s[r][j] - s[l - 1][j];
            if (c & 1)
            {
                ans = c;
                break;
            }
        }
        printf("%d\n", ans);
    }
}
