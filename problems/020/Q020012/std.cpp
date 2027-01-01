#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
string a[N];
int key[N], ans[N];
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> p(n + 1), q(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int t = 1; t <= m; ++t)
    {
        int cnt[19] = {}, pos[19];
        for (int i = 1; i <= n; ++i)
        {
            int d = a[i][m - t + 1] - '0';
            key[i] = 9 + (a[i][0] == '-' ? -d : d);
            ++cnt[key[i]];
        }
        pos[0] = 1;
        for (int d = 1; d < 19; ++d)
            pos[d] = pos[d - 1] + cnt[d - 1];
        for (int i = 1; i <= n; ++i)
        {
            int x = p[i], d = key[x];
            --cnt[d];
            for (int j = 0; j < d; ++j)
                ans[x] += cnt[j];
            q[pos[d]++] = x;
        }
        p.swap(q);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
