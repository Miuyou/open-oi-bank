#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
bool f[N];
void init(int n)
{
    f[0] = f[1] = 1;
    for (int i = 2; i * i <= n; ++i)
        if (!f[i])
            for (int j = i * i; j <= n; j += i)
                f[j] = 1;
}
int a[1010][1010], row[1010], col[1010], d[N];
int main()
{
    int n, m, v = 2;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            scanf("%d", &a[i][j]);
            v = max(v, a[i][j]);
        }
    init(2 * v);
    for (int i = 2 * v - 1; i >= 1; --i)
        if (f[i])
            d[i] = d[i + 1] + 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            row[i] += d[a[i][j]];
            col[j] += d[a[i][j]];
        }
    int ans = INT_MAX;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            ans = min(ans, row[i] + col[j] - d[a[i][j]]);
    cout << ans;
}
