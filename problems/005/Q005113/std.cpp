#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], p[N];
set<int> bad[N];
bool cmp(int x, int y)
{
    if (b[x] != b[y])
        return b[x] > b[y];
    return x < y;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        cin >> b[i];
        p[i] = i;
    }
    while (k--)
    {
        int x, y;
        cin >> x >> y;
        bad[x].insert(y);
    }
    sort(p + 1, p + m + 1, cmp);
    int ans = -1, x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (!bad[i].count(p[j]))
            {
                if (a[i] + b[p[j]] > ans)
                {
                    ans = a[i] + b[p[j]];
                    x = i;
                    y = p[j];
                }
                break;
            }
    if (ans < 0)
        cout << -1;
    else
        cout << ans << " " << x << " " << y;
}
