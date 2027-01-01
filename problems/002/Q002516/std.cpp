#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int m = (n + 1) / 2;
    nth_element(a + 1, a + m, a + n + 1);
    int x = a[m];
    for (int i = 1; i <= n; ++i)
        a[i] = abs(a[i] - x);
    nth_element(a + 1, a + k, a + n + 1);
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += a[i] <= a[k];
    cout << x << " " << a[k] << " " << ans;
}
