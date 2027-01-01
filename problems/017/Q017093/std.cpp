#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], b[N], f[N];
int main()
{
    int n, m, d, ans = 0;
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        for (int j = m; j >= 1; --j)
        {
            f[j] = abs(a[i] - b[j]) <= d ? f[j - 1] + 1 : 0;
            ans = max(ans, f[j]);
        }
    cout << ans;
}
