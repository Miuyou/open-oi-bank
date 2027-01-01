#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<pair<int, int>> a[N];
int pos[N], pre[N];
int main()
{
    int n, d, q;
    cin >> n >> d >> q;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        a[x / d].push_back({x % d, i});
    }
    int cnt = 0;
    for (int i = 0; i < n; ++i)
    {
        sort(a[i].begin(), a[i].end());
        pre[i] = cnt;
        int m = a[i].size();
        for (int j = 0; j < m; ++j)
            pos[++cnt] = i;
    }
    while (q--)
    {
        int s, k;
        cin >> s >> k;
        int i = pos[k], j = k - pre[i] - 1, m = a[i].size();
        int p = lower_bound(a[i].begin(), a[i].end(), make_pair(d - s, 0)) - a[i].begin();
        cout << a[i][(p + j) % m].second << "\n";
    }
}
