#include <bits/stdc++.h>
using namespace std;
int c[500010];
int main()
{
    int n, m, x = 0;
    cin >> n >> m;
    long long s = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = x + 1; j <= m; j += j & -j)
            ++c[j];
        s += x;
        int y;
        cin >> y;
        x = ((x + y) % m + m) % m;
        int cnt = i;
        for (int j = x + 1; j; j -= j & -j)
            cnt -= c[j];
        ans += 1LL * i * x - s + 1LL * cnt * m;
    }
    cout << ans;
}
