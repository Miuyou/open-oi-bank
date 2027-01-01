#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int x[N], y[N], z[N], lg[N];
map<tuple<int, int, int>, int> a;
map<pair<int, int>, int> b, c;
map<int, int> d;

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i] >> z[i];
        ++a[{x[i], y[i], z[i]}];
        ++b[{x[i], z[i]}];
        ++c[{y[i], z[i]}];
        ++d[z[i]];
        if (i > 1)
            lg[i] = lg[i / 2] + 1;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += lg[a[{x[i], y[i], z[i]}]] + lg[d[z[i]]];
        ans -= lg[b[{x[i], z[i]}]] + lg[c[{y[i], z[i]}]];
    }
    cout << ans << "\n";
    return 0;
}
