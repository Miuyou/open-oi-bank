#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long m, s = 0;
    cin >> n >> m;
    while (n--)
    {
        long long x;
        cin >> x;
        s ^= x;
    }
    if (m < s || (m - s) % 2 || ((m - s) / 2 & s))
    {
        cout << 0;
        return 0;
    }
    long long ans = 1;
    for (; s; s &= s - 1)
        ans *= 2;
    cout << ans;
}
