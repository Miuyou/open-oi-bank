#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    map<int, int> cnt;
    cnt[0] = 1;
    int s = 0, best = -1;
    long long ways = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        s = (s + x % m + m) % m;
        auto it = cnt.upper_bound(s);
        if (it == cnt.end())
            it = cnt.begin();
        int v = (s - it->first + m) % m;
        if (v > best)
        {
            best = v;
            ways = it->second;
        }
        else if (v == best)
            ways += it->second;
        ++cnt[s];
    }
    cout << best << ' ' << ways;
}
