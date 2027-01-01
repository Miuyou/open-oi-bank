#include <bits/stdc++.h>
using namespace std;
int a[200010], n;
long long countpair(int t)
{
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x = min(a[i], t);
        s += x * (x - 1) / 2;
    }
    return s;
}
int main()
{
    long long k;
    cin >> n >> k;
    int l = 1, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        r = max(r, a[i]);
    }
    if (countpair(r) < k)
    {
        cout << "-1\n";
        return 0;
    }
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (countpair(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    long long s = 0;
    for (int i = 1; i <= n; ++i)
        s += min(a[i], l - 1);
    cout << s + (k - countpair(l - 1) + l - 2) / (l - 1) << "\n";
}
