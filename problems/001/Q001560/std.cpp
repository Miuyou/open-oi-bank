#include <bits/stdc++.h>
using namespace std;
int n, k, b, a[200010];
bool check(int x)
{
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        s += max(0, x - a[i]);
        if (i > k)
            s -= max(0, x - a[i - k]);
        if (i >= k && s <= b)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> k >> b;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int l = 0, r = *max_element(a + 1, a + n + 1) + b;
    while (l < r)
    {
        int mid = l + (r - l + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
