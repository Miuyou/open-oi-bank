#include <bits/stdc++.h>
using namespace std;
int n, k, a[300010];
bool check(int d)
{
    int t = 0;
    for (int i = 1; i < n;)
    {
        if (a[i + 1] - a[i] <= d)
            ++t, i += 2;
        else
            ++i;
    }
    return t >= k;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    int l = 0, r = a[n] - a[1];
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
