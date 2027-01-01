#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    int u = 0, v = 0, drop = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        int r = (x % m + m) % m;
        if (i == 1)
            u = r;
        else if (v > r)
            ++drop;
        v = r;
    }
    if (!drop)
        cout << m - v + u << " 0";
    else if (drop == 1 && u > v)
        cout << u - v << ' ' << m - u;
    else
        cout << "0 -1";
}
