#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    map<long long, int> delta;
    delta[1] = delta[n + 1] = 0;
    while (q--)
    {
        char t;
        long long d;
        cin >> t >> d;
        long long l = max(1LL, 1 - d), r = min(n, n + (t == 'M') - d);
        if (l <= r)
        {
            ++delta[l];
            --delta[r + 1];
        }
    }
    long long count = 0;
    int cur = 0, best = -1;
    for (auto it = delta.begin(); it->first <= n; ++it)
    {
        cur += it->second;
        long long len = next(it)->first - it->first;
        if (cur > best)
        {
            best = cur;
            count = len;
        }
        else if (cur == best)
            count += len;
    }
    cout << best << ' ' << count;
}
