#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    long long ans = 0, last = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        x -= a[i];
        if (x > last)
            ans += x - last;
        last = x;
    }
    if (last < 0)
        ans -= last;
    cout << ans;
}
