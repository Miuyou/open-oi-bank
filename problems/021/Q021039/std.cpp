#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    long long best = LLONG_MIN, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            cin >> a[j];
        long long s = 0, v = LLONG_MIN, c = 0;
        for (int r = 1; r <= m; ++r)
        {
            int b;
            cin >> b;
            long long x = b - s;
            s += a[r];
            if (r > 1)
            {
                long long t = v + s + b;
                if (t > best)
                {
                    best = t;
                    ans = c;
                }
                else if (t == best)
                    ans += c;
            }
            if (x > v)
            {
                v = x;
                c = 1;
            }
            else if (x == v)
                ++c;
        }
    }
    cout << best << " " << ans;
}
