#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, top = INT_MIN, cnt = 0, days = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int m, hi = INT_MIN, k = 0;
        cin >> m;
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            if (x > hi)
            {
                hi = x;
                k = 1;
            }
            else if (x == hi)
                ++k;
        }
        if (hi > top)
        {
            top = hi;
            cnt = k;
            days = 1;
        }
        else if (hi == top)
        {
            cnt += k;
            ++days;
        }
    }
    cout << top << ' ' << cnt << ' ' << days;
}
