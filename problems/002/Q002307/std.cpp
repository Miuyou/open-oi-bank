#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int main()
{
    int n;
    cin >> n;
    long long f = -inf, g = -inf, h = -inf, ans = -inf;
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        long long x = max(0LL, f) + a;
        long long y = max({0LL, f, g}) + b;
        long long z = max(g, h);
        if (z != -inf)
            z += a;
        f = x;
        g = y;
        h = z;
        ans = max({ans, g, h});
    }
    cout << ans;
}
