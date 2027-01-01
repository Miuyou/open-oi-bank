#include <bits/stdc++.h>
using namespace std;
int a[200010], c[200010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[i] = (x % k + k) % k;
        ++c[a[i]];
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += c[a[i]] == 1;
    cout << ans;
    for (int i = 1; i <= n; ++i)
        if (c[a[i]] == 1)
            cout << " " << i;
}
