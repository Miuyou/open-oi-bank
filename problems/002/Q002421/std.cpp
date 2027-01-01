#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
pair<int, int> p[510];
int f[N];
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].first >> p[i].second;
    sort(p + 1, p + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        auto [a, b] = p[i];
        for (int j = t - b; j >= a; --j)
            f[j + b] = (f[j + b] + f[j]) % mod;
    }
    cout << f[t];
}
