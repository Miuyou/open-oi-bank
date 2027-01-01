#include <bits/stdc++.h>
using namespace std;
int a[1010], b[1010], p[1010];
char ans[1010][1010];
bool cmp(int x, int y)
{
    return b[x] > b[y];
}
int main()
{
    int n, m, sum = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        sum += a[i];
    }
    for (int j = 1; j <= m; ++j)
    {
        cin >> b[j];
        sum -= b[j];
        p[j] = j;
    }
    if (sum)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        sort(p + 1, p + m + 1, cmp);
        for (int j = 1; j <= m; ++j)
        {
            int x = p[j];
            ans[i][x] = j <= a[i] ? '1' : '0';
            if (j <= a[i] && --b[x] < 0)
            {
                cout << -1;
                return 0;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] + 1 << "\n";
}
