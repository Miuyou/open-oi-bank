#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, hi = INT_MIN, cnt = 0;
    long long best = LLONG_MIN, ways = 0;
    cin >> n;
    for (int j = 1; j <= n; ++j)
    {
        int a, b;
        cin >> a >> b;
        if (j > 1)
        {
            long long v = 1LL * hi + b;
            if (v > best)
            {
                best = v;
                ways = cnt;
            }
            else if (v == best)
                ways += cnt;
        }
        if (a > hi)
        {
            hi = a;
            cnt = 1;
        }
        else if (a == hi)
            ++cnt;
    }
    cout << best << ' ' << ways;
}
