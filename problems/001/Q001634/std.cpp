#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n, w, ans = 0;
    cin >> n >> w;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int l = 1, r = n;
    while (l <= r)
    {
        if (l < r && a[l] + a[r] <= w)
            l++;
        r--;
        ans++;
    }
    cout << ans;
}
