#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int x[N], last[N], c[N], ans[N];
vector<int> op[N], at[N];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    int b = sqrt(q);
    for (int i = 1; i <= q; ++i)
    {
        int d, t;
        scanf("%d%d%d%d", &x[i], &d, &t, &c[i]);
        last[i] = x[i] + (t - 1) * d;
        if (d <= b)
            op[d].push_back(i);
        else
            for (int j = x[i]; j <= last[i]; j += d)
                ans[j] = i;
    }
    for (int d = 1; d <= b; ++d)
        if (!op[d].empty())
        {
            for (int i : op[d])
                at[x[i]].push_back(i);
            for (int j = 1; j <= d; ++j)
            {
                priority_queue<int> h;
                for (int k = j; k <= n; k += d)
                {
                    for (int i : at[k])
                        h.push(i);
                    at[k].clear();
                    while (!h.empty() && last[h.top()] < k)
                        h.pop();
                    if (!h.empty())
                        ans[k] = max(ans[k], h.top());
                }
            }
        }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", c[ans[i]], i < n ? ' ' : '\n');
}
