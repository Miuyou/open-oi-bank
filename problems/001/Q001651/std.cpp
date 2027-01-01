#include <bits/stdc++.h>
using namespace std;
int a[200010], b[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    int l = 1, r = n, x = 1, y = n, ans = 0;
    while (l <= r)
    {
        if (a[l] > b[x])
            ++ans, ++l, ++x;
        else if (a[r] > b[y])
            ++ans, --r, --y;
        else
        {
            if (a[l] < b[y])
                --ans;
            ++l;
            --y;
        }
    }
    cout << ans;
}
