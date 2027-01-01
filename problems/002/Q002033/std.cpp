#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    int sum = 0, first = 0, last = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        int r = (x % m + m) % m;
        sum = (sum + r) % m;
        if (r)
        {
            if (!first)
                first = i;
            last = i;
        }
    }
    if (sum)
        cout << 1 << ' ' << n;
    else if (!first)
        cout << "0 0";
    else if (n - last + 1 <= first)
        cout << 1 << ' ' << last - 1;
    else
        cout << first + 1 << ' ' << n;
}
