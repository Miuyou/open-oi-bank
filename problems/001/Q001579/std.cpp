#include <bits/stdc++.h>
using namespace std;
int a[500010];
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = 1, r = n;
    long long ans = 0;
    while (l < r)
    {
        if (a[l] + a[r] < s)
            l++;
        else if (a[l] + a[r] > s)
            r--;
        else if (a[l] == a[r])
        {
            ans += 1LL * (r - l + 1) * (r - l) / 2;
            break;
        }
        else
        {
            int x = l, y = r;
            while (a[l] == a[x])
                l++;
            while (a[r] == a[y])
                r--;
            ans += 1LL * (l - x) * (y - r);
        }
    }
    cout << ans;
}
