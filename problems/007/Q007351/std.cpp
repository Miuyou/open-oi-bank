#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long INF = 4000000000000000000LL;
int n, m, sz, sa[N], rk[N], nr[N], y[N], cnt[N], ht[N], best[N];
long long c[N], f[N];
string d, t, s;
struct Node
{
    long long v;
    int r;
    bool operator<(const Node &a) const
    {
        return v > a.v;
    }
};
void build()
{
    int classes = 128;
    for (int i = 1; i <= sz; ++i)
        cnt[rk[i] = s[i]]++;
    for (int i = 1; i <= classes; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = sz; i >= 1; --i)
        sa[cnt[rk[i]]--] = i;
    for (int k = 1; k < sz; k <<= 1)
    {
        int p = 0;
        for (int i = sz - k + 1; i <= sz; ++i)
            y[++p] = i;
        for (int i = 1; i <= sz; ++i)
            if (sa[i] > k)
                y[++p] = sa[i] - k;
        fill(cnt, cnt + classes + 1, 0);
        for (int i = 1; i <= sz; ++i)
            cnt[rk[y[i]]]++;
        for (int i = 1; i <= classes; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = sz; i >= 1; --i)
            sa[cnt[rk[y[i]]]--] = y[i];
        p = 1;
        nr[sa[1]] = 1;
        for (int i = 2; i <= sz; ++i)
        {
            int a = sa[i - 1], b = sa[i];
            if (rk[a] != rk[b] || (a + k <= sz ? rk[a + k] : 0) != (b + k <= sz ? rk[b + k] : 0))
                p++;
            nr[b] = p;
        }
        copy(nr + 1, nr + sz + 1, rk + 1);
        classes = p;
        if (p == sz)
            break;
    }
    for (int i = 1, k = 0; i <= sz; ++i)
    {
        if (rk[i] == 1)
        {
            k = 0;
            continue;
        }
        int j = sa[rk[i] - 1];
        while (i + k <= sz && j + k <= sz && s[i + k] == s[j + k])
            k++;
        ht[rk[i]] = k;
        if (k)
            k--;
    }
}
int main()
{
    cin >> n >> m >> d >> t;
    for (int i = 1; i <= m; ++i)
        cin >> c[i];
    s = " " + t + "#" + d;
    sz = n + m + 1;
    build();
    int cur = 0;
    for (int j = 1; j <= sz; ++j)
    {
        cur = min(cur, ht[j]);
        if (sa[j] > m + 1)
            cur = sz;
        else if (sa[j] <= m)
            best[sa[j]] = cur;
    }
    cur = 0;
    for (int j = sz; j >= 1; --j)
    {
        cur = min(cur, ht[j + 1]);
        if (sa[j] > m + 1)
            cur = sz;
        else if (sa[j] <= m)
            best[sa[j]] = max(best[sa[j]], cur);
    }
    priority_queue<Node> q;
    for (int i = 1; i <= m; ++i)
    {
        if (f[i - 1] != INF && best[i])
            q.push({f[i - 1] + c[i], i + best[i] - 1});
        while (!q.empty() && q.top().r < i)
            q.pop();
        f[i] = q.empty() ? INF : q.top().v;
    }
    cout << (f[m] == INF ? -1 : f[m]) << '\n';
    return 0;
}
