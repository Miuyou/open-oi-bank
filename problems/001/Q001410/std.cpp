#include <bits/stdc++.h>
using namespace std;
int c[1000010];
int main()
{
    int n, mx = 0, mx2 = 0, id = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        c[x]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (c[i] > mx)
        {
            mx2 = mx;
            mx = c[i];
            id = i;
        }
        else
            mx2 = max(mx2, c[i]);
    }
    int ans = n % 2 == 0 && 2 * mx <= n;
    for (int i = 1; i <= n; ++i)
    {
        int m = i == id ? mx2 : mx;
        int l = max(1, 2 * c[i] - n), r = min(c[i], n - 2 * m);
        if (l % 2 != n % 2)
            l++;
        if (l <= r)
            ans += (r - l) / 2 + 1;
    }
    cout << ans;
}
