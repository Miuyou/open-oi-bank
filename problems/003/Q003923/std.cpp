#include <bits/stdc++.h>
using namespace std;
long long a[705], b[705], c[705];
vector<array<long long, 3>> p;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i] >> c[i];
        for (int j = 1; j < i; ++j)
        {
            long long z = a[i] * b[j] - a[j] * b[i];
            if (!z)
                continue;
            long long x = c[i] * b[j] - c[j] * b[i];
            long long y = a[i] * c[j] - a[j] * c[i];
            if (z < 0)
                x = -x, y = -y, z = -z;
            long long g = gcd(gcd(x, y), z);
            p.push_back({x / g, y / g, z / g});
        }
    }
    sort(p.begin(), p.end());
    int ans = 0, multi = 0;
    for (int l = 0, r; l < (int)p.size(); l = r)
    {
        r = l + 1;
        while (r < (int)p.size() && p[r] == p[l])
            ++r;
        ++ans;
        if (r - l > 1)
            ++multi;
    }
    cout << ans << " " << multi;
}
