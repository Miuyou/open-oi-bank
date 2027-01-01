#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n;
    long long s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int l = 1, r = n, ans = 0;
    while (l <= r)
    {
        long long need = (s + a[r] - 1) / a[r];
        if (need > r - l + 1)
            break;
        l += need - 1;
        --r;
        ++ans;
    }
    cout << ans;
}
