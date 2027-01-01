#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    const long long inf = 1LL << 60;
    long long f = 0, g = -inf;
    while (n--)
    {
        int a, c, b;
        cin >> a >> c >> b;
        long long t = b ? -inf : max(f, g);
        g = max(f - c, g) + a;
        f = t;
    }
    cout << max(f, g);
}
