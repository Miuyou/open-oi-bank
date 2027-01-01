#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n;
    long long t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int l = 1, r = n, ans = a[l] + a[r];
    while (l < r)
    {
        int x = a[l] + a[r];
        if (abs(x - t) < abs(ans - t) || (abs(x - t) == abs(ans - t) && x < ans))
            ans = x;
        if (x < t)
            l++;
        else
            r--;
    }
    cout << ans;
}
