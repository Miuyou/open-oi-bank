#include <bits/stdc++.h>
using namespace std;
int a[410];
int main()
{
    int n, cnt = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            for (int k = j + 1; k <= n; ++k)
            {
                int s = a[i] + a[j] + a[k];
                int t = (3 * a[i] == s) + (3 * a[j] == s) + (3 * a[k] == s);
                if (t)
                    cnt++;
                ans += t;
            }
    cout << cnt << " " << ans;
}
