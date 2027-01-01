#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long long l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        long long x = min(l + a, b - r);
        long long y = max(r + a, b - l);
        l = x;
        r = y;
    }
    cout << r;
}
