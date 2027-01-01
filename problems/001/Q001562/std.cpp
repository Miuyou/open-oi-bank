#include <bits/stdc++.h>
using namespace std;
int a[200010], n, m, k;
bool check(int d)
{
    int cnt = 0, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] > d)
            s = 0;
        else if (++s == k)
        {
            cnt++;
            s = 0;
        }
    }
    return cnt >= m;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    if (1LL * m * k > n)
    {
        cout << -1;
        return 0;
    }
    int l = 1, r = *max_element(a + 1, a + n + 1);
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
