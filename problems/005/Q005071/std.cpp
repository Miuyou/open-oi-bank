#include <bits/stdc++.h>
using namespace std;
map<long long, long long> a, b, c;
int main()
{
    int n, p, q, r;
    cin >> n >> p >> q >> r;
    long long sum = 0, ans = 0;
    a[0] = 1;
    while (n--)
    {
        int x;
        cin >> x;
        sum += x;
        ans += c[sum - r];
        c[sum] += b[sum - q];
        b[sum] += a[sum - p];
        ++a[sum];
    }
    cout << ans;
}
