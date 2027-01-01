#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
const int M = 20000 + 10;
int x[M], y[M], w[M], pre[N];
long long d[N];
vector<int> ans;
int main()
{
    int n, m, t = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    for (int i = 1; i <= n; ++i)
    {
        t = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (d[y[j]] <= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            pre[y[j]] = j;
            t = y[j];
        }
        if (!t)
        {
            cout << "NO";
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        t = x[pre[t]];
    int s = t;
    do
    {
        ans.push_back(pre[t]);
        t = x[pre[t]];
    } while (t != s);
    reverse(ans.begin(), ans.end());
    cout << ans.size() << "\n";
    for (int i : ans)
        cout << i << " ";
}
