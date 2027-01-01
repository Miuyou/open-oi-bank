#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int a[N], f[N][N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= n; ++j)
    {
        map<int, int> best;
        for (int i = 1; i < j; ++i)
            best[a[i]] = max(best[a[i]], f[i][j]);
        for (int k = j + 1; k <= n; ++k)
        {
            f[j][k] = 2;
            auto it = best.find(a[k] - a[j]);
            if (it != best.end())
                f[j][k] = it->second + 1;
            ans = max(ans, f[j][k]);
        }
    }
    if (ans < 3)
        ans = 0;
    cout << ans;
}
