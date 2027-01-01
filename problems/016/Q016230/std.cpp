#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> a;
map<array<int, 3>, int> b, h;
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, c;
        cin >> x >> y >> c;
        if (x > y)
            swap(x, y);
        int d = y - x;
        int &s = a[{d, c}];
        int &p = b[{d, c, x}], &q = b[{d, c, y}];
        int &v = h[{x, y, c}];
        ans += s - p - q + v;
        ++s;
        ++p;
        ++q;
        ++v;
    }
    cout << ans;
}
