#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    int n, p, h;
    cin >> n >> p >> h;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = 0, r = h, x = 0, y = h;
    for (int i = 2; i <= n; ++i)
    {
        int j = i / 2;
        if (i == p)
        {
            l = max(l, a[j]);
            y = min(y, a[j]);
        }
        else if (j == p)
        {
            r = min(r, a[i]);
            x = max(x, a[i]);
        }
        else
        {
            if (a[j] > a[i])
                r = -1;
            if (a[j] < a[i])
                y = -1;
        }
    }
    int ans = max(0, r - l + 1) + max(0, y - x + 1);
    ans -= max(0, min(r, y) - max(l, x) + 1);
    cout << ans;
}
