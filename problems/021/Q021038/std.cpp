#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], b[N], c[N];
long long l, r;
long long down(long long x, int y)
{
    return x / y - (x % y < 0);
}
bool check(long long d)
{
    l = LLONG_MIN;
    r = LLONG_MAX;
    for (int i = 1; i <= n; ++i)
    {
        l = max(l, -down(d * c[i] - a[i], b[i]));
        r = min(r, down(a[i] + d * c[i], b[i]));
    }
    return l <= r;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i];
    int x = -1, y = 1000000000;
    while (x + 1 < y)
    {
        int mid = (x + y) / 2;
        if (check(mid))
            y = mid;
        else
            x = mid;
    }
    check(y);
    cout << y << " " << l << " " << r - l + 1;
}
