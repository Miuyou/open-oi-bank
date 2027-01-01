#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long first, last, g = 0;
    cin >> n >> first;
    last = first;
    for (int i = 2; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        g = gcd(g, x - last);
        last = x;
    }
    cout << g << ' ' << (last - first) / g + 1 - n;
}
