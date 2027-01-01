#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long c;
    cin >> n >> c;
    long long s = 0, a = 0, b = c, l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long d;
        cin >> d >> l >> r;
        s += d;
        a = clamp(a + d, l, r);
        b = clamp(b + d, l, r);
    }
    long long x = a > l ? clamp(a - s, 0LL, c + 1) : 0;
    long long y = b < r ? clamp(c + s - b, 0LL, c + 1) : 0;
    cout << x + y << " ";
    if (x)
        cout << 0;
    else if (y)
        cout << c + 1 - y;
    else
        cout << -1;
    cout << "\n";
}
