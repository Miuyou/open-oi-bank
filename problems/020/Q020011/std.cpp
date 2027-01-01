#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
string a[N];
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
        int cnt[10] = {}, pos[10], k;
        cin >> k;
        for (int i = 1; i <= n; ++i)
            ++cnt[a[p[i]][m - t] - '0'];
        pos[0] = 1;
        for (int d = 1; d < 10; ++d)
            pos[d] = pos[d - 1] + cnt[d - 1];
        for (int i = 1; i <= n; ++i)
        {
            int x = p[i], d = a[x][m - t] - '0';
            q[pos[d]++] = x;
        }
        p.swap(q);
        cout << p[k] << (t == m ? '\n' : ' ');
    }
}
