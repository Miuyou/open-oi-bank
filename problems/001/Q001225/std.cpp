#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, b;
    cin >> l >> r >> b;
    long long p = 10, total = 0;
    int len = 2;
    while (l <= r)
    {
        if (l < p)
        {
            long long cnt = min(r, p - 1) - l + 1;
            if (cnt > b / len)
            {
                cout << total + b / len << ' ' << l + b / len;
                return 0;
            }
            total += cnt;
            b -= cnt * len;
            l += cnt;
        }
        p *= 10;
        ++len;
    }
    cout << total << " -1";
}
