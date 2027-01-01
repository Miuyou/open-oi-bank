#include <bits/stdc++.h>
using namespace std;
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
int main()
{
    long long n, a, b, l, r;
    cin >> n >> a >> b >> l >> r;
    l -= b;
    r -= b;
    if (!a)
    {
        if (l <= 0 && r >= 0)
            cout << n + 1 << " 0 " << n;
        else
            cout << 0;
        return 0;
    }
    if (a < 0)
    {
        a = -a;
        swap(l, r);
        l = -l;
        r = -r;
    }
    l = max(0LL, -down(-l, a));
    r = min(n, down(r, a));
    if (l > r)
        cout << 0;
    else
        cout << r - l + 1 << " " << l << " " << r;
}
