#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, x;
    int q;
    cin >> n >> q;
    while (q--)
    {
        cin >> x;
        long long ans = 0;
        for (long long l = x, r = x; l <= n; l *= 2, r = r * 2 + 1)
        {
            ans += max(0LL, min(n, r) - max(n / 2, l - 1));
        }
        cout << ans << "\n";
    }
}
