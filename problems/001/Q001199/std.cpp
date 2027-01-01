#include <bits/stdc++.h>
using namespace std;
struct Order
{
    int need, day;
    long long got;
} a[400005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int id;
        cin >> id;
        cin >> a[id].need >> a[id].day;
    }
    long long miss = 0, other = 0;
    while (q--)
    {
        int id, d, x;
        cin >> id >> d >> x;
        if (!a[id].need)
            other += x;
        else if (d <= a[id].day)
            a[id].got += x;
    }
    for (int i = 1; i <= 2 * n; ++i)
        miss += max(0LL, a[i].need - a[i].got);
    cout << miss << ' ' << other;
}
