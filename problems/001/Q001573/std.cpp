#include <bits/stdc++.h>
using namespace std;
int n, a[200010];
long long k;
bool check(long long x)
{
    long long s = 0, cnt = 0;
    int l = 1;
    for (int r = 1; r <= n; ++r)
    {
        s += a[r];
        while (s > x)
            s -= a[l++];
        cnt += r - l + 1;
    }
    return cnt >= k;
}
int main()
{
    cin >> n >> k;
    long long l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        r += a[i];
    }
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
