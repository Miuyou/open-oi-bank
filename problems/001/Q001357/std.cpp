#include <bits/stdc++.h>
using namespace std;
long long ans[200005];

int main()
{
    int q;
    long long n;
    cin >> n >> q;
    map<long long, vector<int>> event;
    event[0];
    event[n];
    for (int i = 1; i <= q; ++i)
    {
        long long x, k;
        cin >> x >> k;
        event[x].push_back(i);
        event[x + k].push_back(-i);
    }
    set<int> active = {0};
    for (auto it = event.begin(); it->first < n; ++it)
    {
        for (int i : it->second)
        {
            if (i > 0)
                active.insert(i);
            else
                active.erase(-i);
        }
        ans[*active.rbegin()] += next(it)->first - it->first;
    }
    for (int i = 0; i <= q; ++i)
    {
        if (i)
            cout << ' ';
        cout << ans[i];
    }
}
