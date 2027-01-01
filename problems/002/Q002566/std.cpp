#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int a[N];
int main()
{
    int n, g;
    cin >> n >> g;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = 1, r = n, need = 0, ans = 0, cnt = 1;
    while (l <= r)
    {
        if (a[l] < need && a[r] < need)
            break;
        if (l == r)
        {
            ans++;
            break;
        }
        if (a[l] >= need && a[r] >= need && abs(a[l] - a[r]) < g)
        {
            int x = 1, y = 1;
            while (l + x <= r && a[l + x] - a[l + x - 1] >= g)
                x++;
            while (r - y >= l && a[r - y] - a[r - y + 1] >= g)
                y++;
            ans += max(x, y);
            if (x == y)
                cnt = 2;
            break;
        }
        if (a[r] < need || (a[l] >= need && a[l] < a[r]))
            need = a[l++] + g;
        else
            need = a[r--] + g;
        ans++;
    }
    cout << ans << " " << cnt;
}
