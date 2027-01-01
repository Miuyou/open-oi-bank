#include <bits/stdc++.h>
using namespace std;
int a[500010];
long long s[500010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + a[n - i + 1];
    long long x = 0, ans = 0;
    int p = 1, q = 1;
    for (int i = 1; i < n; ++i)
    {
        x += a[i];
        while (p <= n && s[p] < x)
            p++;
        while (q <= n && s[q] <= x)
            q++;
        ans += max(0, min(q - 1, n - i) - p + 1);
    }
    cout << ans;
}
