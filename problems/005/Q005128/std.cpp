#include <bits/stdc++.h>
using namespace std;
long long ans[200010];
map<long long, int> d;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long l, r;
        cin >> l >> r;
        ++d[l];
        --d[r + 1];
    }

    int k = 0;
    long long last = d.begin()->first;
    for (auto [x, v] : d)
    {
        ans[k] += x - last;
        k += v;
        last = x;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i == n ? '\n' : ' ');
}
