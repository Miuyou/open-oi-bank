#include <bits/stdc++.h>
using namespace std;
long long step(long long x)
{
    if (x == 1)
        return 0;
    if (x == 4)
        return 2;
    for (long long i = 2; i <= x / i; ++i)
        if (x % i == 0)
            return 0;
    return x - 1;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n;
        cin >> n;
        int ans = 0;
        while (n)
        {
            n = step(n);
            ++ans;
        }
        cout << ans << '\n';
    }
}
