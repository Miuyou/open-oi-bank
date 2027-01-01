#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
long long l[N], r[N], g[N];
bool check(long long d)
{
    long long x = l[1], y = r[1];
    for (int i = 1; i < n; ++i)
    {
        x = max(l[i + 1], x + max(1LL, g[i] - d));
        y = min(r[i + 1], y + g[i] + d);
        if (x > y)
            return false;
    }
    return true;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i < n; ++i)
        cin >> g[i];
    int a = 0, b = 1000000000;
    if (!check(b))
    {
        cout << -1;
        return 0;
    }
    while (a < b)
    {
        int mid = (a + b) / 2;
        if (check(mid))
            b = mid;
        else
            a = mid + 1;
    }
    cout << a;
}
