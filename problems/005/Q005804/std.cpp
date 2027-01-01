#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, t = 1, ans = 0;
    int m;
    cin >> l >> r >> m;
    for (int i = 1; t <= r / 10; ++i)
    {
        t *= 10;
        if (i % m == 0)
            ans += r - max(l, t) + 1;
    }
    cout << ans;
}
