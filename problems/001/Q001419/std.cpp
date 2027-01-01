#include <bits/stdc++.h>
using namespace std;
int a[6010], cnt[1000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        for (int k = j + 1; k <= n; ++k)
        {
            int t = 2 * a[j] - a[k];
            if (t >= 0 && t <= 1000000)
                ans += cnt[t];
        }
        cnt[a[j]]++;
    }
    cout << ans;
}
