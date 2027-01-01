#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long k, v;
    cin >> n >> k >> v;
    long long last = 0, b = 0, lost = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t, a;
        cin >> t >> a;
        b = max(0LL, b - (t - last) * v) + a;
        if (b > k)
        {
            lost += b - k;
            b = k;
        }
        last = t;
    }
    cout << lost << ' ' << (b + v - 1) / v;
}
