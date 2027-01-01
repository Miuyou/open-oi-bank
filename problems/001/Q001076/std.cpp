#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long x;
    cin >> n >> x;
    long long l = x - 2147483647, r = x + 2147483648LL;
    for (int i = 2; i <= n; ++i)
    {
        cin >> x;
        l = max(l, x - 2147483647);
        r = min(r, x + 2147483648LL);
    }
    if (l > r)
        cout << "NONE";
    else
        cout << l << ' ' << r;
}
