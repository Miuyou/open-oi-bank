#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], h[N], id[N];
bool cmp(int i, int j)
{
    return a[i] > a[j];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    multiset<int> s;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s.insert(x);
    }
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    sort(id + 1, id + n + 1, cmp);
    long long ans = 0;
    for (int k = 1; k <= n; ++k)
    {
        int i = id[k];
        auto it = s.lower_bound(h[i] - a[i]);
        if (it == s.end())
        {
            cout << -1;
            return 0;
        }
        long long p = a[i] + *it;
        ans += p * p;
        s.erase(it);
    }
    cout << ans;
}
