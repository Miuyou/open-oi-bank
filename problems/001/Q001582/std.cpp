#include <bits/stdc++.h>
using namespace std;
int a[500010];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = 1, r = n;
    long long x = a[l], y = a[r];
    while (l < r)
    {
        if (x == y)
            ans = l + n - r + 1;
        if (x <= y)
            x += a[++l];
        else
            y += a[--r];
    }
    cout << ans;
}
