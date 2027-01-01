#include <bits/stdc++.h>
using namespace std;
int n;
long long a[200005];

long long gap(int i)
{
    if (i < 1 || i >= n)
        return 0;
    return abs(a[i] - a[i + 1]);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    vector<int> top;
    for (int i = 1; i < n; ++i)
    {
        top.push_back(i);
        for (int j = top.size() - 1; j > 0 && gap(top[j]) > gap(top[j - 1]); --j)
        {
            swap(top[j], top[j - 1]);
        }
        if (top.size() > 5)
            top.pop_back();
    }
    long long ans = gap(top[0]);
    for (int x : {top[0], top[0] + 1})
    {
        for (int y = 1; y <= n; ++y)
        {
            swap(a[x], a[y]);
            long long cur = max({gap(x - 1), gap(x), gap(y - 1), gap(y)});
            for (int i : top)
                cur = max(cur, gap(i));
            ans = min(ans, cur);
            swap(a[x], a[y]);
        }
    }
    cout << ans;
}
