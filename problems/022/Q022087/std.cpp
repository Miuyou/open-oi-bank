#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, a[N], b[N];
bool check(int t)
{
    int x = 0, y = 0, z = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] <= t)
            ++x;
        if (b[i] <= t)
            ++y;
        if (a[i] <= t || b[i] <= t)
            ++z;
    }
    return x >= k && y >= k && z >= 2 * k;
}
int limit()
{
    int l = 1, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    cout << limit();
}
