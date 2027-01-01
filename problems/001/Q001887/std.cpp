#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct node
{
    int a, b, id;
    bool operator<(const node &t) const
    {
        if (a != t.a)
            return a < t.a;
        return b < t.b;
    }
} p[N];
int f[35][N], c[35][N];
char s[N];
int main()
{
    int n, q;
    cin >> n >> q >> (s + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[0][i];
        c[0][i] = s[i] - 'a' + 1;
    }
    int h = 0;
    while ((1LL << h) < 1LL * n * n)
    {
        for (int i = 1; i <= n; ++i)
        {
            int x = f[h][i];
            f[h + 1][i] = f[h][x];
            p[i] = {c[h][i], c[h][x], i};
        }
        sort(p + 1, p + n + 1);
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (i == 1 || p[i - 1] < p[i])
                cnt++;
            c[h + 1][p[i].id] = cnt;
        }
        h++;
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (c[h][x] == c[h][y])
        {
            puts("-1");
            continue;
        }
        long long ans = 0;
        for (int j = h - 1; j >= 0; --j)
        {
            if (c[j][x] == c[j][y])
            {
                x = f[j][x];
                y = f[j][y];
                ans += 1LL << j;
            }
        }
        printf("%lld\n", ans + 1);
    }
}
