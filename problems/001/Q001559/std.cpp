#include <bits/stdc++.h>
using namespace std;
int n, k, a[200010];
bool check(int d)
{
    int cnt = 2, p = a[1];
    for (int i = 2; i < n; ++i)
        if (a[i] - p >= d && a[n] - a[i] >= d)
        {
            cnt++;
            p = a[i];
        }
    return cnt >= k;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = 0, r = a[n] / (k - 1);
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
