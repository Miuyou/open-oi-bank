#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N];
int main()
{
    int n;
    long long sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        sum += a[i];
    }
    long long f = a[1], ans = f;
    for (int i = 2; i <= n; ++i)
    {
        f = a[i] + max(0LL, f);
        ans = max(ans, f);
    }
    if (n >= 3)
    {
        long long g = a[2];
        for (int i = 2; i < n; ++i)
        {
            if (i > 2)
                g = a[i] + min(0LL, g);
            ans = max(ans, sum - g);
        }
    }
    cout << ans;
}
