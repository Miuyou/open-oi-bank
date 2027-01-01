#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int V = 200000;
int a[N];
vector<int> fac[N], pos[N];
vector<long long> sum[N];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= V; ++i)
        if (fac[i].empty())
        {
            for (int j = i; j <= V; j += i)
                fac[j].push_back(i);
        }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int p : fac[a[i]])
        {
            if (pos[p].empty())
                sum[p].push_back(0);
            pos[p].push_back(i);
            sum[p].push_back(sum[p].back() + i);
        }
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int len = r - l + 1;
        bool all = false;
        vector<int> ans;
        for (int i = l; i <= l + 1; ++i)
        {
            for (int p : fac[a[i]])
            {
                int x = lower_bound(pos[p].begin(), pos[p].end(), l) - pos[p].begin();
                int y = upper_bound(pos[p].begin(), pos[p].end(), r) - pos[p].begin();
                if (y - x == len)
                    all = true;
                if (y - x == len - 1)
                {
                    long long j = 1LL * (l + r) * len / 2 - (sum[p][y] - sum[p][x]);
                    ans.push_back(j);
                }
            }
        }
        sort(ans.begin(), ans.end());
        int cnt = unique(ans.begin(), ans.end()) - ans.begin();
        cout << (all ? len : cnt) << '\n';
    }
}
