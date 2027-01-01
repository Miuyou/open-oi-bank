#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int h[N], ans[N];
int main()
{
    int n;
    cin >> n;
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d%d", &l, &r, &h[i]);
        e.push_back({l, i});
        e.push_back({r, -i});
    }
    sort(e.begin(), e.end());
    set<pair<int, int>> a;
    int last = 0;
    for (auto [x, i] : e)
    {
        if (!a.empty())
            ans[a.begin()->second] += x - last;
        if (i > 0)
            a.insert({-h[i], i});
        else
            a.erase({-h[-i], -i});
        last = x;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
