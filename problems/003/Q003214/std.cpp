#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a[3];
    cin >> a[0] >> a[1] >> a[2];
    long long s = a[0] + a[1] + a[2], best = LLONG_MAX;
    int cnt = 0;
    for (long long x : a)
    {
        long long d = x * x + (s - x) * (s - x);
        if (d < best)
            best = d, cnt = 0;
        if (d == best)
            cnt += 2;
    }
    cout << best << " " << cnt << "\n";
}
