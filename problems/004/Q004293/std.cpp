#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
int a[N][N], b[N], c[N], x[N], y[N];
long long use[N], price[N];
int main()
{
    int m, n;
    cin >> m >> n;
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    for (int j = 1; j <= n; ++j)
        cin >> c[j];
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    for (int j = 1; j <= n; ++j)
        cin >> x[j];
    for (int i = 1; i <= m; ++i)
        cin >> y[i];
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
        {
            use[i] += 1LL * a[i][j] * x[j];
            price[j] += 1LL * a[i][j] * y[i];
        }
    for (int i = 1; i <= m; ++i)
        if (use[i] > b[i])
            return cout << 1 << " " << i, 0;
    for (int j = 1; j <= n; ++j)
        if (price[j] < c[j])
            return cout << 2 << " " << j, 0;
    for (int i = 1; i <= m; ++i)
        if (y[i] && use[i] < b[i])
            return cout << 3 << " " << i, 0;
    for (int j = 1; j <= n; ++j)
        if (x[j] && price[j] > c[j])
            return cout << 4 << " " << j, 0;
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
        ans += 1LL * c[j] * x[j];
    cout << "OK " << ans;
}
