#include <bits/stdc++.h>
using namespace std;
int a[5010], cnt[2000010];
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int k = 3; k < n; ++k)
    {
        for (int i = 1; i < k - 1; ++i)
            cnt[a[i] + a[k - 1]]++;
        for (int l = k + 1; l <= n; ++l)
        {
            int t = s - a[k] - a[l];
            if (t >= 0 && t <= 2000000)
                ans += cnt[t];
        }
    }
    cout << ans;
}
