#include <bits/stdc++.h>
using namespace std;
long long choose(long long n, int k, long long x)
{
    __int128 c = 1;
    for (int j = 1; j <= k; ++j)
    {
        c = c * (n - j + 1) / j;
        if (c > x)
            return x + 1;
    }
    return c;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x;
        cin >> x;
        int ans = 0, col = 1;
        long long row = x;
        for (int k = 1; 2 * k <= x && choose(2 * k, k, x) <= x; ++k)
        {
            long long l = 2 * k, r = x;
            while (l < r)
            {
                long long mid = (l + r) / 2;
                if (choose(mid, k, x) >= x)
                    r = mid;
                else
                    l = mid + 1;
            }
            if (choose(l, k, x) != x)
                continue;
            ans += l == 2 * k ? 1 : 2;
            if (l < row)
                row = l, col = k;
        }
        cout << ans << " " << row << " " << col << "\n";
    }
}
