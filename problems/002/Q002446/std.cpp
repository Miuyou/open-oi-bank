#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long r, c, p, k;
    cin >> r >> c >> p >> k;
    long long extra = max(0LL, c - r * (k - 1));
    long long d = p - k + 1;
    cout << (extra + d - 1) / d << ' ' << min(r, c / k);
}
