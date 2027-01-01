#include <bits/stdc++.h>
using namespace std;
int a[7010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int d = 1; d < n; ++d)
    {
        int t = 0;
        for (int i = 1; i + d <= n; ++i)
        {
            if (abs(a[i] - a[i + d]) <= k)
                ++t;
            else
                t = 0;
            ans += min(t, d);
        }
    }
    cout << ans;
}
