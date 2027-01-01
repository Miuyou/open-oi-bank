#include <bits/stdc++.h>
using namespace std;
int a[400010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    long long ans = 0;
    for (int i = 1; i <= n / 2; ++i)
        ans = max(ans, 1LL * a[i] + a[n - i + 1]);
    cout << ans;
}
