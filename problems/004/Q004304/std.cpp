#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int cnt[60];
int main()
{
    int n;
    long long s = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s ^= a[i];
        for (int j = 0; j < 60; ++j)
            cnt[j] += a[i] >> j & 1;
    }
    for (int i = 1; i <= n; ++i)
    {
        long long t = s ^ a[i];
        for (int j = 59; j >= 0; --j)
            if (t >> j & 1)
            {
                ans += cnt[j] - (a[i] >> j & 1);
                break;
            }
    }
    cout << ans;
}
