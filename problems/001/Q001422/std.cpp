#include <bits/stdc++.h>
using namespace std;
int a[7010], cnt[1000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int j = 1; j < n; ++j)
    {
        int s = 0;
        for (int k = j + 1; k <= n; ++k)
            s += cnt[a[k]];
        for (int k = j + 1; k < n; ++k)
        {
            s -= cnt[a[k]];
            if (a[j] == a[k])
                ans += s;
        }
        cnt[a[j]]++;
    }
    cout << ans;
}
