#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct node
{
    int x, len, pre, id;
    long long d;
    bool operator<(const node &t) const
    {
        if (d != t.d)
            return d > t.d;
        return len > t.len;
    }
};
node p[2 * N];
int y[M], w[M], cnt[N], first[N], tot;
vector<int> v[N], ans;
priority_queue<node> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        scanf("%d%d%d", &x, &y[i], &w[i]);
        v[x].push_back(i);
    }
    q.push({1, 0, 0, 0, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (cnt[x] == 2)
            continue;
        if (cnt[x] == 1 && p[first[x]].d == t.d && p[first[x]].len == t.len)
            continue;
        p[++tot] = t;
        if (!cnt[x])
            first[x] = tot;
        cnt[x]++;
        if (x == n && cnt[x] == 2)
        {
            for (int i = tot; p[i].pre; i = p[i].pre)
                ans.push_back(p[i].id);
            printf("%lld %d\n", t.d, t.len);
            reverse(ans.begin(), ans.end());
            for (int i : ans)
                printf("%d ", i);
            return 0;
        }
        for (int i : v[x])
            q.push({y[i], t.len + 1, tot, i, t.d + w[i]});
    }
    puts("-1");
}
