#include <bits/stdc++.h>
using namespace std;
int a[200010], n, m, k;
bool check(int d)
{
    int p = 0;
    while (p < n && a[p] <= d)
        ++p;
    if (p == n)
        return n / k >= m;
    int cnt = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[(p + i) % n] <= d)
            s++;
        else
        {
            cnt += s / k;
            s = 0;
        }
    }
    return cnt >= m;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    if (n / k < m)
    {
        cout << -1;
        return 0;
    }
    int l = 1, r = *max_element(a, a + n);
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
