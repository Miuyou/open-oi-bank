#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, sign = 1;
    long long l = 0, r, b = 0;
    cin >> n >> r;
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        char c;
        cin >> a >> c;
        if (c == 'Y')
        {
            if (sign == 1)
                r = min(r, a - b);
            else
                l = max(l, b - a);
            sign = -sign;
            b = a - b;
        }
        else
        {
            if (sign == 1)
                l = max(l, a - b + 1);
            else
                r = min(r, b - a - 1);
            b -= a;
        }
    }
    cout << max(0LL, r - l + 1);
}
