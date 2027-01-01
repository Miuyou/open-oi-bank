#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long w, h, s;
    cin >> w >> h >> s;
    long long g = gcd(w + s, h + s);
    int cnt = 0;
    for (long long d = 1; d <= g / d; ++d)
    {
        if (g % d)
            continue;
        if (d > s)
            ++cnt;
        if (g / d != d && g / d > s)
            ++cnt;
    }
    cout << cnt << ' ' << max(0LL, g - s);
}
