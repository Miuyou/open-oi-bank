#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, ans = 0;
    cin >> l >> r;
    --l;
    for (long long i = 1, j; i <= r; i = j + 1)
    {
        long long a = l / i, b = r / i;
        j = r / b;
        if (a)
            j = min(j, l / a);
        if (b - a >= 2)
            ans = j;
    }
    cout << ans;
}
