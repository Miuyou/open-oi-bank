#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k, t, cnt = 0, x = 0, y = 0;
    cin >> n >> k >> t;
    for (long long d = 1;; d *= k)
    {
        cnt += n;
        if (!x)
        {
            if (t <= n / d)
            {
                x = cnt / n;
                y = t * d;
            }
            else
                t -= n / d;
        }
        if (d > n / k)
            break;
    }
    cout << cnt << " " << x << " " << y;
}
