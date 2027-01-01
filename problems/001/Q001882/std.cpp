#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[19][N], mask[19][N];
char a[N], s[30];
int main()
{
    int n, q;
    cin >> n >> q >> (a + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[0][i];
        mask[0][i] = 1 << (a[i] - 'a');
    }
    int h = 0;
    while ((1 << h) < n)
    {
        for (int i = 1; i <= n; ++i)
        {
            int x = f[h][i];
            f[h + 1][i] = f[h][x];
            mask[h + 1][i] = mask[h][i] | mask[h][x];
        }
        h++;
    }
    while (q--)
    {
        int x, t = 0, ans = 0, b = 0;
        scanf("%d%s", &x, s);
        for (int i = 0; s[i]; ++i)
            t |= 1 << (s[i] - 'a');
        if ((mask[h][x] & t) != t)
        {
            puts("-1");
            continue;
        }
        for (int i = h - 1; i >= 0; --i)
        {
            int c = b | mask[i][x];
            if ((c & t) == t)
                continue;
            b = c;
            x = f[i][x];
            ans += 1 << i;
        }
        printf("%d\n", ans);
    }
}
