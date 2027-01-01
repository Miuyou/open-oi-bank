#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], s[N], n, lo, hi;
bool check(int d)
{
    int l = 1;
    s[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        while (a[i] - a[l] > d)
            ++l;
        int x = max(l - 1, i - hi), y = i - lo;
        s[i] = s[i - 1];
        if (x <= y && s[y] > (x ? s[x - 1] : 0))
            ++s[i];
    }
    return s[n] > s[n - 1];
}
int main()
{
    cin >> n >> lo >> hi;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int l = 0, r = a[n] - a[1];
    if (!check(r))
    {
        cout << -1;
        return 0;
    }
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
