#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, k, d;
    cin >> n >> k >> d;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int ans = 0;
    for (int l = 1; l <= n;)
    {
        int r = l;
        while (r <= n && r - l < k && a[r] - a[l] <= d)
            ++r;
        l = r;
        ++ans;
    }
    cout << ans;
}
