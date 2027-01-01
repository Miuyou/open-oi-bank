#include <bits/stdc++.h>
using namespace std;
map<array<int, 3>, int> shape, full;
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        array<int, 3> a;
        for (int &x : a)
            scanf("%d", &x);
        sort(a.begin(), a.end());
        if (a[0] + a[1] <= a[2])
            continue;
        int g = gcd(a[0], gcd(a[1], a[2]));
        array<int, 3> b = {a[0] / g, a[1] / g, a[2] / g};
        ans += shape[b] - full[a];
        ++shape[b];
        ++full[a];
    }
    cout << ans << "\n";
}
