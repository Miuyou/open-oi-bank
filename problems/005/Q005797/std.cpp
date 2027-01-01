#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, ans = 0;
    cin >> l >> r;
    while (r)
    {
        ans += r - l;
        r /= 10;
        l /= 10;
    }
    cout << ans;
}
