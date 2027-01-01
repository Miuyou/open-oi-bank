#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long d[N];
int main()
{
    int n;
    long long c, l, r;
    cin >> n >> c >> l;
    r = l;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &d[i]);
    for (int i = n; i >= 1; --i)
    {
        if (l > 0)
            l = max(0LL, l - d[i]);
        if (r < c)
            r = min(c, r - d[i]);
        if (l > r)
        {
            cout << 0;
            return 0;
        }
    }
    cout << r - l + 1;
}
