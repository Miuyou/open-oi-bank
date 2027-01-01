#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> c;
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    long long ans = 0;
    while (n--)
    {
        int a;
        cin >> a;
        int b = (a % x + x) % x, d = (a % y + y) % y;
        ans += c[{(x - b) % x, d}];
        ++c[{b, d}];
    }
    cout << ans;
}
