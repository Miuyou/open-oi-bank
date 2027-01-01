#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, l[N], r[N], f[19][N];
pair<int, int> a[N];
int id(int x)
{
    return upper_bound(l + 1, l + n + 1, x) - l - 1;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].first, &a[i].second);
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        l[i] = a[i].first;
        r[i] = max(r[i - 1], a[i].second);
    }
    for (int i = 1; i <= n; ++i)
        f[0][i] = id(r[i]);
    for (int j = 1; j <= 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int i = id(x);
        if (!i || r[f[18][i]] < y)
        {
            puts("-1");
            continue;
        }
        int ans = 1;
        if (r[i] < y)
        {
            for (int j = 17; j >= 0; --j)
            {
                if (r[f[j][i]] < y)
                {
                    ans += 1 << j;
                    i = f[j][i];
                }
            }
            ans++;
        }
        printf("%d\n", ans);
    }
}
