#include <bits/stdc++.h>
using namespace std;
int n, a[200010];
long long b;
bool check(long long x)
{
    long long s = b;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] >= x)
            continue;
        if (x - a[i] > s)
            return false;
        s -= x - a[i];
    }
    return true;
}
int main()
{
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    long long l = *min_element(a + 1, a + n + 1), r = l + b;
    while (l < r)
    {
        long long mid = l + (r - l + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
