#include <bits/stdc++.h>
using namespace std;
int a[3010];
int main()
{
    int n, d, t, cnt = 0, ans = 0;
    cin >> n >> d >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
        {
            if (abs(a[i] - a[j]) > d)
                continue;
            cnt++;
            if (a[i] <= t)
                ans++;
            if (a[j] <= t)
                ans++;
        }
    cout << cnt << " " << ans;
}
