#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int cnt[N];
int main()
{
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i)
    {
        int x, l, r;
        scanf("%d%d%d", &x, &l, &r);
        e.push_back({l, x});
        e.push_back({r, -x});
    }
    sort(e.begin(), e.end());
    int sum = 0, start = 0, pos = 0, len = 0;
    for (int i = 0; i < 2 * n;)
    {
        int t = e[i].first, old = sum;
        while (i < 2 * n && e[i].first == t)
        {
            int x = e[i++].second;
            if (x > 0)
            {
                if (!cnt[x]++)
                    sum++;
            }
            else if (!--cnt[-x])
                sum--;
        }
        if (old < k && sum >= k)
            start = t;
        if (old >= k && sum < k && t - start > len)
        {
            pos = start;
            len = t - start;
        }
    }
    cout << pos << " " << len;
}
