#include <bits/stdc++.h>
using namespace std;
int b[500010];
int main()
{
    int n, k, t;
    cin >> n >> k >> t;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ans += min(x, k - 1);
        b[i] = max(0, x - k + 1);
    }
    sort(b + 1, b + n + 1, greater<int>());
    if (!b[t])
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i < t; ++i)
        ans += b[i];
    cout << ans + 1;
}
