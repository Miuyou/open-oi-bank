#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int l = 1, r = n; l < r; ++l, --r)
    {
        int p = l, q = l;
        for (int i = l + 1; i <= r; ++i)
        {
            if (a[i] < a[p])
                p = i;
            if (a[i] >= a[q])
                q = i;
        }
        ans += p - l;
        swap(a[l], a[p]);
        if (q == l)
            q = p;
        ans += r - q;
        swap(a[q], a[r]);
    }
    cout << ans;
}
